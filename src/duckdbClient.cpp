//////////////////////////////////////////////////////////////////////
// duckdbClient.cpp
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <duckdbAPI.h>
#include "duckdbClient.h"

class IduckdbConnection : public ISAConnection
{
	friend class IduckdbCursor;

	SAMutex m_execMutex;

	duckdbConnectionHandles m_handles;
	enum MaxLong { MaxLongPiece = (unsigned int)SA_DefaultMaxLong };

	void Check(int nError);
	void Check(const SAString &sCommandText, int nError);

public:
	cubeSqlAPI& DBAPI() const;

protected:
	virtual ~IduckdbConnection();

public:
	IduckdbConnection(SAConnection *pSAConnection);

	virtual long GetServerVersion() const;
	virtual SAString GetServerVersionString() const;

	virtual bool IsConnected() const;
	virtual bool IsAlive() const;
	virtual void Connect(
		const SAString &sDBString,
		const SAString &sUserID,
		const SAString &sPassword,
		saConnectionHandler_t fHandler);
	virtual void Disconnect();
	virtual void Destroy();
	virtual void Reset();

	virtual void setIsolationLevel(
		SAIsolationLevel_t eIsolationLevel);
	virtual void setAutoCommit(
		SAAutoCommit_t eAutoCommit);
	virtual void Commit();
	virtual void Rollback();

	virtual saConnectionHandles *NativeHandles();

	virtual ISACursor *NewCursor(SACommand *pCommand);

	virtual void CnvtInternalToNumeric(
		SANumeric &numeric,
		const void *pInternal,
		int nInternalSize);
	virtual void CnvtInternalToDateTime(
		SADateTime &date_time,
		const void *pInternal,
		int nInternalSize,
		int nNativeDataType);
	virtual void CnvtInternalToInterval(
		SAInterval &interval,
		const void *pInternal,
		int nInternalSize);
	virtual void CnvtInternalToCursor(
		SACommand *pCursor,
		const void *pInternal);

protected:
	SADataType_t CnvtNativeToStd(int type);
	void Commit(SAAutoCommit_t eAutoCommit);
	static bool CnvtInternalToDateTime(SADateTime &dt, SAString &sVal);
};

class IduckdbCursor : public ISACursor
{
	duckdbCommandHandles	m_handles;

	bool m_bFetched;
	long m_nRowsAffected;
	void BindBLob(SAParam &Param);
	void BindCLob(SAParam &Param);
	void ConvertRowToFields();
	IduckdbConnection* getConnection();
	void Check(int nError);

	duckdbAPI& DBAPI() const;

public:
	IduckdbCursor(
		IduckdbConnection *pIduckdbConnection,
		SACommand *pCommand);
	virtual ~IduckdbCursor();

protected:
	void ProcessBatchUntilEndOrResultSet();

protected:
	virtual size_t InputBufferSize(
		const SAParam &Param) const;
	virtual size_t OutputBufferSize(
		SADataType_t eDataType,
		size_t nDataSize) const;
	virtual bool ConvertIndicator(
		int nPos,	// 1-based, can be field or param pos, 0-for return value from SP
		int nNotConverted,
		SAValueRead &vr,
		ValueType_t eValueType,
		void *pInd, size_t nIndSize,
		void *pSize, size_t nSizeSize,
		size_t &nRealSize,
		size_t nBulkReadingBufPos) const;

public:
	virtual bool IsOpened();
	virtual void Open();
	virtual void Close();
	virtual void Destroy();
	virtual void Reset();

	// prepare statement (also convert to native format if needed)
	virtual void Prepare(
		const SAString &sStmt,
		SACommandType_t eCmdType,
		int nPlaceHolderCount,
		saPlaceHolder **ppPlaceHolders);
	// executes statement (also binds parameters if needed)
	virtual void Execute(
		int nPlaceHolderCount,
		saPlaceHolder **ppPlaceHolders);
	// cleans up after execute if needed, so the statement can be reexecuted
	virtual void UnExecute();
	virtual void Cancel();

	virtual bool ResultSetExists();
	virtual void DescribeFields(
		DescribeFields_cb_t fn);
	virtual void SetSelectBuffers();
	virtual void SetFieldBuffer(
		int nCol,	// 1-based
		void *pInd,
		size_t nIndSize,
		void *pSize,
		size_t nSizeSize,
		void *pValue,
		size_t nValueSize);
	virtual bool FetchNext();
	virtual bool FetchPrior();
	virtual bool FetchFirst();
	virtual bool FetchLast();
	virtual bool FetchPos(int offset, bool Relative = false);

	virtual long GetRowsAffected();

	virtual void ReadLongOrLOB(
		ValueType_t eValueType,
		SAValueRead &vr,
		void *pValue,
		size_t nFieldBufSize,
		saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize,
		void *pAddlData);

	virtual void DescribeParamSP();

	virtual saCommandHandles *NativeHandles();
};

//////////////////////////////////////////////////////////////////////
// Check functions
//////////////////////////////////////////////////////////////////////
void IduckdbConnection::Check(int nError)
{
	Check(SAString(), nError);
}

void IduckdbConnection::Check(const SAString &sCommandText, int nError)
{
	SACriticalSectionScope scope(&m_execMutex);

	if (CUBESQL_NOERR == nError)
		return;

	DBAPI().Check(m_handles.pDb, sCommandText, nError);
}

IduckdbConnection* IduckdbCursor::getConnection()
{
	assert(m_pISAConnection);
	return (IduckdbConnection*)m_pISAConnection;
}

void IduckdbCursor::Check(int nError)
{
	getConnection()->Check(m_pCommand->CommandText(), nError);	
}

//////////////////////////////////////////////////////////////////////
// IduckdbConnection Class
//////////////////////////////////////////////////////////////////////

IduckdbConnection::IduckdbConnection(
	SAConnection *pSAConnection) : ISAConnection(pSAConnection)
{
	Reset();
}

IduckdbConnection::~IduckdbConnection()
{
}

duckdbAPI& IduckdbConnection::DBAPI() const
{
	return *((duckdbAPI*)m_pSAConnection->NativeAPI());
}

/*virtual*/
long IduckdbConnection::GetServerVersion() const
{
	return 0;
}

/*virtual*/
SAString IduckdbConnection::GetServerVersionString() const
{
	return SAString();
}

/*virtual*/
bool IduckdbConnection::IsConnected() const
{
	return (NULL != m_handles.pDb);
}

/*virtual*/
bool IduckdbConnection::IsAlive() const
{
	return (NULL != m_handles.pDb && CUBESQL_NOERR == DBAPI().cubesql_ping(m_handles.pDb));
}

/*virtual*/
void IduckdbConnection::Connect(
	const SAString &sDBString,
	const SAString & sUserID,
	const SAString & sPassword,
	saConnectionHandler_t fHandler)
{
	assert(NULL == m_handles.pDb);

	try
	{
		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PreConnectHandler);

		// dbstring as: [server_name][@][dbname]
		// server_name as: hostname[,port]
		// for connection to server without dbname use 'server_name@'

		int port = CUBESQL_DEFAULT_PORT;
		SAString sServerName, sDatabase, sHost, sUnixSocket;

		size_t iPos = sDBString.Find(_TSA('@'));
		if (SIZE_MAX == iPos)
			sDatabase = sDBString;
		else  // Database is present in connection string
		{
			sServerName = sDBString.Left(iPos);
			sDatabase = sDBString.Mid(iPos + 1);
		}
		iPos = sServerName.Find(_TSA(','));
		if (SIZE_MAX == iPos)
			sHost = sServerName;
		else // alternate port number found
		{
			sHost = sServerName.Left(iPos);
			port = sa_tstoi((const SAChar*)sServerName.Mid(iPos + 1));
		}

		int timeout = CUBESQL_DEFAULT_TIMEOUT;
		SAString sOption = m_pSAConnection->Option(_TSA("ConnectionTimeout"));
		if (!sOption.IsEmpty())
			timeout = sa_tstoi(sOption);

		int encryption = CUBESQL_ENCRYPTION_NONE; // kAESNONE, kAES128, kAES192, kAES256
		sOption = m_pSAConnection->Option(_TSA("ConnectionEncryption"));
		if (!sOption.IsEmpty())
		{
			if (0 == sOption.CompareNoCase(_TSA("AES128")))
				encryption = CUBESQL_ENCRYPTION_AES128;
			else if (0 == sOption.CompareNoCase(_TSA("AES192")))
				encryption = CUBESQL_ENCRYPTION_AES192;
			else if (0 == sOption.CompareNoCase(_TSA("AES256")))
				encryption = CUBESQL_ENCRYPTION_AES256;
			else if (0 == sOption.CompareNoCase(_TSA("SSL")))
				encryption = CUBESQL_ENCRYPTION_SSL;
			else if (0 == sOption.CompareNoCase(_TSA("SSL_AES128")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES128;
			else if (0 == sOption.CompareNoCase(_TSA("SSL_AES192")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES192;
			else if (0 == sOption.CompareNoCase(_TSA("SSL_AES256")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES256;
			else if (0 == sOption.CompareNoCase(_TSA("SSL")))
				encryption = CUBESQL_ENCRYPTION_SSL;
			else if (0 == sOption.CompareNoCase(_TSA("SSL+AES128")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES128;
			else if (0 == sOption.CompareNoCase(_TSA("SSL+AES192")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES192;
			else if (0 == sOption.CompareNoCase(_TSA("SSL+AES256")))
				encryption = CUBESQL_ENCRYPTION_SSL_AES256;
		}

		bool UseSSL = false;
		SAString SSLCertificatePath = m_pSAConnection->Option(_TSA("SSLCertificatePath"));
		if (encryption == CUBESQL_ENCRYPTION_SSL)
		{
			if (DBAPI().cubesql_connect_ssl != NULL)
			{
				if (!SSLCertificatePath.IsEmpty())
				{
					UseSSL = true;
				}
			}
		}

		if (UseSSL)
		{
			Check(DBAPI().cubesql_connect_ssl(&m_handles.pDb,
#ifdef SA_UNICODE
				sHost.GetUTF8Chars(), port,
				sUserID.GetUTF8Chars(), sPassword.GetUTF8Chars(),
				timeout, (char*)SSLCertificatePath.GetUTF8Chars()));
#else
				sHost.GetMultiByteChars(), port,
				sUserID.GetMultiByteChars(), sPassword.GetMultiByteChars(),
				timeout, (char*)SSLCertificatePath.GetMultiByteChars()));
#endif
		}
		else
		{
			Check(DBAPI().cubesql_connect(&m_handles.pDb,
#ifdef SA_UNICODE
				sHost.GetUTF8Chars(), port,
				sUserID.GetUTF8Chars(), sPassword.GetUTF8Chars(),
#else
				sHost.GetMultiByteChars(), port,
				sUserID.GetMultiByteChars(), sPassword.GetMultiByteChars(),
#endif
				timeout, encryption));

			if (!sDatabase.IsEmpty())
			{
				sOption.Format(_TSA("USE DATABASE %") SA_FMT_STR _TSA(";"), (const SAChar*)sDatabase);
				Check(DBAPI().cubesql_execute(m_handles.pDb,
#ifdef SA_UNICODE
					sOption.GetUTF8Chars()));
#else
					sOption.GetMultiByteChars()));
#endif
			}
		}

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PostConnectHandler);

		sOption = m_pSAConnection->Option(SACON_OPTION_APPNAME);
		if (!sOption.IsEmpty())
		{
			sDatabase.Format(_TSA("SET CLIENT TYPE TO '%") SA_FMT_STR _TSA("';"), (const SAChar*)sOption);
			Check(DBAPI().cubesql_execute(m_handles.pDb,
#ifdef SA_UNICODE
				sDatabase.GetMultiByteChars()));
#else
				sDatabase.GetMultiByteChars()));
#endif
		}
	}
	catch (SAException&)
	{
		Destroy();
		throw;
	}
}

/*virtual*/
void IduckdbConnection::Disconnect()
{
	assert(NULL != m_handles.pDb);

	DBAPI().cubesql_disconnect(m_handles.pDb, kTRUE);

	Reset();
}

/*virtual*/
void IduckdbConnection::Destroy()
{
	if (NULL != m_handles.pDb)
		DBAPI().cubesql_disconnect(m_handles.pDb, kFALSE);

	Reset();
}

/*virtual*/
void IduckdbConnection::Reset()
{
	m_handles.pDb = NULL;
}

/*virtual*/
void IduckdbConnection::setIsolationLevel(
	SAIsolationLevel_t /*eIsolationLevel*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::setAutoCommit(
	SAAutoCommit_t eAutoCommit)
{
	SACriticalSectionScope scope(&m_execMutex);
	Check(DBAPI().cubesql_execute(m_handles.pDb,
		SA_AutoCommitOn == eAutoCommit ? "SET AUTOCOMMIT TO ON;" : "SET AUTOCOMMIT TO OFF;"));
}

/*virtual*/
void IduckdbConnection::Commit()
{
	SACriticalSectionScope scope(&m_execMutex);
	Check(DBAPI().cubesql_commit(m_handles.pDb));
}

/*virtual*/
void IduckdbConnection::Rollback()
{
	SACriticalSectionScope scope(&m_execMutex);
	Check(DBAPI().cubesql_rollback(m_handles.pDb));
}

/*virtual*/
saConnectionHandles *IduckdbConnection::NativeHandles()
{
	return &m_handles;
}

/*virtual*/
ISACursor *IduckdbConnection::NewCursor(SACommand *pCommand)
{
	return new IduckdbCursor(this, pCommand);
}

/*virtual*/
void IduckdbConnection::CnvtInternalToNumeric(
	SANumeric & /*numeric*/,
	const void * /*pInternal*/,
	int /*nInternalSize*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToDateTime(
	SADateTime & /*date_time*/,
	const void * /*pInternal*/,
	int /*nInternalSize*/,
	int /*nNativeDataType*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToInterval(
	SAInterval & /*interval*/,
	const void * /*pInternal*/,
	int /*nInternalSize*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToCursor(
	SACommand * /*pCursor*/,
	const void * /*pInternal*/)
{
	// TODO
}

/*static */
bool IduckdbConnection::CnvtInternalToDateTime(SADateTime &dt, SAString &sVal)
{	
	const char* szVal = sVal.GetMultiByteChars();
	int year = 0, month = 0, day = 0, hour = 0, minute = 0, sec = 0, ss = 0, n =
#ifdef __STDC_LIB_EXT1__
		sscanf_s(szVal, "%d-%d-%d %d:%d:%d.%d",
			&year, &month, &day, &hour, &minute, &sec, &ss);
#else
		sscanf(szVal, "%d-%d-%d %d:%d:%d.%d",
		&year, &month, &day, &hour, &minute, &sec, &ss);
#endif
	if (n < 3) // time only?
	{
#ifdef __STDC_LIB_EXT1__
		n = sscanf_s(szVal, "%d:%d:%d.%d", &hour, &minute, &sec, &ss);
#else
		n = sscanf(szVal, "%d:%d:%d.%d", &hour, &minute, &sec, &ss);
#endif
		if (n >= 2)
			dt = SADateTime(hour, minute, sec, ss * 1000000);
		else
			return false;
	}
	else if (n == 3) // date only
		dt = SADateTime(year, month, day);		
	else // datetime
		dt = SADateTime(year, month, day, hour, minute, sec, ss * 1000000);

	return true;
}

SADataType_t IduckdbConnection::CnvtNativeToStd(int type)
{
	switch (type)
	{
	case CUBESQL_Type_Integer:
		return SA_dtInt64;

	case CUBESQL_Type_Float:
		return 	SA_dtDouble;

	case CUBESQL_Type_Text:
		return SA_dtString;

	case CUBESQL_Type_Blob:
		return SA_dtBytes;

	case CUBESQL_Type_Boolean:
		return SA_dtBool;

	case CUBESQL_Type_Date:
	case CUBESQL_Type_Time:
	case CUBESQL_Type_Timestamp:
		return SA_dtDateTime;

	case CUBESQL_Type_Currency:
		return SA_dtNumeric;

	default:
		break;
	}

	return SA_dtString;
}


//////////////////////////////////////////////////////////////////////
// IduckdbCursor Class
//////////////////////////////////////////////////////////////////////

IduckdbCursor::IduckdbCursor(
	IduckdbConnection *pIduckdbConnection,
	SACommand *pCommand) :
	ISACursor(pIduckdbConnection, pCommand)
{
	Reset();
}

/*virtual */
IduckdbCursor::~IduckdbCursor()
{
}

duckdbAPI& IduckdbCursor::DBAPI() const
{
	return ((IduckdbConnection*)m_pISAConnection)->DBAPI();
}

/*virtual */
size_t IduckdbCursor::InputBufferSize(
	const SAParam & /*Param*/) const
{
	assert(NULL != m_handles.pVm);
	return 0; // we will directly use parameter buffer/value;
}

/*virtual */
size_t IduckdbCursor::OutputBufferSize(
	SADataType_t /*eDataType*/,
	size_t /*nDataSize*/) const
{
	assert(false);
	return 0;
}

/*virtual */
bool IduckdbCursor::ConvertIndicator(
	int /*nPos*/,	// 1-based, can be field or param pos, 0-for return value from SP
	int /*nNotConverted*/,
	SAValueRead & /*vr*/,
	ValueType_t /*eValueType*/,
	void * /*pInd*/, size_t /*nIndSize*/,
	void * /*pSize*/, size_t /*nSizeSize*/,
	size_t & /*nRealSize*/,
	size_t /*nBulkReadingBufPos*/) const
{
	assert(false);
	return false;
}

/*virtual */
bool IduckdbCursor::IsOpened()
{
	return m_handles.pC != NULL;
}

/*virtual */
void IduckdbCursor::Open()
{
	// do nothing
}

/*virtual */
void IduckdbCursor::Close()
{
	if (NULL != m_handles.pC)
	{
		DBAPI().cubesql_cursor_free(m_handles.pC);
		m_handles.pC = NULL;
	}

	if (NULL != m_handles.pVm)
	{
		DBAPI().cubesql_vmclose(m_handles.pVm);
		m_handles.pVm = NULL;
	}
}

/*virtual */
void IduckdbCursor::Destroy()
{
	if (NULL != m_handles.pC)
	{
		DBAPI().cubesql_cursor_free(m_handles.pC);
		m_handles.pC = NULL;
	}

	if (NULL != m_handles.pVm)
	{
		DBAPI().cubesql_vmclose(m_handles.pVm);
		m_handles.pVm = NULL;
	}
}

/*virtual */
void IduckdbCursor::Reset()
{
	m_bFetched = false;

	m_nRowsAffected = 0l;

	m_handles.pVm = NULL;
	m_handles.pC = NULL;
}

/*virtual */
void IduckdbCursor::Prepare(
	const SAString &sStmt,
	SACommandType_t /*eCmdType*/,
	int nPlaceHolderCount,
	saPlaceHolder ** /*ppPlaceHolders*/)
{
	Close();

	SA_TRACE_CMD(sStmt);

	if (nPlaceHolderCount > 0)
	{
		if (!(m_handles.pVm = DBAPI().cubesql_vmprepare(getConnection()->m_handles.pDb,
#ifdef SA_UNICODE
			sStmt.GetUTF8Chars())))
#else
			sStmt.GetMultiByteChars())))
#endif
			Check(CUBESQL_ERR);
	}
}

/*virtual */
void IduckdbCursor::Execute(
	int /*nPlaceHolderCount*/,
	saPlaceHolder ** /*ppPlaceHolders*/)
{
	SAString sStmt = m_pCommand->CommandText();
	bool bSelectCmd = !sStmt.IsEmpty() && (0 == sStmt.Left(6).CompareNoCase(_TSA("SELECT")) || 0 == sStmt.Left(4).CompareNoCase(_TSA("SHOW")));
	int kServerCursor = !getOptionValue(_TSA("UseServerSideCursor"), true) || getOptionValue(SACMD_SCROLLABLE, false) ? kFALSE : kTRUE;
	const char* szQuery =
#ifdef SA_UNICODE
		sStmt.GetUTF8Chars();
#else
		sStmt.GetMultiByteChars();
#endif

	if (NULL == m_handles.pVm)
	{
		if (!bSelectCmd)
			Check(DBAPI().cubesql_execute(getConnection()->m_handles.pDb, szQuery));
		else if (!(m_handles.pC = DBAPI().cubesql_select(getConnection()->m_handles.pDb,
#ifdef SA_UNICODE
			sStmt.GetUTF8Chars(), kServerCursor)))
#else
			sStmt.GetMultiByteChars(), kServerCursor)))
#endif
			Check(CUBESQL_ERR);
	}
	else
	{
		// bind parameters
		for (int i = 1; i <= m_pCommand->ParamCount(); ++i)
		{
			SAParam &p = m_pCommand->ParamByIndex(i - 1);

			if (p.isNull())
			{
				Check(DBAPI().cubesql_vmbind_null(m_handles.pVm, i));
				continue;
			}

			switch (p.DataType())
			{
			case SA_dtShort:
			case SA_dtUShort:
			case SA_dtBool:
			case SA_dtLong:
				Check(DBAPI().cubesql_vmbind_int(m_handles.pVm, i, p.asLong()));
				break;

			case SA_dtULong:
				Check(DBAPI().cubesql_vmbind_int64(m_handles.pVm, i, p.asULong()));
				break;

			case SA_dtInt64:
				Check(DBAPI().cubesql_vmbind_int64(m_handles.pVm, i, p.asInt64()));
				break;

			case SA_dtUInt64:
				Check(DBAPI().cubesql_vmbind_int64(m_handles.pVm, i, p.asUInt64()));
				break;

			case SA_dtLongBinary:
			case SA_dtBLob:
				// read the data into internal buffer
				BindBLob(p);
			case SA_dtBytes:
				Check(DBAPI().cubesql_vmbind_blob(m_handles.pVm, i,
					(void*)(const void*)p.asBytes(), (int)p.asBytes().GetBinaryLength()));
				break;

			case SA_dtDateTime:
			{
				SAString sDate;
				SADateTime dt = p.asDateTime();
				sDate.Format(_TSA("%04u-%02u-%02u %02u:%02u:%02u.%03u"),
					dt.GetYear(), dt.GetMonth(), dt.GetDay(),
					dt.GetHour(), dt.GetMinute(), dt.GetSecond(),
					(unsigned int)(dt.Fraction() / 1000000));
				Check(DBAPI().cubesql_vmbind_text(m_handles.pVm, i,
					(char*)sDate.GetMultiByteChars(), (int)sDate.GetMultiByteCharsLength()));
			}
			break;

			case SA_dtDouble:
				Check(DBAPI().cubesql_vmbind_double(m_handles.pVm, i, p.asDouble()));
				break;

			case SA_dtNumeric:
				if (0 == p.asNumeric().scale)
					Check(DBAPI().cubesql_vmbind_int64(m_handles.pVm, i, (sa_int64_t)p.asNumeric()));
				else if (p.asNumeric().precision > 15)
				{
					SAString sNumericVal = p.asNumeric();
					Check(DBAPI().cubesql_vmbind_text(m_handles.pVm, i,
						(char*)sNumericVal.GetMultiByteChars(), (int)sNumericVal.GetMultiByteCharsLength()));
				}
				else
					Check(DBAPI().cubesql_vmbind_double(m_handles.pVm, i, p.asDouble()));
				break;

			case SA_dtLongChar:
			case SA_dtCLob:
				// read the data into internal buffer
				BindCLob(p);
			case SA_dtString:
				Check(DBAPI().cubesql_vmbind_text(m_handles.pVm, i,
#ifdef SA_UNICODE
					(char*)p.asString().GetUTF8Chars(), (int)p.asString().GetUTF8CharsLength()));
#else
					(char*)p.asString().GetMultiByteChars(), (int)p.asString().GetMultiByteCharsLength()));
#endif					
				break;

			case SA_dtCursor:
			case SA_dtInterval:
			case SA_dtSpecificToDBMS:
			case SA_dtUnknown:
			default:
				assert(false);
				break;
			}
		}

		if (!bSelectCmd)
			Check(DBAPI().cubesql_vmexecute(m_handles.pVm));
		else if (!(m_handles.pC = DBAPI().cubesql_vmselect(m_handles.pVm)))
			Check(CUBESQL_ERR);
	}

	m_nRowsAffected = NULL == m_handles.pC ? (long)DBAPI().cubesql_changes(getConnection()->m_handles.pDb) :
		DBAPI().cubesql_cursor_numrows(m_handles.pC);
}

void IduckdbCursor::BindBLob(SAParam &Param)
{
	if (NULL != Param.m_fnWriter)
	{
		size_t nWritten = 0l;
		size_t nActualWrite;
		SAPieceType_t ePieceType = SA_FirstPiece;
		void *pSrc;
		unsigned char *pDst;
		while ((nActualWrite = Param.InvokeWriter(
			ePieceType, IduckdbConnection::MaxLongPiece, pSrc)) != 0)
		{
			pDst = (unsigned char *)
				Param.m_pString->GetBinaryBuffer(nWritten + nActualWrite);
			pDst += nWritten;
			memcpy(pDst, pSrc, nActualWrite);
			nWritten += nActualWrite;
			Param.m_pString->ReleaseBinaryBuffer(nWritten);

			if (ePieceType == SA_LastPiece)
				break;
		}
	}
}

void IduckdbCursor::BindCLob(SAParam &Param)
{
	if (NULL != Param.m_fnWriter)
	{
		size_t nWritten = 0l;
		size_t nActualWrite;
		SAPieceType_t ePieceType = SA_FirstPiece;
		void *pSrc;
		unsigned char *pDst;
		while ((nActualWrite = Param.InvokeWriter(
			ePieceType, IduckdbConnection::MaxLongPiece, pSrc)) != 0)
		{
			pDst = (unsigned char *)
				Param.m_pString->GetBinaryBuffer(nWritten + nActualWrite);
			pDst += nWritten;
			memcpy(pDst, pSrc, nActualWrite);
			nWritten += nActualWrite;
			Param.m_pString->ReleaseBinaryBuffer(nWritten);

			if (ePieceType == SA_LastPiece)
				break;
		}
	}
}

/*virtual */
void IduckdbCursor::UnExecute()
{
	m_bFetched = false;

	m_nRowsAffected = 0;

	if (NULL != m_handles.pC)
	{
		DBAPI().cubesql_cursor_free(m_handles.pC);
		m_handles.pC = NULL;
	}
}

/*virtual */
void IduckdbCursor::Cancel()
{
	m_nRowsAffected = 0;

	if (NULL != m_handles.pC)
	{
		DBAPI().cubesql_cursor_free(m_handles.pC);
		m_handles.pC = NULL;
	}
}

/*virtual */
bool IduckdbCursor::ResultSetExists()
{
	return (NULL != m_handles.pC);
}

/*virtual */
void IduckdbCursor::DescribeFields(
	DescribeFields_cb_t fn)
{
	if (NULL == m_handles.pC)
	{
		return;
	}

	int iCol = DBAPI().cubesql_cursor_numcolumns(m_handles.pC);

	for (int i = 1; i <= iCol; ++i)
	{
		int len = 0;
		const char* szName = DBAPI().cubesql_cursor_field(m_handles.pC, CUBESQL_COLNAME, i, &len);
		SAString sName;
#ifdef SA_UNICODE
		sName.SetUTF8Chars(szName, len);
#else
		sName = SAString(szName, len);
#endif
		int type = DBAPI().cubesql_cursor_columntype(m_handles.pC, i);
		SADataType_t eDataType = getConnection()->CnvtNativeToStd(type);
		(m_pCommand->*fn)(sName, eDataType, type, SIZE_MAX, 0, 0, false, iCol);
	}

}

/*virtual */
void IduckdbCursor::SetSelectBuffers()
{
	// Do nothing - SQLite uses own field data buffer and we can access it directly.
}

/*virtual */
void IduckdbCursor::SetFieldBuffer(
	int /*nCol*/,	// 1-based
	void * /*pInd*/,
	size_t /*nIndSize*/,
	void * /*pSize*/,
	size_t /*nSizeSize*/,
	void * /*pValue*/,
	size_t /*nValueSize*/)
{
	assert(false);
}

/*virtual */
bool IduckdbCursor::FetchNext()
{
	if (NULL == m_handles.pC)
	{
		return false;
	}

	if (m_bFetched)
	{
		if (kFALSE == DBAPI().cubesql_cursor_seek(m_handles.pC, CUBESQL_SEEKNEXT))
		{
			if (!isSetScrollable())
			{
				m_pCommand->Close();
			}

			return false;
		}
	}
	else
	{
		// frist time, did we get something?
		if (kTRUE == DBAPI().cubesql_cursor_iseof(m_handles.pC))
		{
			if (!isSetScrollable())
			{
				m_pCommand->Close();
			}
			
			// got empty recordset
			return false;
		}
	}

	m_bFetched = true;

	ConvertRowToFields();

	return true;
}

/*virtual */
bool IduckdbCursor::FetchPrior()
{
	if (NULL == m_handles.pC)
	{
		return false;
	}

	if (kFALSE == DBAPI().cubesql_cursor_seek(m_handles.pC, CUBESQL_SEEKPREV) ||
		kTRUE == DBAPI().cubesql_cursor_iseof(m_handles.pC))
	{
		return false;
	}

	m_bFetched = true;

	ConvertRowToFields();

	return true;
}

/*virtual */
bool IduckdbCursor::FetchFirst()
{
	if (NULL == m_handles.pC)
	{
		return false;
	}

	if (kFALSE == DBAPI().cubesql_cursor_seek(m_handles.pC, CUBESQL_SEEKFIRST))
	{
		return false;
	}

	m_bFetched = true;

	ConvertRowToFields();

	return true;
}

/*virtual */
bool IduckdbCursor::FetchLast()
{
	if (NULL == m_handles.pC)
	{
		return false;
	}

	if (kFALSE == DBAPI().cubesql_cursor_seek(m_handles.pC, CUBESQL_SEEKLAST))
	{
		return false;
	}

	m_bFetched = true;

	ConvertRowToFields();

	return true;
}

/*virtual */
bool IduckdbCursor::FetchPos(int offset, bool Relative/* = false*/)
{
	if (NULL == m_handles.pC)
	{
		return false;
	}

	int nRow = DBAPI().cubesql_cursor_currentrow(m_handles.pC);

	if (Relative)
	{
		nRow += offset;
	}
	else
	{
		nRow = offset >= 0 ? offset : (m_nRowsAffected + offset);
	}
	
	if (kFALSE == DBAPI().cubesql_cursor_seek(m_handles.pC, nRow))
	{
		return false;
	}

	m_bFetched = true;

	ConvertRowToFields();

	return true;
}

void IduckdbCursor::ConvertRowToFields()
{
	for (int i = 1; i <= m_pCommand->FieldCount(); ++i)
	{
		SAField &f = m_pCommand->Field(i);
		*f.m_pbNull = false;

		int len = 0;
		char* szVal = DBAPI().cubesql_cursor_field(m_handles.pC, CUBESQL_CURROW, i, &len);
		if (len <= 0 || NULL == szVal)
		{
			*f.m_pbNull = true;
			continue;
		}

		switch (f.FieldType())
		{
		case SA_dtLong:
		case SA_dtULong:
		case SA_dtShort:
		case SA_dtUShort:
		case SA_dtInt64:
		case SA_dtUInt64:
		{
			sa_int64_t value = DBAPI().cubesql_cursor_int64(m_handles.pC, CUBESQL_CURROW, i, 0);
			if ((value < 0x7FFFFFF) && (value > -0x7FFFFFF))
			{
				// just an integer 
				f.m_eDataType = SA_dtLong;
				*(long*)f.m_pScalar = (long)value;
			}
			else if ((value <= 0xFFFFFFFF) && (value >= 0))
			{
				// just an integer 
				f.m_eDataType = SA_dtULong;
				*(unsigned long*)f.m_pScalar = (unsigned long)value;
			}
			else
			{
				f.m_eDataType = SA_dtInt64;
				*(sa_int64_t*)f.m_pScalar = value;
			}
		}
		break;

		case SA_dtDouble:
			f.m_eDataType = SA_dtDouble;
			*(double*)f.m_pScalar = DBAPI().cubesql_cursor_double(m_handles.pC, CUBESQL_CURROW, i, 0.0);
			break;

		case SA_dtBool:
			f.m_eDataType = SA_dtBool;
			*(bool*)f.m_pScalar = DBAPI().cubesql_cursor_int(m_handles.pC, CUBESQL_CURROW, i, 0) > 0;
			break;

		case SA_dtBytes:
		case SA_dtBLob:
		case SA_dtLongBinary:
			f.m_eDataType = SA_dtBytes;
			*f.m_pString = SAString((const void*)szVal, len);
			break;

		case SA_dtNumeric:
			f.m_eDataType = SA_dtNumeric;
			*f.m_pNumeric = SAString((const char*)szVal, len);
			break;

		case SA_dtDateTime:
		{
			f.m_eDataType = SA_dtDateTime;
			SAString sDateVal((const char*)szVal, len);
			IduckdbConnection::CnvtInternalToDateTime(*f.m_pDateTime, sDateVal);
		}
		break;

		case SA_dtString:
		case SA_dtCLob:
		case SA_dtLongChar:
		default:
			f.m_eDataType = SA_dtString;
#ifdef SA_UNICODE
			f.m_pString->SetUTF8Chars((const char*)szVal, len);
#else
			*f.m_pString = SAString((const char*)szVal, len);
#endif		
			break;
		}
	}
}

/*virtual */
long IduckdbCursor::GetRowsAffected()
{
	// return saved value
	return m_nRowsAffected;
}

/*virtual */
void IduckdbCursor::ReadLongOrLOB(
	ValueType_t /*eValueType*/,
	SAValueRead & vr,
	void * /*pValue*/,
	size_t /*nFieldBufSize*/,
	saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize,
	void * pAddlData)
{
	// we already read the data so we only pass it from the value string into reader
	assert(NULL != m_handles.pC);

	// is it default reader?
	if (NULL == fnReader)
		return;


	// get long data size
	size_t nLongSize = 0l;
	const void* pData = NULL;

	switch (vr.DataType())
	{
	case SA_dtBLob:
	case SA_dtBytes:
	case SA_dtLongBinary:
		nLongSize = vr.asBytes().GetBinaryLength();
		pData = vr.asBytes();
		break;

	default:
		nLongSize = vr.asString().GetBinaryLength();
		pData = vr.asString();
		break;
	}

	unsigned char* pBuf;
	size_t nPieceSize = vr.PrepareReader(
		nLongSize,
		IduckdbConnection::MaxLongPiece,
		pBuf,
		fnReader,
		nReaderWantedPieceSize,
		pAddlData);
	assert(nPieceSize > 0 && nPieceSize <= IduckdbConnection::MaxLongPiece);

	SAPieceType_t ePieceType = SA_FirstPiece;
	size_t nTotalRead = 0l;

	do
	{
		nPieceSize = sa_min(nPieceSize, (nLongSize - nTotalRead));
		memcpy(pBuf, (const char*)pData + nTotalRead, nPieceSize);
		nTotalRead += nPieceSize;
		assert(nTotalRead <= nLongSize);

		if (nTotalRead == nLongSize)
		{
			if (ePieceType == SA_NextPiece)
				ePieceType = SA_LastPiece;
			else
			{
				assert(ePieceType == SA_FirstPiece);
				ePieceType = SA_OnePiece;
			}
		}

		vr.InvokeReader(ePieceType, pBuf, nPieceSize);

		if (SA_FirstPiece == ePieceType)
			ePieceType = SA_NextPiece;
	} while (nTotalRead < nLongSize);
}

/*virtual */
void IduckdbCursor::DescribeParamSP()
{
	// Don't supported
}

/*virtual */
saCommandHandles *IduckdbCursor::NativeHandles()
{
	return &m_handles;
}

//////////////////////////////////////////////////////////////////////
// IcubeSqlClient Class
//////////////////////////////////////////////////////////////////////

IcubeSqlClient::IcubeSqlClient()
{
}

IcubeSqlClient::~IcubeSqlClient()
{
}

/*virtual */
IsaAPI *IcubeSqlClient::QueryAPIInterface(SAOptions * /*pOptions*/)
{
	return new cubeSqlAPI();
}

//////////////////////////////////////////////////////////////////////
// cubeSqlAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
ISAConnection *cubeSqlAPI::NewConnection(SAConnection *pConnection)
{
	return new IduckdbConnection(pConnection);
}


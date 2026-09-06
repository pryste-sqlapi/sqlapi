// infClient.cpp: implementation of the IinfClient class.
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <infAPI.h>
#include "infClient.h"

#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
#define	TSAChar	UTF16
#else
#define	TSAChar	SAChar
#endif

//////////////////////////////////////////////////////////////////////
// IinfConnection Class
//////////////////////////////////////////////////////////////////////

class IinfConnection : public ISAConnection
{
	enum MaxLong
	{
		MaxLongAtExecSize = 0x7fffffff + SQL_LEN_DATA_AT_EXEC(0)
	};
	friend class IinfCursor;

	infConnectionHandles m_handles;
	long m_nDriverODBCVer;

	SQLINTEGER LenDataAtExec();
	void issueIsolationLevel(
		SAIsolationLevel_t eIsolationLevel);

	static void CnvtNumericToInternal(
		const SANumeric& numeric,
		SQL_NUMERIC_STRUCT& Internal);

	SQLHDBC SafeAllocConnect();
	void SafeFreeConnect(SQLHDBC hdbc);
	void SafeCommit();
	void SafeRollback();
	void SafeSetConnectOption(
		SQLINTEGER Attribute,
		SQLUINTEGER ValuePtr,
		SQLINTEGER StringLength);

public:
	infAPI& DBAPI() const;

protected:
	virtual ~IinfConnection();

public:
	IinfConnection(SAConnection* pSAConnection);

	virtual int GetClientVersion() const;
	virtual int GetServerVersion() const;
	virtual SAString GetServerVersionString() const;

	virtual bool IsConnected() const;
	virtual bool IsAlive() const;
	virtual void Connect(
		const SAString& sDBString,
		const SAString& sUserID,
		const SAString& sPassword,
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

	virtual saConnectionHandles* NativeHandles();

	virtual ISACursor* NewCursor(SACommand* m_pCommand);

	virtual void CnvtInternalToNumeric(
		SANumeric& numeric,
		const void* pInternal,
		int nInternalSize);

	virtual void CnvtInternalToDateTime(
		SADateTime& date_time,
		const void* pInternal,
		int nInternalSize,
		int nNativeDataType);
	static void CnvtInternalToDateTime(
		SADateTime& date_time,
		const TIMESTAMP_STRUCT& Internal,
		int nNativeDataType);
	static void CnvtDateTimeToInternal(
		const SADateTime& date_time,
		TIMESTAMP_STRUCT& Internal);

	virtual void CnvtInternalToInterval(
		SAInterval& interval,
		const void* pInternal,
		int nInternalSize);
	static void CnvtInternalToInterval(
		SAInterval& interval,
		const SQL_INTERVAL_STRUCT& Internal);
	static void CnvtIntervalToInternal(
		const SAInterval& interval,
		SQL_INTERVAL_STRUCT& Internal);

	virtual void CnvtInternalToCursor(
		SACommand* pCursor,
		const void* pInternal);
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IinfConnection::IinfConnection(
	SAConnection* pSAConnection) : ISAConnection(pSAConnection)
{
	this->Reset();
}

IinfConnection::~IinfConnection()
{
}

infAPI& IinfConnection::DBAPI() const
{
	return *((infAPI*)m_pSAConnection->NativeAPI());
}

SQLINTEGER IinfConnection::LenDataAtExec()
{
	SQLSMALLINT retlen = 0;
	char szValue[10];
	DBAPI().Check(DBAPI().SQLGetInfo(
		m_handles.m_hdbc, SQL_NEED_LONG_DATA_LEN, szValue, (SQLSMALLINT)sizeof(szValue), &retlen), SQL_HANDLE_DBC, m_handles.m_hdbc);
	if (retlen > 0 && (*szValue == 'Y' || *szValue == 'y'))
		return SQL_LEN_DATA_AT_EXEC(MaxLongAtExecSize);
	//return SQL_LEN_DATA_AT_EXEC(0);

	return SQL_DATA_AT_EXEC;
}

/*virtual */
void IinfConnection::CnvtInternalToDateTime(
	SADateTime& date_time,
	const void* pInternal,
	int nInternalSize,
	int nNativeDataType)
{
	if (nInternalSize != int(sizeof(TIMESTAMP_STRUCT)))
		return;
	CnvtInternalToDateTime(date_time, *(const TIMESTAMP_STRUCT*)pInternal, nNativeDataType);
}

/*static */
void IinfConnection::CnvtInternalToDateTime(
	SADateTime& date_time,
	const TIMESTAMP_STRUCT& Internal,
	int nNativeDataType)
{
	switch (nNativeDataType)
	{
	case SQL_TIME:
	case SQL_TYPE_TIME:
		date_time = SADateTime(
			Internal.hour,
			Internal.minute,
			Internal.second,
			Internal.fraction);
		break;

	case SQL_DATE:		// == SQL_DATETIME
	case SQL_TYPE_DATE:
		date_time = SADateTime(
			Internal.year,
			Internal.month,
			Internal.day);
		break;

	case SQL_TYPE_TIMESTAMP:
	case SQL_TIMESTAMP:
	default:
		date_time = SADateTime(
			Internal.year,
			Internal.month,
			Internal.day,
			Internal.hour,
			Internal.minute,
			Internal.second,
			Internal.fraction);
		break;
	}
}

/*static */
void IinfConnection::CnvtDateTimeToInternal(
	const SADateTime& date_time,
	TIMESTAMP_STRUCT& Internal)
{
	SADateTime dt = SADateTime::currentDateTime();

	Internal.year = (SQLSMALLINT)(date_time.hasDate() ? date_time.GetYear() : dt.GetYear());
	Internal.month = (SQLUSMALLINT)(date_time.hasDate() ? date_time.GetMonth() : dt.GetMonth());
	Internal.day = (SQLUSMALLINT)(date_time.hasDate() ? date_time.GetDay() : dt.GetDay());

	Internal.hour = (SQLUSMALLINT)date_time.GetHour();
	Internal.minute = (SQLUSMALLINT)date_time.GetMinute();
	Internal.second = (SQLUSMALLINT)date_time.GetSecond();

	Internal.fraction = date_time.Fraction();
}

/*virtual */
void IinfConnection::CnvtInternalToInterval(
	SAInterval& interval,
	const void* pInternal,
	int nInternalSize)
{
	if (nInternalSize != int(sizeof(SQL_INTERVAL_STRUCT)))
		return;
	CnvtInternalToInterval(interval, *(const SQL_INTERVAL_STRUCT*)pInternal);
}

/*static */
void IinfConnection::CnvtInternalToInterval(
	SAInterval&/*interval*/,
	const SQL_INTERVAL_STRUCT&/*Internal*/)
{
	// TODO:
	/*
	SAInterval intVal;
	switch (Internal.interval_type)
	{
	case SQL_IS_YEAR:
	case SQL_IS_MONTH:
	case SQL_IS_YEAR_TO_MONTH:
		break;
	case SQL_IS_DAY:
	case SQL_IS_HOUR:
	case SQL_IS_MINUTE:
	case SQL_IS_SECOND:
	case SQL_IS_DAY_TO_HOUR:
	case SQL_IS_DAY_TO_MINUTE:
	case SQL_IS_DAY_TO_SECOND:
	case SQL_IS_HOUR_TO_MINUTE:
	case SQL_IS_HOUR_TO_SECOND:
	case SQL_IS_MINUTE_TO_SECOND:
		break;
	default:
		return;
	}
	*/
}

/*static */
void IinfConnection::CnvtIntervalToInternal(
	const SAInterval&/*interval*/,
	SQL_INTERVAL_STRUCT&/*Internal*/)
{
	// TODO:
}

/*virtual */
void IinfConnection::CnvtInternalToCursor(
	SACommand* /*pCursor*/,
	const void* /*pInternal*/)
{
	assert(false);
}

/*virtual */
int IinfConnection::GetClientVersion() const
{
	if (0 == DBAPI().GetClientVersion())	// has not been detected
	{
		if (IsConnected())
		{
			SAChar szInfoValue[1024];
			SQLSMALLINT cbInfoValue;
			DBAPI().SQLGetInfo(m_handles.m_hdbc, SQL_DRIVER_VER, szInfoValue, 1024, &cbInfoValue);
			szInfoValue[cbInfoValue / sizeof(TSAChar)] = 0;

			SAString sInfo;
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			sInfo.SetUTF16Chars(szInfoValue);
#else
			sInfo = szInfoValue;
#endif

			SAChar* sPoint;
			short nMajor = (short)sa_tcstol(sInfo, &sPoint, 10);
			assert(*sPoint == _TSA('.'));

			sPoint++;
			short nMinor = (short)sa_tcstol(sPoint, &sPoint, 10);
			return SA_MAKELONG(nMinor, nMajor);
		}
	}

	return DBAPI().GetClientVersion();
}

/*virtual */
int IinfConnection::GetServerVersion() const
{
	assert(m_handles.m_hdbc);

	SAChar szInfoValue[1024];
	SQLSMALLINT cbInfoValue;
	DBAPI().SQLGetInfo(m_handles.m_hdbc, SQL_DBMS_VER, szInfoValue, 1024, &cbInfoValue);
	szInfoValue[cbInfoValue / sizeof(TSAChar)] = 0;

	SAString sInfo;
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
	sInfo.SetUTF16Chars(szInfoValue);
#else
	sInfo = szInfoValue;
#endif

	SAChar* sPoint;
	short nMajor = (short)sa_tcstol(sInfo, &sPoint, 10);
	assert(*sPoint == _TSA('.'));
	sPoint++;
	short nMinor = (short)sa_tcstol(sPoint, &sPoint, 10);
	return SA_MAKELONG(nMinor, nMajor);
}

/*virtual */
SAString IinfConnection::GetServerVersionString() const
{
	assert(m_handles.m_hdbc);

	SAChar szInfoValue[1024];
	SQLSMALLINT cbInfoValue;
	DBAPI().SQLGetInfo(m_handles.m_hdbc, SQL_DBMS_NAME, szInfoValue, 1024, &cbInfoValue);
	szInfoValue[cbInfoValue / sizeof(TSAChar)] = 0;

	SAString sInfo;
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
	sInfo.SetUTF16Chars(szInfoValue);
#else
	sInfo = szInfoValue;
#endif

	SAString s = sInfo;
	s += _TSA(" Release ");

	DBAPI().SQLGetInfo(m_handles.m_hdbc, SQL_DBMS_VER, szInfoValue, 1024, &cbInfoValue);
	szInfoValue[cbInfoValue / sizeof(TSAChar)] = 0;

#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
	sInfo.SetUTF16Chars(szInfoValue);
#else
	sInfo = szInfoValue;
#endif

	s += sInfo;

	return s;
}

/*virtual */
bool IinfConnection::IsConnected() const
{
	return m_handles.m_hdbc != SQL_NULL_HDBC;
}

/*virtual */
bool IinfConnection::IsAlive() const
{
	try
	{
		SACommand cmd(m_pSAConnection, _TSA("select 1 from systables"));
		//SACommand cmd(m_pSAConnection, _TSA("sqlcolumns"));
		cmd.Execute();
	}
	catch (SAException&)
	{
		return false;
	}

	return true;
}

SQLHDBC IinfConnection::SafeAllocConnect()
{
	assert(DBAPI().m_hevn);

	SQLHDBC hdbc = SQL_NULL_HDBC;

	if (DBAPI().SQLAllocHandle)
		DBAPI().Check(DBAPI().SQLAllocHandle(SQL_HANDLE_DBC, DBAPI().m_hevn, &hdbc), SQL_HANDLE_ENV, DBAPI().m_hevn);
	else if (DBAPI().SQLAllocConnect)
		DBAPI().Check(DBAPI().SQLAllocConnect(DBAPI().m_hevn, &hdbc), SQL_HANDLE_ENV, DBAPI().m_hevn);
	else
		SAException::throwUserException(-1, _TSA("API bug"));

	return hdbc;
}

void IinfConnection::SafeFreeConnect(SQLHDBC hdbc)
{
	assert(hdbc);

	if (DBAPI().SQLFreeHandle)
		DBAPI().Check(DBAPI().SQLFreeHandle(SQL_HANDLE_DBC, hdbc), SQL_HANDLE_DBC, hdbc);
	else if (DBAPI().SQLFreeConnect)
		DBAPI().Check(DBAPI().SQLFreeConnect(hdbc), SQL_HANDLE_DBC, hdbc);
	else
		SAException::throwUserException(-1, _TSA("API bug"));
}

/*virtual */
void IinfConnection::Connect(
	const SAString& sDBString,
	const SAString& sUserID,
	const SAString& sPassword,
	saConnectionHandler_t fHandler)
{
	assert(DBAPI().m_hevn);
	assert(!m_handles.m_hdbc);

	try
	{
		m_handles.m_hdbc = SafeAllocConnect();

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PreConnectHandler);

#ifdef SQL_ATTR_USE_TRUSTED_CONTEXT
		if (sUserID.IsEmpty()) // trusted connection, also TCTX=1
			DBAPI().Check(DBAPI().SQLSetConnectAttr(m_handles.m_hdbc,
				SQL_ATTR_USE_TRUSTED_CONTEXT, (void*)SQL_TRUE, SQL_IS_INTEGER),
				SQL_HANDLE_DBC, m_handles.m_hdbc);
#endif

		if (SIZE_MAX == sDBString.Find(_TSA('=')))	// it's not a valid connection string, but it can be DSN name
			DBAPI().Check(DBAPI().SQLConnect(m_handles.m_hdbc,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
				(SQLTCHAR*)sDBString.GetUTF16Chars(), SQL_NTS,
				(SQLTCHAR*)sUserID.GetUTF16Chars(), SQL_NTS,
				(SQLTCHAR*)sPassword.GetUTF16Chars(), SQL_NTS),
#else
				(SQLTCHAR*)(const SAChar*)sDBString, SQL_NTS,
				(SQLTCHAR*)(const SAChar*)sUserID, SQL_NTS,
				(SQLTCHAR*)(const SAChar*)sPassword, SQL_NTS),
#endif
			SQL_HANDLE_DBC, m_handles.m_hdbc);
		else
		{
			SAString s = sDBString;
			if (!sUserID.IsEmpty())
			{
				s += _TSA(";UID=");
				s += sUserID;
			}
			if (!sPassword.IsEmpty())
			{
				s += _TSA(";PWD=");
				s += sPassword;
			}

			DBAPI().Check(DBAPI().SQLDriverConnect(m_handles.m_hdbc, NULL,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
				(SQLTCHAR*)s.GetUTF16Chars(),
#else
				(SQLTCHAR*)(const SAChar*)s,
#endif
				SQL_NTS, NULL, 0, 0, SQL_DRIVER_NOPROMPT),
				SQL_HANDLE_DBC, m_handles.m_hdbc);
		}

		char sVer[512];
		SQLSMALLINT StringLength;
		DBAPI().Check(DBAPI().SQLGetInfo(
			m_handles.m_hdbc,
			SQL_DRIVER_ODBC_VER,
			sVer,
			512,
			&StringLength), SQL_HANDLE_DBC, m_handles.m_hdbc);
		m_nDriverODBCVer = SAExtractVersionFromString(sVer);

		//SQLINTEGER val = SQL_TRUE;
		DBAPI().Check(
			DBAPI().SQLSetConnectAttr(m_handles.m_hdbc, SQL_INFX_ATTR_LO_AUTOMATIC, (SQLPOINTER)SQL_TRUE, SQL_IS_INTEGER),
			SQL_HANDLE_DBC, m_handles.m_hdbc);


		if (getOptionValue(_TSA("UseIDSISAMERRMSG"), false))
		{
			DBAPI().Check(
				DBAPI().SQLSetConnectAttr(m_handles.m_hdbc, SQL_INFX_ATTR_IDSISAMERRMSG, (SQLPOINTER)SQL_TRUE, SQL_IS_INTEGER),
				SQL_HANDLE_DBC, m_handles.m_hdbc);
		}

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PostConnectHandler);
	}
	catch (...)
	{
		// clean up
		if (m_handles.m_hdbc)
		{
			try
			{
				SafeFreeConnect(m_handles.m_hdbc);
			}
			catch (SAException&)
			{
			}

			m_handles.m_hdbc = SQL_NULL_HDBC;
		}

		throw;
	}
}

/*virtual */
void IinfConnection::Disconnect()
{
	assert(m_handles.m_hdbc);

	DBAPI().Check(DBAPI().SQLDisconnect(m_handles.m_hdbc), SQL_HANDLE_DBC, m_handles.m_hdbc);
	SafeFreeConnect(m_handles.m_hdbc);
	m_handles.m_hdbc = SQL_NULL_HDBC;

	m_nDriverODBCVer = 0l;
}

/*virtual */
void IinfConnection::Destroy()
{
	assert(m_handles.m_hdbc);

	DBAPI().SQLDisconnect(m_handles.m_hdbc);

	try
	{
		SafeFreeConnect(m_handles.m_hdbc);
	}
	catch (SAException&)
	{
	}
	m_handles.m_hdbc = SQL_NULL_HDBC;

	m_nDriverODBCVer = 0l;
}

/*virtual */
void IinfConnection::Reset()
{
	m_handles.m_hdbc = SQL_NULL_HDBC;

	m_nDriverODBCVer = 0l;
}

void IinfConnection::SafeCommit()
{
	assert(m_handles.m_hdbc);

	if (DBAPI().SQLEndTran)
		DBAPI().Check(DBAPI().SQLEndTran(SQL_HANDLE_DBC, m_handles.m_hdbc, SQL_COMMIT), SQL_HANDLE_DBC, m_handles.m_hdbc);
	else if (DBAPI().SQLTransact)
		DBAPI().Check(DBAPI().SQLTransact(DBAPI().m_hevn, m_handles.m_hdbc, SQL_COMMIT), SQL_HANDLE_DBC, m_handles.m_hdbc);
	else
		SAException::throwUserException(-1, _TSA("API bug"));
}

void IinfConnection::SafeRollback()
{
	assert(m_handles.m_hdbc);

	if (DBAPI().SQLEndTran)
		DBAPI().Check(DBAPI().SQLEndTran(SQL_HANDLE_DBC, m_handles.m_hdbc, SQL_ROLLBACK), SQL_HANDLE_DBC, m_handles.m_hdbc);
	else if (DBAPI().SQLTransact)
		DBAPI().Check(DBAPI().SQLTransact(DBAPI().m_hevn, m_handles.m_hdbc, SQL_ROLLBACK), SQL_HANDLE_DBC, m_handles.m_hdbc);
	else
		SAException::throwUserException(-1, _TSA("API bug"));
}

/*virtual */
void IinfConnection::Commit()
{
	SafeCommit();
}

/*virtual */
void IinfConnection::Rollback()
{
	SafeRollback();
}

//////////////////////////////////////////////////////////////////////
// IinfClient Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IinfClient::IinfClient()
{

}

IinfClient::~IinfClient()
{

}

/*virtual */
IsaAPI* IinfClient::QueryAPIInterface(SAOptions* /*pOptions*/)
{
	return new infAPI();
}

//////////////////////////////////////////////////////////////////////
// IinfCursor Class
//////////////////////////////////////////////////////////////////////

class IinfCursor : public ISACursor
{
	infCommandHandles	m_handles;
	SAString m_sStmtInf;

	SQLULEN m_cRowsToPrefetch;	// defined in SetSelectBuffers
	SQLULEN m_cRowsObtained;
	SQLULEN m_cRowCurrent;

	SAString CallSubProgramSQL();
	static SADataType_t CnvtNativeToStd(
		int nNativeType,
		SQLULEN nPrec,
		int nScale);
	SQLSMALLINT CnvtStdToNative(SADataType_t eDataType, int nativeType);
	SQLSMALLINT CnvtStdToNativeValueType(SADataType_t eDataType) const;

	void BindLongs();

	void SafeAllocStmt();
	void SafeFreeStmt();

	bool m_bResultSetCanBe;

	infAPI& DBAPI() const;
	IinfConnection& Connection() const;
	void Check(
		SQLRETURN return_code,
		SQLSMALLINT HandleType,
		SQLHANDLE Handle) const;

protected:
	virtual size_t InputBufferSize(
		const SAParam& Param) const;
	virtual size_t OutputBufferSize(
		SADataType_t eDataType,
		size_t nDataSize) const;
	virtual void SetFieldBuffer(
		int nCol,	// 1-based
		void* pInd,
		size_t nIndSize,
		void* pSize,
		size_t nSizeSize,
		void* pValue,
		size_t nValueSize);
	virtual bool ConvertIndicator(
		int nPos,	// 1-based
		int nNotConverted,
		SAValueRead& vr,
		ValueType_t eValueType,
		void* pInd, size_t nIndSize,
		void* pSize, size_t nSizeSize,
		size_t& nRealSize,
		size_t nBulkReadingBufPos) const;
	virtual bool IgnoreUnknownDataType();

public:
	IinfCursor(
		IinfConnection* pIinfConnection,
		SACommand* pCommand);
	virtual ~IinfCursor();

	virtual bool IsOpened();
	virtual void Open();
	virtual void Close();
	virtual void Destroy();
	virtual void Reset();

	virtual void Prepare(
		const SAString& sStmt,
		SACommandType_t eCmdType,
		int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);
	// binds parameters
	void Bind(
		int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);
	// executes statement
	virtual void Execute(
		int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);
	// cleans up after execute if needed, so the statement can be reexecuted
	virtual void UnExecute();
	virtual void Cancel();
	virtual bool ResultSetExists();
	virtual void DescribeFields(
		DescribeFields_cb_t fn);
	virtual void SetSelectBuffers();
	virtual bool FetchNext();
	virtual bool FetchPrior();
	virtual bool FetchFirst();
	virtual bool FetchLast();
	virtual bool FetchPos(int offset, bool Relative = false);

	virtual sa_uint64_t GetRowsAffected();

	virtual void ReadLongOrLOB(
		ValueType_t eValueType,
		SAValueRead& vr,
		void* pValue,
		size_t nFieldBufSize,
		saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize,
		void* pAddlData);

	virtual void DescribeParamSP();

	virtual saCommandHandles* NativeHandles();

	virtual void ConvertString(
		SAString& String,
		const void* pData,
		size_t nRealSize);
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IinfCursor::IinfCursor(
	IinfConnection* pIinfConnection,
	SACommand* pCommand) :
	ISACursor(pIinfConnection, pCommand)
{
	this->Reset();
}

/*virtual */
IinfCursor::~IinfCursor()
{
}

infAPI& IinfCursor::DBAPI() const
{
	return Connection().DBAPI();
}

IinfConnection& IinfCursor::Connection() const
{
	return *((IinfConnection*)m_pISAConnection);
}

void IinfCursor::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle) const
{
	DBAPI().Check(m_pCommand->CommandText(), return_code, HandleType, Handle);
}

/*virtual */
size_t IinfCursor::InputBufferSize(
	const SAParam& Param) const
{
	if (!Param.isNull())
	{
		switch (Param.DataType())
		{
		case SA_dtBool:
			return sizeof(unsigned char);	// SQL_C_BIT
		case SA_dtNumeric:
			return sizeof(SQL_NUMERIC_STRUCT);	// SQL_C_NUMERIC
		case SA_dtDateTime:
			return sizeof(TIMESTAMP_STRUCT);
		case SA_dtString:
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			return (Param.asString().GetUTF16CharsLength() * sizeof(TSAChar));
#else
			return (Param.asString().GetLength() * sizeof(TSAChar));
#endif
			//case SA_dtInterval:
			//	return sizeof(SQL_INTERVAL_STRUCT);
		case SA_dtLongBinary:
		case SA_dtLongChar:
		case SA_dtBLob:
		case SA_dtCLob:
			return 0;
		default:
			break;
		}
	}

	return ISACursor::InputBufferSize(Param);
}

/*static */
SADataType_t IinfCursor::CnvtNativeToStd(
	int dbtype,
	SQLULEN prec,
	int scale)
{
	SADataType_t eDataType = SA_dtUnknown;

	switch (dbtype)
	{
	case SQL_CHAR:		// Character string of fixed length
	case SQL_VARCHAR:	// Variable-length character string
	case SQL_WCHAR:		// Unicode character string of fixed length
	case SQL_WVARCHAR:	// Unicode variable-length character string
		eDataType = SA_dtString;
		break;
	case SQL_BINARY:
	case SQL_VARBINARY:
		eDataType = SA_dtBytes;
		break;
		//	case SQL_INFX_UDT_CLOB:
	case SQL_LONGVARCHAR:	// Variable-length character data
#ifdef SQL_WLONGVARCHAR
	case SQL_WLONGVARCHAR:	// Variable-length character data
#endif
		eDataType = SA_dtLongChar;
		break;
		//	case SQL_INFX_UDT_BLOB:
	case SQL_LONGVARBINARY: // Variable-length binary data
		eDataType = SA_dtLongBinary;
		break;
	case SQL_DECIMAL:
	case SQL_NUMERIC:
		if (scale <= 0)	// check for exact type
		{
			if (prec < 5)
				eDataType = SA_dtShort;
			else if (prec < 10)
				eDataType = SA_dtInt32;
			else if (prec < 20)
				eDataType = SA_dtInt64;
			else
				eDataType = SA_dtNumeric;
		}
		else
			eDataType = SA_dtNumeric;
		break;
	case SQL_SMALLINT:
		eDataType = SA_dtShort;
		break;
	case SQL_INTEGER:
		eDataType = SA_dtInt32;
		break;
	case SQL_BIGINT:
	case SQL_INFX_BIGINT:
		eDataType = SA_dtInt64;
		break;
	case SQL_REAL:
		eDataType = SA_dtDouble;
		break;
	case SQL_FLOAT:
		eDataType = SA_dtDouble;
		break;
	case SQL_DOUBLE:
		eDataType = SA_dtDouble;
		break;
	case SQL_BIT:	// Single bit binary data
		eDataType = SA_dtBool;
		break;
	case SQL_TINYINT:
		eDataType = SA_dtShort;
		break;
	case SQL_TIME:
	case SQL_DATE:		// == SQL_DATETIME
	case SQL_TIMESTAMP:
	case SQL_TYPE_DATE:
	case SQL_TYPE_TIME:
	case SQL_TYPE_TIMESTAMP:
		eDataType = SA_dtDateTime;
		break;
	case SQL_INTERVAL_YEAR:
	case SQL_INTERVAL_MONTH:
	case SQL_INTERVAL_DAY:
	case SQL_INTERVAL_HOUR:
	case SQL_INTERVAL_MINUTE:
	case SQL_INTERVAL_SECOND:
	case SQL_INTERVAL_YEAR_TO_MONTH:
	case SQL_INTERVAL_DAY_TO_HOUR:
	case SQL_INTERVAL_DAY_TO_MINUTE:
	case SQL_INTERVAL_DAY_TO_SECOND:
	case SQL_INTERVAL_HOUR_TO_MINUTE:
	case SQL_INTERVAL_HOUR_TO_SECOND:
	case SQL_INTERVAL_MINUTE_TO_SECOND:
		//eDataType = SA_dtInterval;
		eDataType = SA_dtString;
		break;
	default:
		eDataType = SA_dtUnknown;
		break;
	}


	return eDataType;
}

SQLSMALLINT IinfCursor::CnvtStdToNativeValueType(SADataType_t eDataType) const
{
	SQLSMALLINT ValueType;

	switch (eDataType)
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownDataType, -1, IDS_UNKNOWN_DATA_TYPE);
	case SA_dtBool:
		ValueType = SQL_C_BIT;
		break;
	case SA_dtShort:
		ValueType = SQL_C_SSHORT;
		break;
	case SA_dtUShort:
		ValueType = SQL_C_USHORT;
		break;
	case SA_dtInt32:
		ValueType = SQL_C_SLONG;
		break;
	case SA_dtUInt32:
		ValueType = SQL_C_ULONG;
		break;
	case SA_dtInt64:
		ValueType = SQL_C_SBIGINT;
		break;
	case SA_dtUInt64:
		ValueType = SQL_C_UBIGINT;
		break;
	case SA_dtDouble:
		ValueType = SQL_C_DOUBLE;
		break;
	case SA_dtNumeric:
		ValueType = SQL_C_NUMERIC;
		break;
	case SA_dtDateTime:
		ValueType = SQL_C_TYPE_TIMESTAMP;
		break;
	case SA_dtString:
		ValueType = SQL_C_TCHAR;
		break;
	case SA_dtBytes:
		ValueType = SQL_C_BINARY;
		break;
	case SA_dtLongBinary:
	case SA_dtBLob:
		ValueType = SQL_C_BINARY;
		break;
	case SA_dtLongChar:
	case SA_dtCLob:
		ValueType = SQL_C_TCHAR;
		break;
	case SA_dtInterval:
		ValueType = SQL_C_DEFAULT;
		break;
	default:
		ValueType = 0;
		assert(false);
	}

	if (Connection().m_nDriverODBCVer < 0x00030000)
	{
		switch (eDataType)
		{
		case SA_dtDateTime:
			ValueType = SQL_C_TIMESTAMP;
		default:
			break;
		}
	}

	return ValueType;
}

SQLSMALLINT IinfCursor::CnvtStdToNative(SADataType_t eDataType, int nativeType)
{
	SQLSMALLINT dbtype;

	switch (eDataType)
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownDataType, -1, IDS_UNKNOWN_DATA_TYPE);
	case SA_dtBool:
		dbtype = SQL_BIT;
		break;
	case SA_dtShort:
		dbtype = SQL_SMALLINT;
		break;
	case SA_dtUShort:
		dbtype = SQL_SMALLINT;
		break;
	case SA_dtInt32:
		dbtype = SQL_INTEGER;
		break;
	case SA_dtUInt32:
		dbtype = SQL_INTEGER;
		break;
	case SA_dtInt64:
		dbtype = SQL_BIGINT;
		break;
	case SA_dtUInt64:
		dbtype = SQL_BIGINT;
		break;
	case SA_dtDouble:
		dbtype = SQL_DOUBLE;
		break;
	case SA_dtNumeric:
		dbtype = SQL_NUMERIC;
		break;
	case SA_dtDateTime:
		dbtype = SQL_TYPE_TIMESTAMP;
		break;
	case SA_dtString:
		// SQL_UNICODE is only for old versions but infxsql.h uses it even for driver version 3.70
		// Below is not correct but OK for all modern versions.
		if (nativeType == SQL_WCHAR || nativeType == SQL_WVARCHAR || nativeType == SQL_WLONGVARCHAR)
			dbtype = DBAPI().SQLSetEnvAttr ? SQL_WVARCHAR : SQL_UNICODE_VARCHAR;
		else if (nativeType == SQL_CHAR || nativeType == SQL_VARCHAR || nativeType == SQL_LONGVARCHAR)
			dbtype = SQL_VARCHAR;
		else
#ifdef SA_UNICODE
			dbtype = DBAPI().SQLSetEnvAttr ? SQL_WVARCHAR : SQL_UNICODE_VARCHAR;
#else
			dbtype = SQL_VARCHAR;
#endif
		break;
	case SA_dtBytes:
		dbtype = SQL_BINARY;
		break;
	case SA_dtLongBinary:
	case SA_dtBLob:
		dbtype = SQL_LONGVARBINARY;
		break;
	case SA_dtLongChar:
	case SA_dtCLob:
		// SQL_UNICODE is only for old versions but infxsql.h uses it even for driver version 3.70
		// Below is not correct but OK for all modern versions.
		if (nativeType == SQL_WCHAR || nativeType == SQL_WVARCHAR || nativeType == SQL_WLONGVARCHAR)
			dbtype = DBAPI().SQLSetEnvAttr ? SQL_WLONGVARCHAR : SQL_UNICODE_LONGVARCHAR;
		else if (nativeType == SQL_CHAR || nativeType == SQL_VARCHAR || nativeType == SQL_LONGVARCHAR)
			dbtype = SQL_LONGVARCHAR;
		else
#ifdef SA_UNICODE
			dbtype = DBAPI().SQLSetEnvAttr ? SQL_WLONGVARCHAR : SQL_UNICODE_LONGVARCHAR;
#else
			dbtype = SQL_LONGVARCHAR;
#endif
		break;
	default:
		dbtype = 0;
		assert(false);
	}

	return dbtype;
}

/*virtual */
bool IinfCursor::IsOpened()
{
	return m_handles.m_hstmt != SQL_NULL_HSTMT;
}

/*virtual */
void IinfCursor::Open()
{
	SafeAllocStmt();

	if (isSetScrollable())
	{
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt,
			SQL_ATTR_CONCURRENCY, (SQLPOINTER)SQL_CONCUR_LOCK, SQL_IS_INTEGER);
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt,
			SQL_ATTR_CURSOR_TYPE, (SQLPOINTER)SQL_CURSOR_DYNAMIC, SQL_IS_INTEGER);
	}

	SAString sOption = m_pCommand->Option(_TSA("SQL_ATTR_QUERY_TIMEOUT"));
	if (!sOption.IsEmpty())
	{
		SQLPOINTER attrVal = (SQLPOINTER)SA_INT_TO_PTR(sa_tstoi((const SAChar*)sOption));
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt,
			SQL_ATTR_QUERY_TIMEOUT, attrVal, SQL_IS_UINTEGER);
	}

	sOption = m_pCommand->Option(_TSA("SetCursorName"));
	if (!sOption.IsEmpty())
		Check(DBAPI().SQLSetCursorName(m_handles.m_hstmt,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			(SQLTCHAR*)sOption.GetUTF16Chars(),
#else
			(SQLTCHAR*)(const SAChar*)sOption,
#endif
			SQL_NTS), SQL_HANDLE_STMT, m_handles.m_hstmt);
}

void IinfCursor::SafeAllocStmt()
{
	assert(m_handles.m_hstmt == SQL_NULL_HSTMT);
	if (DBAPI().SQLAllocHandle)
		Check(DBAPI().SQLAllocHandle(SQL_HANDLE_STMT, Connection().m_handles.m_hdbc, &m_handles.m_hstmt),
			SQL_HANDLE_DBC, Connection().m_handles.m_hdbc);
	else
		Check(DBAPI().SQLAllocStmt(Connection().m_handles.m_hdbc, &m_handles.m_hstmt),
			SQL_HANDLE_DBC, Connection().m_handles.m_hdbc);
	assert(m_handles.m_hstmt != SQL_NULL_HSTMT);
}

void IinfCursor::SafeFreeStmt()
{
	if (DBAPI().SQLFreeHandle)
		Check(DBAPI().SQLFreeHandle(SQL_HANDLE_STMT, m_handles.m_hstmt), SQL_HANDLE_STMT, m_handles.m_hstmt);
	else
		Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_DROP), SQL_HANDLE_STMT, m_handles.m_hstmt);

	m_handles.m_hstmt = SQL_NULL_HSTMT;
}

/*virtual */
void IinfCursor::Close()
{
	assert(m_handles.m_hstmt != SQL_NULL_HSTMT);

	SafeFreeStmt();
}

/*virtual */
void IinfCursor::Destroy()
{
	assert(m_handles.m_hstmt != SQL_NULL_HSTMT);

	try
	{
		SafeFreeStmt();
	}
	catch (SAException&)
	{
	}

	m_handles.m_hstmt = SQL_NULL_HSTMT;
}

/*virtual */
void IinfCursor::Reset()
{
	m_handles.m_hstmt = SQL_NULL_HSTMT;
	m_bResultSetCanBe = false;
}

/*virtual */
ISACursor* IinfConnection::NewCursor(SACommand* m_pCommand)
{
	return new IinfCursor(this, m_pCommand);
}

/*virtual */
void IinfCursor::Prepare(
	const SAString& sStmt,
	SACommandType_t eCmdType,
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	SAString sStmtInf;
	size_t nPos = 0l;
	int i;
	switch (eCmdType)
	{
	case SA_CmdSQLStmt:
		// replace bind variables with '?' place holder
		for (i = 0; i < nPlaceHolderCount; i++)
		{
			sStmtInf += sStmt.Mid(nPos, ppPlaceHolders[i]->getStart() - nPos);
			sStmtInf += _TSA("?");
			nPos = ppPlaceHolders[i]->getEnd() + 1;
		}
		// copy tail
		if (nPos < sStmt.GetLength())
			sStmtInf += sStmt.Mid(nPos);
		break;
	case SA_CmdStoredProc:
		sStmtInf = CallSubProgramSQL();
		break;
	case SA_CmdSQLStmtRaw:
		sStmtInf = sStmt;
		break;
	default:
		assert(false);
	}

	// a bit of clean up
	Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_CLOSE), SQL_HANDLE_STMT, m_handles.m_hstmt);
	Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_UNBIND), SQL_HANDLE_STMT, m_handles.m_hstmt);
	Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_RESET_PARAMS), SQL_HANDLE_STMT, m_handles.m_hstmt);

	SA_TRACE_CMD(sStmtInf);
	if (getOptionValue(_TSA("ExecDirect"), false))
		m_sStmtInf = sStmtInf;
	else
		Check(DBAPI().SQLPrepare(m_handles.m_hstmt,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			(SQLTCHAR*)sStmtInf.GetUTF16Chars(),
#else
			(SQLTCHAR*)(const SAChar*)sStmtInf,
#endif
			SQL_NTS), SQL_HANDLE_STMT, m_handles.m_hstmt);
}

SAString IinfCursor::CallSubProgramSQL()
{
	int nParams = m_pCommand->ParamCount();

	SAString sSQL = _TSA("{");

	// check for Return parameter
	int i;
	for (i = 0; i < nParams; ++i)
	{
		const SAParam& Param = m_pCommand->ParamByIndex(i);
		if (Param.ParamDirType() == SA_ParamReturn)
		{
			sSQL += _TSA("?=");
			break;
		}
	}
	sSQL += _TSA("call ");
	sSQL += m_pCommand->CommandText();

	// specify parameters
	SAString sParams;
	for (i = 0; i < nParams; ++i)
	{
		const SAParam& Param = m_pCommand->ParamByIndex(i);
		if (Param.ParamDirType() == SA_ParamReturn)
			continue;

		if (!sParams.IsEmpty())
			sParams += _TSA(", ");
		sParams += _TSA("?");
	}
	// Informix specific: unlike other drivers
	// if SP with no parameters is called it should have "()"
	sSQL += _TSA("(");
	if (!sParams.IsEmpty())
	{
		sSQL += sParams;
	}
	sSQL += _TSA(")");

	sSQL += _TSA("}");
	return sSQL;
}

void IinfCursor::BindLongs()
{
	SQLRETURN retcode;
	SQLPOINTER ValuePtr;

	try
	{
		while ((retcode = DBAPI().SQLParamData(m_handles.m_hstmt, &ValuePtr)) == SQL_NEED_DATA)
		{
			SAParam* pParam = (SAParam*)ValuePtr;
			size_t nActualWrite;
			SAPieceType_t ePieceType = SA_FirstPiece;
			void* pBuf;

			SADummyConverter DummyConverter;
			ISADataConverter* pIConverter = &DummyConverter;
			size_t nCnvtSize, nCnvtPieceSize = 0;
			SAPieceType_t eCnvtPieceType;
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			bool bUnicode = pParam->ParamType() == SA_dtCLob || pParam->DataType() == SA_dtCLob ||
				pParam->ParamType() == SA_dtLongChar || pParam->DataType() == SA_dtLongChar;
			SAUnicodeUTF16Converter UnicodeUtf2Converter;
			if (bUnicode)
				pIConverter = &UnicodeUtf2Converter;
#endif
			do
			{
				nActualWrite = pParam->InvokeWriter(ePieceType, IinfConnection::MaxLongAtExecSize, pBuf);
				pIConverter->PutStream((unsigned char*)pBuf, nActualWrite, ePieceType);
				// smart while: initialize nCnvtPieceSize before calling pIConverter->GetStream
				while (nCnvtPieceSize = nActualWrite,
					pIConverter->GetStream((unsigned char*)pBuf, nCnvtPieceSize, nCnvtSize, eCnvtPieceType))
					Check(DBAPI().SQLPutData(m_handles.m_hstmt, pBuf, nCnvtSize),
						SQL_HANDLE_STMT, m_handles.m_hstmt);

				if (ePieceType == SA_LastPiece)
					break;
			} while (nActualWrite != 0);
		}
	}
	catch (SAException&)
	{
		DBAPI().SQLCancel(m_handles.m_hstmt);
		throw;
	}

	if (retcode != SQL_NO_DATA && retcode != SQL_NEED_DATA)
		Check(retcode, SQL_HANDLE_STMT, m_handles.m_hstmt);
}

/*virtual */
void IinfCursor::UnExecute()
{
	m_bResultSetCanBe = false;
}

void IinfCursor::Bind(
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	// we should bind for every place holder ('?')
	AllocBindBuffer(nPlaceHolderCount, ppPlaceHolders,
		sizeof(SQLLEN), 0);
	void* pBuf = m_pParamBuffer;

	for (int i = 0; i < nPlaceHolderCount; ++i)
	{
		SAParam& Param = *ppPlaceHolders[i]->getParam();

		void* pInd;
		void* pSize;
		size_t nDataBufSize;
		void* pValue;
		IncParamBuffer(pBuf, pInd, pSize, nDataBufSize, pValue);

		SADataType_t eDataType = Param.DataType();
		SADataType_t eParamType = Param.ParamType();
		if (eParamType == SA_dtUnknown)
			eParamType = eDataType;	// assume
		// SA_dtUnknown can be used to bind NULL
		// but some type should be set in that case as well
		SQLSMALLINT ParameterType = CnvtStdToNative(
			eParamType == SA_dtUnknown ? SA_dtString : eParamType, Param.ParamNativeType());
		SQLSMALLINT ValueType = CnvtStdToNativeValueType(
			eDataType == SA_dtUnknown ? SA_dtString : eDataType);

		SQLLEN* StrLen_or_IndPtr = (SQLLEN*)pInd;
		SQLPOINTER ParameterValuePtr = (SQLPOINTER)pValue;
		SQLLEN BufferLength = (SQLLEN)nDataBufSize;
		SQLULEN ColumnSize = (SQLULEN)Param.ParamSize();
		if (!ColumnSize)	// not set explicitly
			ColumnSize = BufferLength;

		SQLSMALLINT InputOutputType;
		switch (Param.ParamDirType())
		{
		case SA_ParamInput:
			InputOutputType = SQL_PARAM_INPUT;
			break;
		case SA_ParamOutput:
			InputOutputType = SQL_PARAM_OUTPUT;
			break;
		case SA_ParamInputOutput:
			InputOutputType = SQL_PARAM_INPUT_OUTPUT;
			break;
		default:
			assert(Param.ParamDirType() == SA_ParamReturn);
			InputOutputType = SQL_PARAM_OUTPUT;
		}

		// this code is not required for a good
		// ODBC driver but it is added for safety reasons
		// This code will avoid a problem if a driver checks this
		// indicator on input even for pure outputs
		*StrLen_or_IndPtr = SQL_NULL_DATA;			// field is null

		if (isInputParam(Param))
		{
			if (Param.isNull())
				*StrLen_or_IndPtr = SQL_NULL_DATA;		// field is null
			else
				*StrLen_or_IndPtr = InputBufferSize(Param);	// field is not null

			if (!Param.isNull())
			{
				switch (eDataType)
				{
				case SA_dtUnknown:
					throw SAException(SA_Library_Error, SA_Library_Error_UnknownParameterType, m_pCommand->CommandText(), -1, IDS_UNKNOWN_PARAMETER_TYPE, (const SAChar*)Param.Name());
				case SA_dtBool:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(unsigned char));
					*(unsigned char*)ParameterValuePtr = (unsigned char)Param.asBool();
					break;
				case SA_dtShort:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(short));
					*(short*)ParameterValuePtr = Param.asShort();
					break;
				case SA_dtUShort:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(unsigned short));
					*(unsigned short*)ParameterValuePtr = Param.asUShort();
					break;
				case SA_dtInt32:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(sa_int32_t));
					*(sa_int32_t*)ParameterValuePtr = (int)Param.asInt32();
					break;
				case SA_dtUInt32:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(sa_uint32_t));
					*(sa_uint32_t*)ParameterValuePtr = Param.asUInt32();
					break;
				case SA_dtInt64:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(sa_int64_t));
					*(sa_int64_t*)ParameterValuePtr = Param.asInt64();
					break;
				case SA_dtUInt64:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(sa_uint64_t));
					*(sa_uint64_t*)ParameterValuePtr = Param.asUInt64();
					break;
				case SA_dtDouble:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(double));
					*(double*)ParameterValuePtr = Param.asDouble();
					break;
				case SA_dtNumeric:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(SQL_NUMERIC_STRUCT));
					IinfConnection::CnvtNumericToInternal(
						Param.asNumeric(),
						*(SQL_NUMERIC_STRUCT*)ParameterValuePtr);
					break;
				case SA_dtDateTime:
					assert(*StrLen_or_IndPtr == (SQLLEN)sizeof(TIMESTAMP_STRUCT));
					IinfConnection::CnvtDateTimeToInternal(
						Param.asDateTime(),
						*(TIMESTAMP_STRUCT*)ParameterValuePtr);
					break;
				case SA_dtString:
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
					assert(*StrLen_or_IndPtr == (SQLLEN)(Param.asString().GetUTF16CharsLength() * sizeof(TSAChar)));
#else
					assert(*StrLen_or_IndPtr == (SQLLEN)(Param.asString().GetLength() * sizeof(TSAChar)));
#endif
					memcpy(ParameterValuePtr,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
						Param.asString().GetUTF16Chars(),
#else
						(const SAChar*)Param.asString(),
#endif
						* StrLen_or_IndPtr);
					break;
				case SA_dtBytes:
					assert(*StrLen_or_IndPtr == (SQLLEN)Param.asBytes().GetBinaryLength());
					memcpy(ParameterValuePtr, (const void*)Param.asBytes(), *StrLen_or_IndPtr);
					break;
				case SA_dtLongBinary:
				case SA_dtBLob:
				case SA_dtLongChar:
				case SA_dtCLob:
					assert(*StrLen_or_IndPtr == 0);
					*StrLen_or_IndPtr = Connection().LenDataAtExec();
					break;
				default:
					assert(false);
				}
			}

			if (Param.isDefault())
				*StrLen_or_IndPtr = SQL_DEFAULT_PARAM;
		}

		if (isLongOrLob(eDataType))
		{
			Check(DBAPI().SQLBindParameter(
				m_handles.m_hstmt,
				(SQLUSMALLINT)(i + 1),
				InputOutputType,
				ValueType,
				ParameterType,
				0, // ColumnSize
				0, // DecimalDigits
				&Param,	// ParameterValuePtr - context
				0, // Buffer length
				StrLen_or_IndPtr), SQL_HANDLE_STMT, m_handles.m_hstmt);
		}
		else if (eDataType == SA_dtNumeric)
		{
			SQLSMALLINT Precision;
			SQLSMALLINT Scale;

			switch (InputOutputType)
			{
			case SQL_PARAM_INPUT:
				// use precision and scale of input data
				Precision = (SQLSMALLINT)Param.asNumeric().precision;
				Scale = (SQLSMALLINT)Param.asNumeric().scale;
				break;
			case SQL_PARAM_OUTPUT:
				// set precision and scale for return value
				Precision = (SQLSMALLINT)Param.ParamPrecision();
				Scale = (SQLSMALLINT)Param.ParamScale();
				break;
			case SQL_PARAM_INPUT_OUTPUT:
				if (Param.isNull())
				{
					// Param is INOUT but we do not really bind anything
					// It allows us to optimize precision and scale for return value
					Precision = (SQLSMALLINT)Param.ParamPrecision();
					Scale = (SQLSMALLINT)Param.ParamScale();
				}
				else
				{
					// Param is INOUT but we have to
					// use the scale of input data
					// Precision is set to fit bigger number
					Precision = (SQLSMALLINT)sa_max(Param.asNumeric().precision, Param.ParamPrecision());
					Scale = (SQLSMALLINT)Param.asNumeric().scale;
				}
				break;
			default:
				assert(false);
				Precision = 0;
				Scale = 0;
			}

			Check(DBAPI().SQLBindParameter(
				m_handles.m_hstmt,
				(SQLUSMALLINT)(i + 1),
				InputOutputType,
				ValueType,
				ParameterType,
				Precision,	// ColumnSize
				Scale,		// DecimalDigits
				ParameterValuePtr,
				BufferLength,
				StrLen_or_IndPtr), SQL_HANDLE_STMT, m_handles.m_hstmt);

			// TODO: see DB2
		}
		else
		{
			Check(DBAPI().SQLBindParameter(
				m_handles.m_hstmt,
				(SQLUSMALLINT)(i + 1),
				InputOutputType,
				ValueType,
				ParameterType,
				ColumnSize,
				0,	// DecimalDigits
				ParameterValuePtr,
				BufferLength,
				StrLen_or_IndPtr), SQL_HANDLE_STMT, m_handles.m_hstmt);
		}
	}
}

/*virtual */
void IinfCursor::Execute(
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	if (nPlaceHolderCount)
		Bind(nPlaceHolderCount, ppPlaceHolders);

	SQLRETURN rc;
	Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_CLOSE), SQL_HANDLE_STMT, m_handles.m_hstmt);

	if (getOptionValue(_TSA("ExecDirect"), false))
		rc = DBAPI().SQLExecDirect(m_handles.m_hstmt,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			(SQLTCHAR*)m_sStmtInf.GetUTF16Chars(),
#else
			(SQLTCHAR*)(const SAChar*)m_sStmtInf,
#endif
			SQL_NTS);
	else
		rc = DBAPI().SQLExecute(m_handles.m_hstmt);

	if (rc != SQL_NEED_DATA)
	{
		if (rc != SQL_NO_DATA)	// SQL_NO_DATA is OK for DELETEs or UPDATEs that haven't affected any rows
			Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
	}
	else
		BindLongs();

	m_bResultSetCanBe = true;

	ConvertOutputParams();	// if any
}

/*virtual */
void IinfCursor::Cancel()
{
	Check(DBAPI().SQLCancel(
		m_handles.m_hstmt), SQL_HANDLE_STMT, m_handles.m_hstmt);
}

/*virtual */
bool IinfCursor::ResultSetExists()
{
	if (!m_bResultSetCanBe)
		return false;

	SQLSMALLINT ColumnCount;
	Check(DBAPI().SQLNumResultCols(
		m_handles.m_hstmt, &ColumnCount), SQL_HANDLE_STMT, m_handles.m_hstmt);
	return (ColumnCount > 0);
}

/*virtual */
void IinfCursor::DescribeFields(
	DescribeFields_cb_t fn)
{
	// Unbind all early binded result set columns
	Check(DBAPI().SQLFreeStmt(m_handles.m_hstmt, SQL_UNBIND),
		SQL_HANDLE_STMT, m_handles.m_hstmt);

	SQLSMALLINT ColumnCount;
	Check(DBAPI().SQLNumResultCols(m_handles.m_hstmt, &ColumnCount), SQL_HANDLE_STMT, m_handles.m_hstmt);

	for (SQLSMALLINT nField = 1; nField <= ColumnCount; ++nField)
	{
		SQLTCHAR szColName[1024];
		SQLSMALLINT nColLen;
		SQLSMALLINT DataType;
		SQLULEN ColumnSize = 0l;
		SQLSMALLINT Nullable;
		SQLSMALLINT DecimalDigits;

		Check(DBAPI().SQLDescribeCol(
			m_handles.m_hstmt,
			nField,
			szColName,
			1024,
			&nColLen,
			&DataType,
			&ColumnSize,
			&DecimalDigits,
			&Nullable), SQL_HANDLE_STMT, m_handles.m_hstmt);

		SAString sColName;
		if (0 == nColLen)
		{
			// Ifx ODBC can't set a name e.g. if count/max/... is used
			// Create automatic name
			sColName.Format(_TSA("_ac%d"), nField);
		}
		else
		{
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
			sColName.SetUTF16Chars(szColName, nColLen);
#else
			sColName = SAString((const SAChar*)szColName, nColLen);
#endif
		}
		SQLLEN unused = 0;
		nColLen = 0;
		DBAPI().SQLColAttribute(m_handles.m_hstmt, nField,
			SQL_DESC_BASE_COLUMN_NAME, szColName, 1024, &nColLen, &unused);
		SAString sColBaseName;
#ifdef SA_UNICODE
		sColBaseName.SetUTF16Chars(szColName, nColLen);
#else
		sColBaseName = SAString((const SAChar*)szColName, nColLen);
#endif
		nColLen = 0;
		DBAPI().SQLColAttribute(m_handles.m_hstmt, nField,
			SQL_DESC_TABLE_NAME, szColName, 1024, &nColLen, &unused);
		SAString sColBaseTableName;
#ifdef SA_UNICODE
		sColBaseTableName.SetUTF16Chars(szColName, nColLen);
#else
		sColBaseTableName = SAString((const SAChar*)szColName, nColLen);
#endif
		nColLen = 0;
		DBAPI().SQLColAttribute(m_handles.m_hstmt, nField,
			SQL_DESC_CATALOG_NAME, szColName, 1024, &nColLen, &unused);
		SAString sColCatalogName;
#ifdef SA_UNICODE
		sColCatalogName.SetUTF16Chars(szColName, nColLen);
#else
		sColCatalogName = SAString((const SAChar*)szColName, nColLen);
#endif

		(m_pCommand->*fn)(
			sColName,
			CnvtNativeToStd(DataType, ColumnSize, DecimalDigits),
			(int)DataType,
			ColumnSize,
			(int)ColumnSize,
			DecimalDigits,
			Nullable == SQL_NO_NULLS,
			(int)ColumnCount);
	}
}

/*virtual */
sa_uint64_t IinfCursor::GetRowsAffected()
{
	assert(m_handles.m_hstmt != SQL_NULL_HSTMT);

	SQLLEN RowCount = -1l;

	Check(DBAPI().SQLRowCount(m_handles.m_hstmt, &RowCount), SQL_HANDLE_STMT, m_handles.m_hstmt);
	return (sa_uint64_t)RowCount;
}

/*virtual */
size_t IinfCursor::OutputBufferSize(
	SADataType_t eDataType,
	size_t nDataSize) const
{
	switch (eDataType)
	{
	case SA_dtBool:
		return sizeof(unsigned char);	// SQL_C_BIT
	case SA_dtNumeric:
		return sizeof(SQL_NUMERIC_STRUCT);	// SQL_C_NUMERIC
	case SA_dtString:
		return (sizeof(TSAChar) * (nDataSize + 1));	// always allocate space for NULL
	case SA_dtDateTime:
		return sizeof(TIMESTAMP_STRUCT);
		//case SA_dtInterval:
		//	return sizeof(SQL_INTERVAL_STRUCT);
	case SA_dtLongBinary:
	case SA_dtLongChar:
		return 0;
	case SA_dtUnknown: // we have to ignore unknown data types
		return 0;
	default:
		break;
	}

	return ISACursor::OutputBufferSize(eDataType, nDataSize);
}

/*virtual */
void IinfCursor::SetFieldBuffer(
	int nCol,	// 1-based
	void* pInd,
	size_t nIndSize,
	void* /*pSize*/,
	size_t/* nSizeSize*/,
	void* pValue,
	size_t nBufSize)
{
	assert(nIndSize == sizeof(SQLLEN));
	if (nIndSize != sizeof(SQLLEN))
	{
		return;
	}

	SAField& Field = m_pCommand->Field(nCol);

	if (Field.FieldType() == SA_dtUnknown) // ignore unknown field type
	{
		return;
	}

	SQLSMALLINT TargetType = CnvtStdToNativeValueType(Field.FieldType());
	bool bLong = false;
	switch (Field.FieldType())
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownColumnType, m_pCommand->CommandText(), -1, IDS_UNKNOWN_COLUMN_TYPE, (const SAChar*)Field.Name());
	case SA_dtBool:
		assert(nBufSize == sizeof(unsigned char));
		break;
	case SA_dtShort:
	case SA_dtUShort:
		assert(nBufSize == sizeof(short));
		break;
	case SA_dtInt32:
		assert(nBufSize == sizeof(sa_int32_t));
		break;
	case SA_dtUInt32:
		assert(nBufSize == sizeof(sa_uint32_t));
		break;
	case SA_dtInt64:
	case SA_dtUInt64:
		assert(nBufSize == sizeof(sa_int64_t));
		break;
	case SA_dtDouble:
		assert(nBufSize == sizeof(double));
		break;
	case SA_dtNumeric:
		assert(nBufSize == sizeof(SQL_NUMERIC_STRUCT));
		break;
	case SA_dtDateTime:
		assert(nBufSize == sizeof(TIMESTAMP_STRUCT));
		break;
		//case SA_dtInterval:
		//	assert(nBufSize == sizeof(SQL_INTERVAL_STRUCT));
		//	break;
	case SA_dtBytes:
		assert(nBufSize == (unsigned int)Field.FieldSize());
		break;
	case SA_dtString:
		assert(nBufSize == (unsigned int)(sizeof(TSAChar) * (Field.FieldSize() + 1)));
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(nBufSize == 0);
		bLong = true;
		break;
	default:
		TargetType = 0;
		assert(false);	// unknown type
	}

	if (!bLong)
	{
		Check(DBAPI().SQLBindCol(
			m_handles.m_hstmt,
			(SQLUSMALLINT)nCol,
			TargetType,
			pValue,
			(SQLLEN)nBufSize,
			(SQLLEN*)pInd), SQL_HANDLE_STMT, m_handles.m_hstmt);

		// TODO : see DB2
	}
}

/*virtual */
void IinfCursor::SetSelectBuffers()
{
	SAString sOption = m_pCommand->Option(SACMD_PREFETCH_ROWS);
	if (!sOption.IsEmpty())
	{
		int cLongs = FieldCount(4, SA_dtLongBinary, SA_dtLongChar, SA_dtBLob, SA_dtCLob);
		if (cLongs)	// do not use bulk fetch if there are text or image columns
			m_cRowsToPrefetch = 1l;
		else
		{
			m_cRowsToPrefetch = sa_tstoi(sOption);
			if (!m_cRowsToPrefetch)
				m_cRowsToPrefetch = 1l;
		}
	}
	else
		m_cRowsToPrefetch = 1l;

	m_cRowsObtained = 0l;
	m_cRowCurrent = 0l;

	// set the SQL_ATTR_ROW_BIND_TYPE statement attribute to use
	// column-wise binding.
	Check(
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt, SQL_ATTR_ROW_BIND_TYPE, SQL_BIND_BY_COLUMN, 0),
		SQL_HANDLE_STMT, m_handles.m_hstmt);
	// Declare the rowset size with the SQL_ATTR_ROW_ARRAY_SIZE
	// statement attribute.
	Check(
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt, SQL_ATTR_ROW_ARRAY_SIZE, (SQLPOINTER)SA_INT_TO_PTR(m_cRowsToPrefetch), 0),
		SQL_HANDLE_STMT, m_handles.m_hstmt);
	// Set the SQL_ATTR_ROWS_FETCHED_PTR statement attribute
	// to point to m_cRowsObtained
	Check(
		DBAPI().SQLSetStmtAttr(m_handles.m_hstmt, SQL_ATTR_ROWS_FETCHED_PTR, &m_cRowsObtained, 0),
		SQL_HANDLE_STMT, m_handles.m_hstmt);

	// use default helpers
	AllocSelectBuffer(sizeof(SQLLEN), 0, m_cRowsToPrefetch);
}

/*virtual */
bool IinfCursor::ConvertIndicator(
	int nPos,	// 1-based
	int/* nNotConverted*/,
	SAValueRead& vr,
	ValueType_t eValueType,
	void* pInd, size_t nIndSize,
	void* /*pSize*/, size_t/* nSizeSize*/,
	size_t& nRealSize,
	size_t nBulkReadingBufPos) const
{
	assert(nIndSize == sizeof(SQLLEN));
	if (nIndSize != sizeof(SQLLEN))
		return false;	// not converted

	bool bLong = false;
	SQLSMALLINT TargetType = 0;
	bool bAddSpaceForNull = false;

	SADataType_t eDataType;
	switch (eValueType)
	{
	case ISA_FieldValue:
		eDataType = ((SAField&)vr).FieldType();
		break;
	default:
		assert(eValueType == ISA_ParamValue);
		eDataType = ((SAParam&)vr).ParamType();
	}
	switch (eDataType)
	{
	case SA_dtLongBinary:
	case SA_dtBLob:
		bLong = true;
		TargetType = SQL_C_BINARY;
		bAddSpaceForNull = false;
		break;
	case SA_dtLongChar:
	case SA_dtCLob:
		bLong = true;
		TargetType = SQL_C_TCHAR;
		bAddSpaceForNull = true;
		break;
	default:
		break;
	}

	if (bLong)
	{
		TSAChar Buf[1];
		SQLLEN StrLen_or_IndPtr;

		Check(DBAPI().SQLGetData(
			m_handles.m_hstmt, (SQLUSMALLINT)nPos,
			TargetType, Buf, bAddSpaceForNull ? sizeof(TSAChar) : 0,
			&StrLen_or_IndPtr), SQL_HANDLE_STMT, m_handles.m_hstmt);

		*vr.m_pbNull = ((int)StrLen_or_IndPtr == SQL_NULL_DATA);
		if (!vr.isNull())
		{
			// also try to get long size
			if (StrLen_or_IndPtr >= 0)
				nRealSize = StrLen_or_IndPtr;
			else
				nRealSize = 0l;	// unknown
		}
		return true;	// converted
	}

	// set unknown data size to null
	*vr.m_pbNull = eDataType == SA_dtUnknown || (int)((SQLLEN*)pInd)[nBulkReadingBufPos] == SQL_NULL_DATA;
	if (!vr.isNull())
		nRealSize = (size_t)((SQLLEN*)pInd)[nBulkReadingBufPos];
	return true;	// converted
}

/*virtual */
bool IinfCursor::IgnoreUnknownDataType()
{
	return true;
}

/*virtual */
void IinfCursor::ConvertString(SAString& String, const void* pData, size_t nRealSize)
{
	// nRealSize is in bytes but we need in characters,
	// so nRealSize should be a multiply of character size
	assert(nRealSize % sizeof(TSAChar) == 0);
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
	String.SetUTF16Chars(pData, nRealSize / sizeof(TSAChar));
#else
	String = SAString((const SAChar*)pData, nRealSize / sizeof(SAChar));
#endif
}

/*virtual */
bool IinfCursor::FetchNext()
{
	if (!m_cRowsObtained || m_cRowCurrent >= (m_cRowsObtained - 1))
	{
		SQLRETURN rc = NULL == DBAPI().SQLFetchScroll ?
			DBAPI().SQLFetch(m_handles.m_hstmt) :
			DBAPI().SQLFetchScroll(m_handles.m_hstmt, SQL_FETCH_NEXT, 0);

		if (rc != SQL_NO_DATA)
			Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;
	}
	else
		++m_cRowCurrent;

	if (m_cRowsObtained)
	{
		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent);
	}
	else if (!isSetScrollable())
	{
		SQLRETURN rcMoreResults = DBAPI().SQLMoreResults(
			m_handles.m_hstmt);

		if (rcMoreResults != SQL_NO_DATA)
			Check(rcMoreResults, SQL_HANDLE_STMT, m_handles.m_hstmt);
		else
			m_bResultSetCanBe = false;
	}

	return m_cRowsObtained != 0;
}

/*virtual */
bool IinfCursor::FetchPrior()
{
	if (NULL == DBAPI().SQLFetchScroll)
		return false;

	if (!m_cRowsObtained || m_cRowCurrent <= 0)
	{
		SQLRETURN rc = DBAPI().SQLFetchScroll(m_handles.m_hstmt, SQL_FETCH_PRIOR, 0);

		if (rc != SQL_NO_DATA)
			Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = m_cRowsObtained - 1;
	}
	else
		--m_cRowCurrent;

	if (m_cRowsObtained)
	{
		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent);
	}

	return m_cRowsObtained != 0;
}

/*virtual */
bool IinfCursor::FetchFirst()
{
	if (NULL == DBAPI().SQLFetchScroll)
		return false;

	SQLRETURN rc = DBAPI().SQLFetchScroll(m_handles.m_hstmt, SQL_FETCH_FIRST, 0);

	if (rc != SQL_NO_DATA)
		Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
	else
		m_cRowsObtained = 0;

	m_cRowCurrent = 0;

	if (m_cRowsObtained)
	{
		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent);
	}

	return m_cRowsObtained != 0;
}

/*virtual */
bool IinfCursor::FetchLast()
{
	if (NULL == DBAPI().SQLFetchScroll)
		return false;

	SQLRETURN rc = DBAPI().SQLFetchScroll(m_handles.m_hstmt, SQL_FETCH_LAST, 0);

	if (rc != SQL_NO_DATA)
		Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
	else
		m_cRowsObtained = 0;

	m_cRowCurrent = m_cRowsObtained - 1;

	if (m_cRowsObtained)
	{
		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent);
	}

	return m_cRowsObtained != 0;
}

/*virtual */
bool IinfCursor::FetchPos(int offset, bool Relative/* = false*/)
{
	if (NULL == DBAPI().SQLFetchScroll)
		return false;

	SQLRETURN rc = DBAPI().SQLFetchScroll(m_handles.m_hstmt,
		Relative ? SQL_FETCH_RELATIVE : SQL_FETCH_ABSOLUTE, (SQLLEN)offset);

	if (rc != SQL_NO_DATA)
		Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
	else
		m_cRowsObtained = 0;

	m_cRowCurrent = m_cRowsObtained - 1;

	if (m_cRowsObtained)
	{
		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent);
	}

	return m_cRowsObtained != 0;
}

/*virtual */
void IinfCursor::ReadLongOrLOB(
	ValueType_t eValueType,
	SAValueRead& vr,
	void* /*pValue*/,
	size_t/* nBufSize*/,
	saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize,
	void* pAddlData)
{
	if (eValueType == ISA_FieldValue)
	{
		SAField& Field = (SAField&)vr;

		SQLSMALLINT TargetType;
		SQLLEN StrLen_or_IndPtr = 0l;
		SQLRETURN rc;
		bool bAddSpaceForNull;

		switch (Field.FieldType())
		{
		case SA_dtLongBinary:
		case SA_dtBLob:
			TargetType = SQL_C_BINARY;
			bAddSpaceForNull = false;
			break;
		case SA_dtLongChar:
		case SA_dtCLob:
			TargetType = SQL_C_TCHAR;
			bAddSpaceForNull = true;
			break;
		default:
			TargetType = 0;
			bAddSpaceForNull = false;
			assert(false);
		}

		SADummyConverter DummyConverter;
		ISADataConverter* pIConverter = &DummyConverter;
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
		SAUTF16UnicodeConverter Utf16UnicodeConverter;
		if (bAddSpaceForNull)
			pIConverter = &Utf16UnicodeConverter;
#endif

		// try to get long size
		size_t nLongSize = 0l;
		TSAChar Buf[1];
		rc = DBAPI().SQLGetData(
			m_handles.m_hstmt, (SQLUSMALLINT)Field.Pos(),
			TargetType, Buf, bAddSpaceForNull ? sizeof(TSAChar) : 0,
			&StrLen_or_IndPtr);
		if (rc != SQL_NO_DATA)
		{
			Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
			if (StrLen_or_IndPtr >= 0)
				nLongSize = (StrLen_or_IndPtr * (bAddSpaceForNull ? sizeof(SAChar) / sizeof(TSAChar) : 1));
		}

		unsigned char* pBuf;
		size_t nPortionSize = vr.PrepareReader(
			nLongSize,
			IinfConnection::MaxLongAtExecSize,
			pBuf,
			fnReader,
			nReaderWantedPieceSize,
			pAddlData,
			bAddSpaceForNull);
		assert(nPortionSize <= IinfConnection::MaxLongAtExecSize);

		SAPieceType_t ePieceType = SA_FirstPiece;
		size_t nTotalRead = 0l;

		unsigned int nCnvtLongSizeMax = (unsigned int)nLongSize;
		size_t nCnvtSize, nCnvtPieceSize = nPortionSize;
		SAPieceType_t eCnvtPieceType;
		size_t nTotalPassedToReader = 0l;

		do
		{
			if (nLongSize)	// known
				nPortionSize = sa_min(nPortionSize, nLongSize - nTotalRead);

			rc = DBAPI().SQLGetData(
				m_handles.m_hstmt, (SQLUSMALLINT)Field.Pos(),
				TargetType, pBuf, nPortionSize + (bAddSpaceForNull ? sizeof(TSAChar) : 0),
				&StrLen_or_IndPtr);

			// Some ODBC drivers can return 0 size instead of SQL_NO_DATA (for BLOB/CLOB?)
			//assert(nPortionSize || rc == SQL_NO_DATA);

			if (rc != SQL_NO_DATA)
			{
				Check(rc, SQL_HANDLE_STMT, m_handles.m_hstmt);
				size_t NumBytes = (size_t)StrLen_or_IndPtr > nPortionSize || StrLen_or_IndPtr == SQL_NO_TOTAL ? nPortionSize : StrLen_or_IndPtr;
				nTotalRead += NumBytes;
				if (!NumBytes) // The size of the piece is 0 - end the reading
				{
					if (ePieceType == SA_FirstPiece)
						ePieceType = SA_OnePiece;
					else
						ePieceType = SA_LastPiece;
					rc = SQL_NO_DATA;
				}

				pIConverter->PutStream(pBuf, NumBytes, ePieceType);
				// smart while: initialize nCnvtPieceSize before calling pIConverter->GetStream
				while (nCnvtPieceSize = (nCnvtLongSizeMax ? // known
					sa_min(nCnvtPieceSize, nCnvtLongSizeMax - nTotalPassedToReader) : nCnvtPieceSize),
					pIConverter->GetStream(pBuf, nCnvtPieceSize, nCnvtSize, eCnvtPieceType))
				{
					vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);
					nTotalPassedToReader += nCnvtSize;

					if (ePieceType == SA_FirstPiece)
						ePieceType = SA_NextPiece;
				}
			}
			else
			{
				if (ePieceType == SA_FirstPiece)
					ePieceType = SA_OnePiece;
				else
					ePieceType = SA_LastPiece;

				if (!pIConverter->IsEmpty())
				{
					pIConverter->PutStream(pBuf, 0, ePieceType);
					nCnvtPieceSize = (nCnvtLongSizeMax ? // known
						sa_min(nCnvtPieceSize, nCnvtLongSizeMax - nTotalPassedToReader) : nCnvtPieceSize);
					if (pIConverter->GetStream(pBuf, nCnvtPieceSize, nCnvtSize, eCnvtPieceType))
						vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);
				}
				else
					vr.InvokeReader(ePieceType, pBuf, 0);
			}
		} while (rc != SQL_NO_DATA);
	}
	else
	{
		assert(eValueType == ISA_ParamValue);
		assert(false);
	}
}

/*virtual */
void IinfCursor::DescribeParamSP()
{
	SAString sText = m_pCommand->CommandText();
	SAString sSchemaName;
	SAString sProcName;

	size_t n = sText.Find('.');
	if (SIZE_MAX == n)
		sProcName = sText;
	else
	{
		sSchemaName = sText.Left(n);
		sProcName = sText.Mid(n + 1);
	}

	SACommand cmd(m_pISAConnection->getSAConnection());
	cmd.Open();
	infCommandHandles* pHandles = (infCommandHandles*)cmd.NativeHandles();

	if (sSchemaName.IsEmpty())
		sSchemaName = SQL_ALL_SCHEMAS;

	Check(DBAPI().SQLProcedureColumns(
		pHandles->m_hstmt, NULL, 0,
#if defined(SA_UNICODE) && defined(SQLAPI_INFORMIX_UTF16)
		(SQLTCHAR*)sSchemaName.GetUTF16Chars(),
		(SQLSMALLINT)sSchemaName.GetUTF16CharsLength(), //SQL_NTS,
		(SQLTCHAR*)sProcName.GetUTF16Chars(),
		(SQLSMALLINT)sProcName.GetUTF16CharsLength(), //SQL_NTS,
#else
		(SQLTCHAR*)(const SAChar*)sSchemaName,
		(SQLSMALLINT)sSchemaName.GetLength(), //SQL_NTS,
		(SQLTCHAR*)(const SAChar*)sProcName,
		(SQLSMALLINT)sProcName.GetLength(), //SQL_NTS,
#endif
		(SQLTCHAR*)NULL, 0), SQL_HANDLE_STMT, pHandles->m_hstmt);

	while (cmd.FetchNext())
	{
		//		SAString sCat = cmd.Field(1);		// "PROCEDURE_CAT"
		//		SAString sSchem = cmd.Field(2);		// "PROCEDURE_SCHEM"
		//		SAString sProc = cmd.Field(3);		// "PROCEDURE_NAME"
		SAString sCol = cmd.Field(4);		// "COLUMN_NAME"
		short nColType = cmd.Field(5);		// "COLUMN_TYPE"
		short nDataType = cmd.Field(6);		// "DATA_TYPE"
		//		SAString sType = cmd.Field(7);		// "TYPE_NAME"
		int nColSize = cmd.Field(8).isNull() ? 0 : cmd.Field(8).asInt32();		// "COLUMN_SIZE"
		//		long nBufferLength = cmd.Field(9).isNull()? 0 : (long)cmd.Field(9);	// "BUFFER_LENGTH"
		short nDecDigits = cmd.Field(10).isNull() ? (short)0 : (short)cmd.Field(10);	// "DECIMAL_DIGITS"
		//		short nNumPrecPadix = cmd.Field(11).isNull()? 0 : (short)cmd.Field(11);// "NUM_PREC_RADIX"
		//		short nNullable = cmd.Field(12).isNull()? 0 : (short)cmd.Field(12);	// "NULLABLE"

		SAParamDirType_t eDirType;
		switch (nColType)
		{
		case SQL_PARAM_INPUT:
			eDirType = SA_ParamInput;
			break;
		case SQL_PARAM_INPUT_OUTPUT:
			eDirType = SA_ParamInputOutput;
			break;
		case SQL_PARAM_OUTPUT:
			eDirType = SA_ParamOutput;
			break;
		case SQL_RETURN_VALUE:
			eDirType = SA_ParamReturn;
			break;
		case SQL_PARAM_TYPE_UNKNOWN:
		case SQL_RESULT_COL:
			continue;
		default:
			assert(false);
			continue;
		}
		SADataType_t eParamType = CnvtNativeToStd(nDataType, nColSize, nDecDigits);

		SAString sParamName;
		if (sCol.IsEmpty())
		{
			assert(eDirType == SA_ParamOutput);
			eDirType = SA_ParamReturn;
			sParamName = _TSA("RETURN_VALUE");
		}
		else
			sParamName = sCol;

		m_pCommand->CreateParam(sParamName, eParamType, nDataType, nColSize, nColSize, nDecDigits, eDirType);
	}
}

/*virtual */
saConnectionHandles* IinfConnection::NativeHandles()
{
	return &m_handles;
}

/*virtual */
saCommandHandles* IinfCursor::NativeHandles()
{
	return &m_handles;
}

/*virtual */
void IinfConnection::setIsolationLevel(
	SAIsolationLevel_t eIsolationLevel)
{
	Commit();

	issueIsolationLevel(eIsolationLevel);
}

void IinfConnection::SafeSetConnectOption(
	SQLINTEGER Attribute,
	SQLUINTEGER ValuePtr,
	SQLINTEGER StringLength)
{
	assert(m_handles.m_hdbc);

	if (DBAPI().SQLSetConnectAttr)
		DBAPI().Check(DBAPI().SQLSetConnectAttr(
			m_handles.m_hdbc,
			Attribute,
			(SQLPOINTER)SA_INT_TO_PTR(ValuePtr), StringLength), SQL_HANDLE_DBC, m_handles.m_hdbc);
	else if (DBAPI().SQLSetConnectOption)
		DBAPI().Check(DBAPI().SQLSetConnectOption(
			m_handles.m_hdbc,
			(SQLUSMALLINT)Attribute,
			ValuePtr),
			SQL_HANDLE_DBC, m_handles.m_hdbc);
	else
		SAException::throwUserException(-1, _TSA("API bug"));

}

void IinfConnection::issueIsolationLevel(
	SAIsolationLevel_t eIsolationLevel)
{
	SQLUINTEGER isolation;
	switch (eIsolationLevel)
	{
	case SA_ReadUncommitted:
		isolation = SQL_TXN_READ_UNCOMMITTED;
		break;
	case SA_ReadCommitted:
		isolation = SQL_TXN_READ_COMMITTED;
		break;
	case SA_RepeatableRead:
		isolation = SQL_TXN_REPEATABLE_READ;
		break;
	case SA_Serializable:
	case SA_Snapshot:
		isolation = SQL_TXN_SERIALIZABLE;
		break;
	default:
		assert(false);
		return;
	}

	SafeSetConnectOption(SQL_ATTR_TXN_ISOLATION, isolation, 0);
}

/*virtual */
void IinfConnection::setAutoCommit(
	SAAutoCommit_t eAutoCommit)
{
	SQLUINTEGER nAutoCommit;
	switch (eAutoCommit)
	{
	case SA_AutoCommitOff:
		nAutoCommit = SQL_AUTOCOMMIT_OFF;
		break;
	case SA_AutoCommitOn:
		nAutoCommit = SQL_AUTOCOMMIT_ON;
		break;
	default:
		assert(false);
		return;
	}

	SafeSetConnectOption(SQL_ATTR_AUTOCOMMIT, nAutoCommit, 0);
}

/*virtual */
void IinfConnection::CnvtInternalToNumeric(
	SANumeric& numeric,
	const void* pInternal,
	int nInternalSize)
{
	if (nInternalSize != int(sizeof(SQL_NUMERIC_STRUCT)))
		return;

	const SQL_NUMERIC_STRUCT* pSQL_NUMERIC_STRUCT = (SQL_NUMERIC_STRUCT*)pInternal;
	numeric.precision = pSQL_NUMERIC_STRUCT->precision;
	numeric.scale = pSQL_NUMERIC_STRUCT->scale;
	// set sign
	// Informix CLI: 1 if positive, 0 if negative
	// SQLAPI: 1 if positive, 0 if negative
	numeric.sign = pSQL_NUMERIC_STRUCT->sign;
	// copy mantissa
	// Informix CLI: little endian format
	// SQLAPI: little endian format
	memset(numeric.val, 0, sizeof(numeric.val));
	memcpy(
		numeric.val,
		pSQL_NUMERIC_STRUCT->val,
		sa_min(sizeof(numeric.val), sizeof(pSQL_NUMERIC_STRUCT->val)));
}

/*static */
void IinfConnection::CnvtNumericToInternal(
	const SANumeric& numeric,
	SQL_NUMERIC_STRUCT& Internal)
{
	Internal.precision = numeric.precision;
	Internal.scale = numeric.scale;
	// set sign
	// Informix CLI: 1 if positive, 0 if negative
	// SQLAPI: 1 if positive, 0 if negative
	Internal.sign = numeric.sign;
	// copy mantissa
	// Informix CLI: little endian format
	// SQLAPI: little endian format
	memset(Internal.val, 0, sizeof(Internal.val));
	memcpy(
		Internal.val,
		numeric.val,
		sa_min(sizeof(numeric.val), sizeof(Internal.val)));
}

//////////////////////////////////////////////////////////////////////
// infAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
ISAConnection* infAPI::NewConnection(SAConnection* pConnection)
{
	return new IinfConnection(pConnection);
}

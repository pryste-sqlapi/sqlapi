//////////////////////////////////////////////////////////////////////
// duckdbClient.cpp
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <duckdbAPI.h>
#include "duckdbClient.h"

static const int64_t DAYS_PER_MONTH = 30;

static const int64_t MSECS_PER_SEC = 1000;
static const int32_t SECS_PER_MINUTE = 60;
static const int32_t MINS_PER_HOUR = 60;
//static const int32_t HOURS_PER_DAY = 24;
//static const int32_t SECS_PER_HOUR = SECS_PER_MINUTE * MINS_PER_HOUR;
//static const int32_t SECS_PER_DAY = SECS_PER_HOUR * HOURS_PER_DAY;

static const int64_t MICROS_PER_MSEC = 1000;
static const int64_t MICROS_PER_SEC = MICROS_PER_MSEC * MSECS_PER_SEC;
static const int64_t MICROS_PER_MINUTE = MICROS_PER_SEC * SECS_PER_MINUTE;
static const int64_t MICROS_PER_HOUR = MICROS_PER_MINUTE * MINS_PER_HOUR;

class IduckdbConnection : public ISAConnection
{
	friend class IduckdbCursor;

	SAMutex m_execMutex;
	void StartTransactionIndirectly();
	bool m_bTransactionStarted;

	duckdbConnectionHandles m_handles;
	enum MaxLong { MaxLongPiece = (unsigned int)SA_DefaultMaxLong };

	void Check(duckdb_state nError);
	void Check(const SAString& sCommandText, duckdb_state nError);
	void Check(const SAString& sCommandText, const SAString& sResultError, duckdb_state nError);

public:
	duckdbAPI& DBAPI() const;

protected:
	virtual ~IduckdbConnection();

public:
	IduckdbConnection(SAConnection* pSAConnection);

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

	virtual ISACursor* NewCursor(SACommand* pCommand);

	virtual void CnvtInternalToNumeric(
		SANumeric& numeric,
		const void* pInternal,
		int nInternalSize);
	virtual void CnvtInternalToDateTime(
		SADateTime& date_time,
		const void* pInternal,
		int nInternalSize,
		int nNativeDataType);
	virtual void CnvtInternalToInterval(
		SAInterval& interval,
		const void* pInternal,
		int nInternalSize);
	virtual void CnvtInternalToCursor(
		SACommand* pCursor,
		const void* pInternal);

protected:
	SADataType_t CnvtNativeToStd(duckdb_type type);
	static bool CnvtInternalToDateTime(SADateTime& dt, const SAString& sVal);
	static bool CnvtInternalToInterval(SAInterval& dt, duckdb_interval& val);
};

class IduckdbCursor : public ISACursor
{
	duckdbCommandHandles	m_handles;

	bool m_bFetched;
	idx_t m_nCurrentRow;

	void BindBLob(SAParam& Param);
	void BindCLob(SAParam& Param);
	void ConvertRowToFields();
	IduckdbConnection* getConnection();
	void Check(duckdb_state nError);

	duckdbAPI& DBAPI() const;
	IduckdbConnection& Connection() const;

public:
	IduckdbCursor(
		IduckdbConnection* pIduckdbConnection,
		SACommand* pCommand);
	virtual ~IduckdbCursor();

protected:
	SAString getNativeQuery(
		const SAString& sStmt,
		SACommandType_t eCmdType,
		int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders) const;

protected:
	virtual size_t InputBufferSize(
		const SAParam& Param) const;
	virtual size_t OutputBufferSize(
		SADataType_t eDataType,
		size_t nDataSize) const;
	virtual bool ConvertIndicator(
		int nPos,	// 1-based, can be field or param pos, 0-for return value from SP
		int nNotConverted,
		SAValueRead& vr,
		ValueType_t eValueType,
		void* pInd, size_t nIndSize,
		void* pSize, size_t nSizeSize,
		size_t& nRealSize,
		size_t nBulkReadingBufPos) const;

public:
	virtual bool IsOpened();
	virtual void Open();
	virtual void Close();
	virtual void Destroy();
	virtual void Reset();

	// prepare statement (also convert to native format if needed)
	virtual void Prepare(
		const SAString& sStmt,
		SACommandType_t eCmdType,
		int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);
	// executes statement (also binds parameters if needed)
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
	virtual void SetFieldBuffer(
		int nCol,	// 1-based
		void* pInd,
		size_t nIndSize,
		void* pSize,
		size_t nSizeSize,
		void* pValue,
		size_t nValueSize);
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
};

//////////////////////////////////////////////////////////////////////
// Check functions
//////////////////////////////////////////////////////////////////////
void IduckdbConnection::Check(duckdb_state nError)
{
	Check(SAString(), nError);
}

void IduckdbConnection::Check(const SAString& sCommandText, duckdb_state nError)
{
	SACriticalSectionScope scope(&m_execMutex);

	if (DuckDBSuccess == nError)
		return;

	throw SAException(SA_DBMS_API_Error, nError, sCommandText, -1, _TSA("Command error"));
}

void IduckdbConnection::Check(const SAString& sCommandText, const SAString& sResultError, duckdb_state nError)
{
	SACriticalSectionScope scope(&m_execMutex);

	if (DuckDBSuccess == nError)
		return;

	throw SAException(SA_DBMS_API_Error, nError, sCommandText, -1, sResultError.IsEmpty() ?
		SAString(_TSA("Command error")) : sResultError);
}

IduckdbConnection* IduckdbCursor::getConnection()
{
	assert(m_pISAConnection);
	return (IduckdbConnection*)m_pISAConnection;
}

void IduckdbCursor::Check(duckdb_state nError)
{
	if (DuckDBError == nError)
	{
		SAString sResultError;
		if (NULL != m_handles.stmt && NULL != DBAPI().duckdb_prepare_error)
		{
#ifdef SA_UNICODE
			sResultError.SetUTF8Chars(
#else
			sResultError = SAString(
#endif
				DBAPI().duckdb_prepare_error(m_handles.stmt));
		}

		if (sResultError.IsEmpty())
		{
#ifdef SA_UNICODE
			sResultError.SetUTF8Chars(
#else
			sResultError = SAString(
#endif
				DBAPI().duckdb_result_error(&m_handles.result));
		}

		getConnection()->Check(m_pCommand->CommandText(), sResultError, nError);
	}
	else
			getConnection()->Check(m_pCommand->CommandText(), nError);
}

//////////////////////////////////////////////////////////////////////
// IduckdbConnection Class
//////////////////////////////////////////////////////////////////////

IduckdbConnection::IduckdbConnection(
	SAConnection* pSAConnection) : ISAConnection(pSAConnection)
{
	this->Reset();
}

IduckdbConnection::~IduckdbConnection()
{
}

duckdbAPI& IduckdbConnection::DBAPI() const
{
	return *((duckdbAPI*)m_pSAConnection->NativeAPI());
}

/*virtual*/
int IduckdbConnection::GetServerVersion() const
{
	return 0;
}

/*virtual*/
SAString IduckdbConnection::GetServerVersionString() const
{
	return SAString(DBAPI().duckdb_library_version());
}

/*virtual*/
bool IduckdbConnection::IsConnected() const
{
	return (NULL != m_handles.db && NULL != m_handles.conn);
}

/*virtual*/
bool IduckdbConnection::IsAlive() const
{
	return IsConnected();
}

/*virtual*/
void IduckdbConnection::Connect(
	const SAString& sDBString,
	const SAString& sUserID,
	const SAString& sPassword,
	saConnectionHandler_t fHandler)
{
	assert(NULL == m_handles.db);
	assert(NULL == m_handles.conn);

	try
	{
		// dbstring as filename of empty (in-memory DB)
		Check(DBAPI().duckdb_open(sDBString.IsEmpty() ? NULL :
#ifdef SA_UNICODE
			sDBString.GetUTF8Chars(),
#else
			sDBString.GetMultiByteChars(),
#endif
			&m_handles.db));

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PreConnectHandler);

		Check(DBAPI().duckdb_connect(m_handles.db, &m_handles.conn));

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PostConnectHandler);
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
	assert(NULL != m_handles.db);
	assert(NULL != m_handles.conn);

	Destroy();
}

/*virtual*/
void IduckdbConnection::Destroy()
{
	if (NULL != m_handles.conn)
		DBAPI().duckdb_disconnect(&m_handles.conn);

	if (NULL != m_handles.db)
		DBAPI().duckdb_close(&m_handles.db);

	Reset();
}

/*virtual*/
void IduckdbConnection::Reset()
{
	m_handles.db = NULL;
	m_handles.conn = NULL;

	m_bTransactionStarted = false;
}

/*virtual*/
void IduckdbConnection::setIsolationLevel(
	SAIsolationLevel_t /*eIsolationLevel*/)
{
	// commit changes and start new transaction if necessary
	Commit();
}

/*virtual*/
void IduckdbConnection::setAutoCommit(
	SAAutoCommit_t eAutoCommit)
{
	// commit changes and start new transaction if necessary
	Commit();
}

void IduckdbConnection::StartTransactionIndirectly()
{
	SACriticalSectionScope scope(&m_execMutex);

	if (!m_bTransactionStarted && m_pSAConnection->AutoCommit() == SA_AutoCommitOff)
	{
		SA_TRACE_CMDC(SAString("BEGIN TRANSACTION"));
		Check(DBAPI().duckdb_query(m_handles.conn, "BEGIN TRANSACTION", NULL));
		m_bTransactionStarted = true;
	}
}

/*virtual*/
void IduckdbConnection::Commit()
{
	SACriticalSectionScope scope(&m_execMutex);

	if (m_bTransactionStarted)
	{
		SA_TRACE_CMDC(_TSA("COMMIT"));
		Check(DBAPI().duckdb_query(m_handles.conn, "COMMIT", NULL));
		m_bTransactionStarted = false;
	}

	// start transaction only when first query executed
}

/*virtual*/
void IduckdbConnection::Rollback()
{
	SACriticalSectionScope scope(&m_execMutex);

	if (m_bTransactionStarted)
	{
		SA_TRACE_CMDC(_TSA("ROLLBACK"));
		Check(DBAPI().duckdb_query(m_handles.conn, "ROLLBACK", NULL));
		m_bTransactionStarted = false;
	}

	// start transaction only when first query executed
}

/*virtual*/
saConnectionHandles* IduckdbConnection::NativeHandles()
{
	return &m_handles;
}

/*virtual*/
ISACursor* IduckdbConnection::NewCursor(SACommand* pCommand)
{
	return new IduckdbCursor(this, pCommand);
}

/*virtual*/
void IduckdbConnection::CnvtInternalToNumeric(
	SANumeric& /*numeric*/,
	const void* /*pInternal*/,
	int /*nInternalSize*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToDateTime(
	SADateTime& /*date_time*/,
	const void* /*pInternal*/,
	int /*nInternalSize*/,
	int /*nNativeDataType*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToInterval(
	SAInterval& /*interval*/,
	const void* /*pInternal*/,
	int /*nInternalSize*/)
{
	// TODO
}

/*virtual*/
void IduckdbConnection::CnvtInternalToCursor(
	SACommand* /*pCursor*/,
	const void* /*pInternal*/)
{
	// TODO
}

/*static */
bool IduckdbConnection::CnvtInternalToInterval(SAInterval& dt, duckdb_interval& val)
{
	long nDays = 0l;
	int nHours = 0, nMins = 0, nSecs = 0;
	unsigned int nNanoSeconds = 0;
	if (0 != val.months)
	{
		nDays += val.months * 30;
	}
	if (0 != val.days)
	{
		nDays += val.days;
	}
	if (0 != val.micros)
	{
		nHours = (int)(val.micros / MICROS_PER_HOUR);
		val.micros -= nHours * MICROS_PER_HOUR;
		nMins = (int)(val.micros / MICROS_PER_MINUTE);
		val.micros -= nMins * MICROS_PER_MINUTE;
		nSecs = (int)(val.micros / MICROS_PER_SEC);
		val.micros -= nSecs * MICROS_PER_SEC;
		nNanoSeconds = (unsigned int)(val.micros * 1000);
	}

	dt.SetInterval(nDays, nHours, nMins, nSecs, nNanoSeconds);
	return true;
}

/*static */
bool IduckdbConnection::CnvtInternalToDateTime(SADateTime& dt, const SAString& sVal)
{
	const char* szVal = sVal.GetMultiByteChars();
	// fraction of a second, scaled to nanoseconds by the number of digits
	unsigned int nFraction = 0;
	const char* szFraction = strchr(szVal, '.');
	if (szFraction)
	{
		++szFraction;
		for (unsigned int m = 100000000; isdigit((unsigned char)*szFraction); ++szFraction, m /= 10)
			nFraction += (*szFraction - '0') * m;
	}

	int year = 0, month = 0, day = 0, hour = 0, minute = 0, sec = 0, n =
#ifdef __STDC_LIB_EXT1__
		sscanf_s(szVal, "%d-%d-%d %d:%d:%d",
			&year, &month, &day, &hour, &minute, &sec);
#else
		sscanf(szVal, "%d-%d-%d %d:%d:%d",
			&year, &month, &day, &hour, &minute, &sec);
#endif
	if (n < 3) // time only?
	{
#ifdef __STDC_LIB_EXT1__
		n = sscanf_s(szVal, "%d:%d:%d", &hour, &minute, &sec);
#else
		n = sscanf(szVal, "%d:%d:%d", &hour, &minute, &sec);
#endif
		if (n >= 2)
			dt = SADateTime(hour, minute, sec, nFraction);
		else
			return false;
	}
	else if (n == 3) // date only
		dt = SADateTime(year, month, day);
	else // datetime
		dt = SADateTime(year, month, day, hour, minute, sec, nFraction);

	return true;
}

SADataType_t IduckdbConnection::CnvtNativeToStd(duckdb_type type)
{
	switch (type)
	{
		// bool
	case DUCKDB_TYPE_BOOLEAN:
		return SA_dtBool;

		// int8_t
	case DUCKDB_TYPE_TINYINT:
		// int16_t
	case DUCKDB_TYPE_SMALLINT:
		return SA_dtShort;

		// uint8_t
	case DUCKDB_TYPE_UTINYINT:
		// uint16_t
	case DUCKDB_TYPE_USMALLINT:
		return SA_dtUShort;

		// int32_t
	case DUCKDB_TYPE_INTEGER:
		return SA_dtInt32;

		// uint32_t
	case DUCKDB_TYPE_UINTEGER:
		return SA_dtUInt32;

		// int64_t
	case DUCKDB_TYPE_BIGINT:
		return SA_dtInt64;

		// uint64_t
	case DUCKDB_TYPE_UBIGINT:
		return SA_dtUInt64;

		// float
	case DUCKDB_TYPE_FLOAT:
		// double
	case DUCKDB_TYPE_DOUBLE:
		return SA_dtDouble;

		// duckdb_timestamp
	case DUCKDB_TYPE_TIMESTAMP:
		// duckdb_date
	case DUCKDB_TYPE_DATE:
		// duckdb_time
	case DUCKDB_TYPE_TIME:
		return SA_dtDateTime;

		// duckdb_interval
	case DUCKDB_TYPE_INTERVAL:
		return SA_dtInterval;

		// duckdb_hugeint
	case DUCKDB_TYPE_HUGEINT:
		return SA_dtNumeric;

		// const char*
	case DUCKDB_TYPE_VARCHAR:
		return SA_dtString;

		// duckdb_blob
	case DUCKDB_TYPE_BLOB:
		return SA_dtBLob;

		// decimal
	case DUCKDB_TYPE_DECIMAL:
		return SA_dtNumeric;

		// duckdb_timestamp, in seconds
	case DUCKDB_TYPE_TIMESTAMP_S:
		// duckdb_timestamp, in milliseconds
	case DUCKDB_TYPE_TIMESTAMP_MS:
		// duckdb_timestamp, in nanoseconds
	case DUCKDB_TYPE_TIMESTAMP_NS:
		return SA_dtDateTime;

		// enum type, only useful as logical type
	case DUCKDB_TYPE_ENUM:
		// list type, only useful as logical type
	case DUCKDB_TYPE_LIST:
		// struct type, only useful as logical type
	case DUCKDB_TYPE_STRUCT:
		// map type, only useful as logical type
	case DUCKDB_TYPE_MAP:
		// duckdb_hugeint
	case DUCKDB_TYPE_UUID:
		// union type, only useful as logical type
	case DUCKDB_TYPE_UNION:
		return SA_dtString;

		// duckdb_bit
	case DUCKDB_TYPE_BIT:
		return SA_dtBool;

		// duckdb_time_tz
	case DUCKDB_TYPE_TIME_TZ:
		// duckdb_timestamp
	case DUCKDB_TYPE_TIMESTAMP_TZ:
		return SA_dtDateTime;

	default:
		break;
	}

	return SA_dtString;
}


//////////////////////////////////////////////////////////////////////
// IduckdbCursor Class
//////////////////////////////////////////////////////////////////////

IduckdbCursor::IduckdbCursor(
	IduckdbConnection* pIduckdbConnection,
	SACommand* pCommand) :
	ISACursor(pIduckdbConnection, pCommand)
{
	this->Reset();
}

/*virtual */
IduckdbCursor::~IduckdbCursor()
{
}

duckdbAPI& IduckdbCursor::DBAPI() const
{
	return ((IduckdbConnection*)m_pISAConnection)->DBAPI();
}

IduckdbConnection& IduckdbCursor::Connection() const
{
	return *((IduckdbConnection*)m_pISAConnection);
}

/*virtual */
size_t IduckdbCursor::InputBufferSize(
	const SAParam& /*Param*/) const
{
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
	SAValueRead& /*vr*/,
	ValueType_t /*eValueType*/,
	void* /*pInd*/, size_t /*nIndSize*/,
	void* /*pSize*/, size_t /*nSizeSize*/,
	size_t& /*nRealSize*/,
	size_t /*nBulkReadingBufPos*/) const
{
	assert(false);
	return false;
}

/*virtual */
bool IduckdbCursor::IsOpened()
{
	return getOptionValue(_TSA("ExecDirect"), false) || NULL != m_handles.stmt;
}

/*virtual */
void IduckdbCursor::Open()
{
}

/*virtual */
void IduckdbCursor::Close()
{
	Destroy();
}

/*virtual */
void IduckdbCursor::Destroy()
{
	DBAPI().duckdb_destroy_result(&m_handles.result);

	if (NULL != m_handles.stmt)
	{
		DBAPI().duckdb_destroy_prepare(&m_handles.stmt);
		m_handles.stmt = NULL;
	}

	Reset();
}

/*virtual */
void IduckdbCursor::Reset()
{
	m_bFetched = false;
	m_nCurrentRow = 0;

	m_handles.stmt = NULL;
}

SAString IduckdbCursor::getNativeQuery(
	const SAString& sStmt,
	SACommandType_t eCmdType,
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders) const
{
	SAString sNativeQuery;
	size_t nPos = 0l;
	int i;
	switch (eCmdType)
	{
	case SA_CmdSQLStmt:
		// replace bind variables with '?' place holder
		for (i = 0; i < nPlaceHolderCount; i++)
		{
			sNativeQuery += sStmt.Mid(nPos, ppPlaceHolders[i]->getStart() - nPos);
			sNativeQuery += _TSA("?");
			nPos = ppPlaceHolders[i]->getEnd() + 1;
		}
		// copy tail
		if (nPos < sStmt.GetLength())
			sNativeQuery += sStmt.Mid(nPos);
		break;
	case SA_CmdStoredProc:
	case SA_CmdSQLStmtRaw:
		sNativeQuery = sStmt;
		break;
	default:
		assert(false);
	}
	return sNativeQuery;
}

/*virtual */
void IduckdbCursor::Prepare(
	const SAString& sStmt,
	SACommandType_t eCmdType,
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	m_bFetched = false;
	m_nCurrentRow = 0;

	if (nPlaceHolderCount > 0 || !getOptionValue(_TSA("ExecDirect"), false))
	{
		Connection().StartTransactionIndirectly();

		SAString sNativeQuery = getNativeQuery(sStmt, eCmdType, nPlaceHolderCount, ppPlaceHolders);
		SA_TRACE_CMD(sNativeQuery);

		Check(DBAPI().duckdb_prepare(Connection().m_handles.conn,
#ifdef SA_UNICODE
			sNativeQuery.GetUTF8Chars()
#else
			sNativeQuery.GetMultiByteChars()
#endif
			, &m_handles.stmt));
	}
}

/*virtual */
void IduckdbCursor::Execute(
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	Connection().StartTransactionIndirectly();

	if (NULL == m_handles.stmt)
	{
		SAString sNativeQuery = getNativeQuery(m_pCommand->CommandText(), m_pCommand->CommandType(), nPlaceHolderCount, ppPlaceHolders);
		SA_TRACE_CMD(sNativeQuery);

		Check(DBAPI().duckdb_query(Connection().m_handles.conn,
#ifdef SA_UNICODE
			sNativeQuery.GetUTF8Chars()
#else
			sNativeQuery.GetMultiByteChars()
#endif
			, &m_handles.result));
	}
	else
	{
		// bind parameters
		for (int i = 0; i < nPlaceHolderCount; ++i)
		{
			SAParam& p = *ppPlaceHolders[i]->getParam();

			if (p.isNull())
			{
				Check(DBAPI().duckdb_bind_null(m_handles.stmt, i + 1));
				continue;
			}

			switch (p.DataType())
			{
			case SA_dtShort:
				Check(DBAPI().duckdb_bind_int16(m_handles.stmt, i + 1, p.asShort()));
				break;

			case SA_dtUShort:
				Check(DBAPI().duckdb_bind_uint16(m_handles.stmt, i + 1, p.asUShort()));
				break;

			case SA_dtBool:
				Check(DBAPI().duckdb_bind_boolean(m_handles.stmt, i + 1, p.asBool()));
				break;

			case SA_dtInt32:
				Check(DBAPI().duckdb_bind_int32(m_handles.stmt, i + 1, p.asInt32()));
				break;

			case SA_dtUInt32:
				Check(DBAPI().duckdb_bind_uint64(m_handles.stmt, i + 1, p.asUInt32()));
				break;

			case SA_dtInt64:
				Check(DBAPI().duckdb_bind_int64(m_handles.stmt, i + 1, p.asInt64()));
				break;

			case SA_dtUInt64:
				Check(DBAPI().duckdb_bind_uint64(m_handles.stmt, i + 1, p.asUInt64()));
				break;

			case SA_dtLongBinary:
			case SA_dtBLob:
				// Read the data into internal buffer
				BindBLob(p);
			case SA_dtBytes:
				Check(DBAPI().duckdb_bind_blob(m_handles.stmt, i + 1,
					p.asBytes().GetBinaryData(), p.asBytes().GetBinaryLength()));
				break;

			case SA_dtDateTime:
			{
				SADateTime val = p.asDateTime();
				if (val.hasDate() && val.hasTime())
				{
					duckdb_timestamp_struct ts;
					ts.date.year = val.GetYear();
					ts.date.month = val.GetMonth();
					ts.date.day = val.GetDay();
					ts.time.hour = val.GetHour();
					ts.time.min = val.GetMinute();
					ts.time.sec = val.GetSecond();
					ts.time.micros = val.Fraction() / 1000;
					Check(DBAPI().duckdb_bind_timestamp(m_handles.stmt, i + 1, DBAPI().duckdb_to_timestamp(ts)));
				}
				else if (val.hasTime())
				{
					duckdb_time_struct time;
					time.hour = val.GetHour();
					time.min = val.GetMinute();
					time.sec = val.GetSecond();
					time.micros = val.Fraction() / 1000;
					Check(DBAPI().duckdb_bind_time(m_handles.stmt, i + 1, DBAPI().duckdb_to_time(time)));
				}
				else
				{
					duckdb_date_struct date;
					date.year = val.GetYear();
					date.month = val.GetMonth();
					date.day = val.GetDay();
					Check(DBAPI().duckdb_bind_date(m_handles.stmt, i + 1, DBAPI().duckdb_to_date(date)));
				}
			}
			break;

			case SA_dtInterval:
			{
				SAInterval val = p.asInterval();

				duckdb_interval iVal;
				iVal.months = val.GetDays() / DAYS_PER_MONTH;
				iVal.days = val.GetDays() - (iVal.months * DAYS_PER_MONTH);
				iVal.micros = val.GetHours() * MICROS_PER_HOUR;
				iVal.micros += val.GetMinutes() * MICROS_PER_MINUTE;
				iVal.micros += val.GetSeconds() * MICROS_PER_SEC;
				iVal.micros += val.Fraction() / 1000;
				Check(DBAPI().duckdb_bind_interval(m_handles.stmt, i + 1, iVal));
			}
			break;

			case SA_dtDouble:
				Check(DBAPI().duckdb_bind_double(m_handles.stmt, i + 1, p.asDouble()));
				break;

			case SA_dtNumeric:
				Check(DBAPI().duckdb_bind_varchar(m_handles.stmt, i + 1, p.asString().GetMultiByteChars()));
				break;

			case SA_dtLongChar:
			case SA_dtCLob:
				// Read the data into internal buffer
				BindCLob(p);
			case SA_dtString:
				Check(DBAPI().duckdb_bind_varchar(m_handles.stmt, i + 1,
#ifdef SA_UNICODE
					p.asString().GetUTF8Chars()));
#else
					p.asString().GetMultiByteChars()));
#endif					
				break;

			case SA_dtCursor:
			case SA_dtSpecificToDBMS:
			case SA_dtUnknown:
			default:
				assert(false);
				break;
			}
		}

		Check(DBAPI().duckdb_execute_prepared(m_handles.stmt, &m_handles.result));
	}
}

void IduckdbCursor::BindBLob(SAParam& Param)
{
	if (NULL != Param.m_fnWriter)
	{
		size_t nWritten = 0l;
		size_t nActualWrite;
		SAPieceType_t ePieceType = SA_FirstPiece;
		void* pSrc;
		while ((nActualWrite = Param.InvokeWriter(
			ePieceType, IduckdbConnection::MaxLongPiece, pSrc)) != 0)
		{
			unsigned char* pDst = (unsigned char*)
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

void IduckdbCursor::BindCLob(SAParam& Param)
{
	if (NULL != Param.m_fnWriter)
	{
		size_t nWritten = 0l;
		size_t nActualWrite;
		SAPieceType_t ePieceType = SA_FirstPiece;
		void* pSrc;
		while ((nActualWrite = Param.InvokeWriter(
			ePieceType, IduckdbConnection::MaxLongPiece, pSrc)) != 0)
		{
			unsigned char* pDst = (unsigned char*)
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
	m_nCurrentRow = 0;


	DBAPI().duckdb_destroy_result(&m_handles.result);

	if (NULL != m_handles.stmt)
	{
		DBAPI().duckdb_destroy_prepare(&m_handles.stmt);
	}

	m_handles.reset();
}

/*virtual */
void IduckdbCursor::Cancel()
{
	if (NULL != DBAPI().duckdb_interrupt)
	{
		DBAPI().duckdb_interrupt(Connection().m_handles.conn);
	}
}

/*virtual */
bool IduckdbCursor::ResultSetExists()
{
	return (DBAPI().duckdb_column_count(&m_handles.result) > 0);
}

/*virtual */
void IduckdbCursor::DescribeFields(
	DescribeFields_cb_t fn)
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return;
	}

	idx_t iCol = DBAPI().duckdb_column_count(&m_handles.result);

	for (idx_t i = 0; i < iCol; ++i)
	{
		const char* szName = DBAPI().duckdb_column_name(&m_handles.result, i);
		SAString sName;
#ifdef SA_UNICODE
		sName.SetUTF8Chars(szName);
#else
		sName = SAString(szName);
#endif
		duckdb_type dbType = DBAPI().duckdb_column_type(&m_handles.result, i);
		SADataType_t eDataType = getConnection()->CnvtNativeToStd(dbType);
		(m_pCommand->*fn)(sName, eDataType, dbType, SIZE_MAX, 0, 0, false, (int)iCol);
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
	void* /*pInd*/,
	size_t /*nIndSize*/,
	void* /*pSize*/,
	size_t /*nSizeSize*/,
	void* /*pValue*/,
	size_t /*nValueSize*/)
{
	assert(false);
}

/*virtual */
bool IduckdbCursor::FetchNext()
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return false;
	}

	if (m_bFetched)
	{
		if (m_nCurrentRow < (DBAPI().duckdb_row_count(&m_handles.result) + 1))
			m_nCurrentRow += 1;
		else
			return false;
	}

	m_bFetched = true;

	if (m_nCurrentRow >= DBAPI().duckdb_row_count(&m_handles.result))
	{
		return false;
	}

	ConvertRowToFields();
	return true;
}

/*virtual */
bool IduckdbCursor::FetchPrior()
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return false;
	}


	if (m_nCurrentRow > 0)
	{
		m_nCurrentRow -= 1;
	}
	else
		return false;

	m_bFetched = true;

	if (m_nCurrentRow >= DBAPI().duckdb_row_count(&m_handles.result))
	{
		return false;
	}

	ConvertRowToFields();
	return true;
}

/*virtual */
bool IduckdbCursor::FetchFirst()
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return false;
	}

	m_nCurrentRow = 0;

	m_bFetched = true;

	if (m_nCurrentRow >= DBAPI().duckdb_row_count(&m_handles.result))
	{
		return false;
	}

	ConvertRowToFields();
	return true;
}

/*virtual */
bool IduckdbCursor::FetchLast()
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return false;
	}

	m_nCurrentRow = 0;

	m_bFetched = true;

	if (m_nCurrentRow >= DBAPI().duckdb_row_count(&m_handles.result))
	{
		return false;
	}

	ConvertRowToFields();
	return true;
}

/*virtual */
bool IduckdbCursor::FetchPos(int offset, bool Relative/* = false*/)
{
	if (DBAPI().duckdb_column_count(&m_handles.result) <= 0)
	{
		return false;
	}

	idx_t nRow = Relative ? (m_nCurrentRow + offset) :
		(offset >= 0 ? offset : (DBAPI().duckdb_row_count(&m_handles.result) + offset));

	m_bFetched = true;

	if (nRow < 0 || nRow >= DBAPI().duckdb_row_count(&m_handles.result))
	{
		return false;
	}

	m_nCurrentRow = nRow;

	ConvertRowToFields();
	return true;
}

void IduckdbCursor::ConvertRowToFields()
{
	for (int i = 0; i < m_pCommand->FieldCount(); ++i)
	{
		SAField& f = m_pCommand->Field(i + 1);

		if (DBAPI().duckdb_value_is_null(&m_handles.result, i, m_nCurrentRow))
		{
			*f.m_pbNull = true;
			continue;
		}
		*f.m_pbNull = false;

		switch (f.FieldType())
		{
		case SA_dtInt32:
			f.m_eDataType = SA_dtInt32;
			*(sa_int32_t*)f.m_pScalar = DBAPI().duckdb_value_int32(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtUInt32:
			f.m_eDataType = SA_dtUInt32;
			*(sa_uint32_t*)f.m_pScalar = DBAPI().duckdb_value_uint32(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtShort:
			f.m_eDataType = SA_dtShort;
			*(short*)f.m_pScalar = DBAPI().duckdb_value_int16(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtUShort:
			f.m_eDataType = SA_dtUShort;
			*(unsigned short*)f.m_pScalar = DBAPI().duckdb_value_uint16(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtInt64:
			f.m_eDataType = SA_dtInt64;
			*(sa_int64_t*)f.m_pScalar = DBAPI().duckdb_value_int64(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtUInt64:
			f.m_eDataType = SA_dtUInt64;
			*(sa_uint64_t*)f.m_pScalar = DBAPI().duckdb_value_uint64(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtDouble:
			f.m_eDataType = SA_dtDouble;
			*(double*)f.m_pScalar = DBAPI().duckdb_value_double(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtBool:
			f.m_eDataType = SA_dtBool;
			*(bool*)f.m_pScalar = DBAPI().duckdb_value_boolean(&m_handles.result, i, m_nCurrentRow);
			break;

		case SA_dtBytes:
		case SA_dtBLob:
		case SA_dtLongBinary:
		{
			f.m_eDataType = SA_dtBytes;
			duckdb_blob blob = DBAPI().duckdb_value_blob(&m_handles.result, i, m_nCurrentRow);
			if (blob.size <= 0 || NULL == blob.data)
			{
				*f.m_pbNull = true;
			}
			else
			{
				*f.m_pString = SAString((const void*)blob.data, (size_t)blob.size);
				DBAPI().duckdb_free(blob.data);
			}
		}
		break;

		case SA_dtNumeric:
		{
			f.m_eDataType = SA_dtNumeric;
			duckdb_string str = DBAPI().duckdb_value_string(&m_handles.result, i, m_nCurrentRow);
			if (str.size <= 0 || NULL == str.data)
			{
				*f.m_pbNull = true;
			}
			else
			{
				*f.m_pNumeric = SAString((const char*)str.data, (size_t)str.size);
				DBAPI().duckdb_free(str.data);
			}
		}
		break;

		case SA_dtDateTime:
		{
			f.m_eDataType = SA_dtDateTime;
			duckdb_type type = (duckdb_type)f.FieldNativeType();
			switch (type)
			{
			case DUCKDB_TYPE_DATE:
			{
				duckdb_date_struct val = DBAPI().duckdb_from_date(
					DBAPI().duckdb_value_date(&m_handles.result, i, m_nCurrentRow));
				*f.m_pDateTime = SADateTime(val.year, val.month, val.day);
			}
			break;
			case DUCKDB_TYPE_TIME:
			{
				duckdb_time_struct val = DBAPI().duckdb_from_time(
					DBAPI().duckdb_value_time(&m_handles.result, i, m_nCurrentRow));
				*f.m_pDateTime = SADateTime(val.hour, val.min, val.sec, val.micros * 1000);
			}
			break;
			case DUCKDB_TYPE_TIMESTAMP:
			case DUCKDB_TYPE_TIMESTAMP_S:
			case DUCKDB_TYPE_TIMESTAMP_MS:
			case DUCKDB_TYPE_TIMESTAMP_NS:
			{
				duckdb_timestamp_struct val = DBAPI().duckdb_from_timestamp(
					DBAPI().duckdb_value_timestamp(&m_handles.result, i, m_nCurrentRow));
				*f.m_pDateTime = SADateTime(val.date.year, val.date.month, val.date.day,
					val.time.hour, val.time.min, val.time.sec, val.time.micros * 1000);
			}
			break;
			default:
			{
				duckdb_string str = DBAPI().duckdb_value_string(&m_handles.result, i, m_nCurrentRow);
				if (str.size <= 0 || NULL == str.data)
				{
					*f.m_pbNull = true;
				}
				else
				{
					SAString sDateVal((const char*)str.data, (size_t)str.size);
					IduckdbConnection::CnvtInternalToDateTime(*f.m_pDateTime, sDateVal);
					DBAPI().duckdb_free(str.data);
				}
			}
			break;
			}
		}
		break;

		case SA_dtInterval:
		{
			f.m_eDataType = SA_dtInterval;
			duckdb_interval val = DBAPI().duckdb_value_interval(&m_handles.result, i, m_nCurrentRow);
			IduckdbConnection::CnvtInternalToInterval(*f.m_pInterval, val);
		}
		break;

		case SA_dtString:
		case SA_dtCLob:
		case SA_dtLongChar:
		default:
		{
			f.m_eDataType = SA_dtString;
			duckdb_string str = DBAPI().duckdb_value_string(&m_handles.result, i, m_nCurrentRow);
			if (str.size <= 0 || NULL == str.data)
			{
				*f.m_pbNull = true;
			}
			else
			{

#ifdef SA_UNICODE
				f.m_pString->SetUTF8Chars((const char*)str.data, (size_t)str.size);
#else
				* f.m_pString = SAString((const char*)str.data, str.size);
#endif		
				DBAPI().duckdb_free(str.data);
			}
		}
		break;

		}
	}
}

/*virtual */
sa_uint64_t IduckdbCursor::GetRowsAffected()
{
	idx_t res = (DBAPI().duckdb_column_count(&m_handles.result) > 0) ?
		(NULL != DBAPI().duckdb_row_count ? DBAPI().duckdb_row_count(&m_handles.result) : sa_uint64_t(-1))
		: DBAPI().duckdb_rows_changed(&m_handles.result);
	return sa_uint64_t(res);
}

/*virtual */
void IduckdbCursor::ReadLongOrLOB(
	ValueType_t /*eValueType*/,
	SAValueRead& vr,
	void* /*pValue*/,
	size_t /*nFieldBufSize*/,
	saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize,
	void* pAddlData)
{
	// we already read the data so we only pass it from the value string into reader
	assert(m_nCurrentRow < DBAPI().duckdb_row_count(&m_handles.result));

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
saCommandHandles* IduckdbCursor::NativeHandles()
{
	return &m_handles;
}

//////////////////////////////////////////////////////////////////////
// IcubeSqlClient Class
//////////////////////////////////////////////////////////////////////

IduckdbClient::IduckdbClient()
{
}

IduckdbClient::~IduckdbClient()
{
}

/*virtual */
IsaAPI* IduckdbClient::QueryAPIInterface(SAOptions* /*pOptions*/)
{
	return new duckdbAPI();
}

//////////////////////////////////////////////////////////////////////
// duckdbAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
ISAConnection* duckdbAPI::NewConnection(SAConnection* pConnection)
{
	return new IduckdbConnection(pConnection);
}


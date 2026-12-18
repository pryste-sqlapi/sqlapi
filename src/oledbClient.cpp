// oledbClient.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <oledbAPI.h>
#include "oledbClient.h"
#include <oledberr.h>


const DBID	SA_DB_NULLID = { { DB_NULLGUID }, { 0 }, { (LPOLESTR)0 } };
const IID	SA_IID_IAccessor = { 0x0c733a8c, 0x2a1c, 0x11ce, { 0xad, 0xe5, 0x00, 0xaa, 0x00, 0x44, 0x77, 0x3d } };

//////////////////////////////////////////////////////////////////////
// IoledbConnection Class
//////////////////////////////////////////////////////////////////////

class IoledbSequentialStream : public ISequentialStream {

private:
	SAParam& param;
	ULONG m_ulRefCount;
	ULONG m_ulBytesLeft;
	SAPieceType_t ePieceType;
	BYTE* m_pReadPtr;
	ULONG m_ulBufSize;

public:
	IoledbSequentialStream(SAParam& param);
	virtual ~IoledbSequentialStream();

public:
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
	virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObj);
	virtual HRESULT STDMETHODCALLTYPE Write(const void*, ULONG, ULONG*);
	virtual HRESULT STDMETHODCALLTYPE Read(void* pv, ULONG cb, ULONG* pcbRead);
};

IoledbSequentialStream::IoledbSequentialStream(SAParam& param) : param(param)
{
	m_ulRefCount = 1;
	ePieceType = SA_FirstPiece;

	if (param.m_fnWriter != NULL)
	{
		m_ulBytesLeft = 0l;
		m_ulBufSize = 0l;
		m_pReadPtr = NULL;
	}
	else
	{
		m_ulBytesLeft = (ULONG)param.m_pString->GetBinaryLength();
		m_pReadPtr = (BYTE*)(const void*)(*param.m_pString);
		m_ulBufSize = (ULONG)param.m_pString->GetBinaryLength();
	}
}

IoledbSequentialStream::~IoledbSequentialStream()
{
}

/*virtual */
ULONG STDMETHODCALLTYPE IoledbSequentialStream::AddRef()
{
	return ++m_ulRefCount;
}

/*virtual */
ULONG STDMETHODCALLTYPE IoledbSequentialStream::Release()
{
	--m_ulRefCount;
	if (m_ulRefCount == 0) {
		delete this;
		return 0;
	}
	return m_ulRefCount;
}

/*virtual */
HRESULT STDMETHODCALLTYPE IoledbSequentialStream::QueryInterface(REFIID riid, void** ppvObj) {
	if (!ppvObj)
		return E_INVALIDARG;
	else
		*ppvObj = NULL;

	if (riid != IID_ISequentialStream && riid != IID_IUnknown)
		return E_NOINTERFACE;

	AddRef();
	*ppvObj = this;
	return S_OK;
}

/*virtual */
HRESULT STDMETHODCALLTYPE IoledbSequentialStream::Write(const void*, ULONG, ULONG*)
{
	return E_NOTIMPL;
}

/*virtual */
HRESULT STDMETHODCALLTYPE IoledbSequentialStream::Read(void* pv, ULONG cb, ULONG* pcbRead)
{
	ULONG ulBytesWritten = 0;
	ULONG ulCBToWrite = cb;
	BYTE* pvb = (BYTE*)pv;

	while (ulBytesWritten < ulCBToWrite)
	{
		if (NULL != param.m_fnWriter && m_ulBytesLeft == 0 && ePieceType != SA_LastPiece && ePieceType != SA_OnePiece)
		{
			m_ulBytesLeft = (ULONG)param.InvokeWriter(ePieceType, param.m_nWriterSize, (void*&)m_pReadPtr);
			m_ulBufSize = m_ulBytesLeft;
		}

		// Make sure we don't write more than our max read size or the size they asked for  
		ULONG ulCBToCopy = sa_min(m_ulBytesLeft, cb);
		if (ulCBToCopy <= 0)
			break;

		memcpy(pvb, m_pReadPtr + (m_ulBufSize - m_ulBytesLeft), ulCBToCopy);
		pvb += ulCBToCopy;
		ulBytesWritten += ulCBToCopy;
		m_ulBytesLeft -= ulCBToCopy;
		cb -= ulCBToCopy;
	}

	if (pcbRead)
		*pcbRead = ulBytesWritten;

	return S_OK;
}

//////////////////////////////////////////////////////////////////////
// IoledbConnection Class
//////////////////////////////////////////////////////////////////////

class IoledbConnection : public ISAConnection
{
	friend class IoledbCursor;

	oledbConnectionHandles m_handles;

	enum MaxLong { MaxLongPiece = (unsigned int)SA_DefaultMaxLong };

	SADataType_t CnvtNativeToStd(
		DBTYPE wType,
		BYTE bPrecision,
		BYTE& bScale,	// can be adjusted by SQLAPI++ if not set by SQL Server
		DBCOLUMNFLAGS dwFlags);
	static DBTYPE CnvtStdToNative(
		SADataType_t eDataType, int precision, int scale);

	static void CnvtNumericToInternal(
		const SANumeric& numeric,
		DB_NUMERIC& Internal);
	static void CnvtInternalToDateTime(
		SADateTime& date_time,
		const DBTIMESTAMP& Internal,
		int nNativeDataType);
	static void CnvtDateTimeToInternal(
		const SADateTime& date_time,
		DBTIMESTAMP& Internal);

	void Commit(BOOL fRetaining);
	void Rollback(BOOL fRetaining);
	void StartTransaction(SAIsolationLevel_t eIsolationLevel);

public:
	oledbAPI& DBAPI() const;

public:
	IoledbConnection(SAConnection* pSAConnection);
	virtual ~IoledbConnection();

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

	virtual void CnvtInternalToInterval(
		SAInterval& interval,
		const void* pInternal,
		int nInternalSize);

	virtual void CnvtInternalToCursor(
		SACommand* pCursor,
		const void* pInternal);
};

/*static */
SADataType_t IoledbConnection::CnvtNativeToStd(
	DBTYPE wType,
	BYTE bPrecision,
	BYTE& bScale,	// can be adjusted by SQLAPI++ if not set by SQL Server
	DBCOLUMNFLAGS dwFlags)
{
	SADataType_t eDataType = SA_dtUnknown;

	switch (wType)
	{
	case DBTYPE_I2:
		// smallint
		// PROCEDURE_PARAMETERS::NUMERIC_SCALE
		eDataType = SA_dtShort;
		break;
	case DBTYPE_UI2:
		// PROCEDURE_PARAMETERS::ORDINAL_POSITION
		// PROCEDURE_PARAMETERS::PARAMETER_TYPE
		// PROCEDURE_PARAMETERS::DATA_TYPE
		// PROCEDURE_PARAMETERS::NUMERIC_PRECISION
		eDataType = SA_dtUShort;
		break;
	case DBTYPE_I4:	// int
		eDataType = SA_dtInt32;
		break;
	case DBTYPE_UI4:
		// PROCEDURE_PARAMETERS::CHARACTER_MAXIMUM_LENGTH
		// PROCEDURE_PARAMETERS::CHARACTER_OCTET_LENGTH
		eDataType = SA_dtUInt32;
		break;
	case DBTYPE_R4:	// float(1<=p<=24), real
		eDataType = SA_dtDouble;
		if (bScale == (BYTE)-1)
			bScale = 7;
		break;
	case DBTYPE_R8:	// float, float(25<=p<=53)
		eDataType = SA_dtDouble;
		if (bScale == (BYTE)-1)
			bScale = 15;
		break;
	case DBTYPE_CY:	// money, smallmoney
		eDataType = SA_dtNumeric;
		//assert(bPrecision != (BYTE)-1);
		if (bScale == (BYTE)-1)
			bScale = 4;	// with accuracy to a ten-thousandth of a monetary unit
		break;
	case DBTYPE_BOOL:
		// bit
		// PROCEDURE_PARAMETERS::PARAMETER_HASDEFAULT
		// PROCEDURE_PARAMETERS::IS_NULLABLE
		eDataType = SA_dtBool;
		break;
	case DBTYPE_VARIANT:
		eDataType = SA_dtString;
		break;
	case DBTYPE_I1:	// do assert but then process as DBTYPE_UI1
		eDataType = SA_dtShort;
		break;
	case DBTYPE_UI1:	// tinyint
		eDataType = SA_dtUShort;
		break;
	case DBTYPE_UI8:	// do assert but then process as DBTYPE_I8
		eDataType = SA_dtUInt64;
		//assert(bPrecision != (BYTE)-1);
		if (bScale == (BYTE)-1)
			bScale = 0;
		break;
	case DBTYPE_I8:	// bigint
		eDataType = SA_dtInt64;
		//assert(bPrecision != (BYTE)-1);
		if (bScale == (BYTE)-1)
			bScale = 0;
		break;
	case DBTYPE_GUID:	// uniqueidentifier (f.ex. 6F9619FF-8B86-D011-B42D-00C04FC964FF)
		eDataType = SA_dtBytes;
		//eDataType = SA_dtString;
		break;
	case DBTYPE_BYTES:
		// binary, binary(n), varbinary, varbinary(n),
		// timestamp,
		// image
		if ((dwFlags & DBCOLUMNFLAGS_ISLONG) != 0)
			eDataType = SA_dtLongBinary;
		else
			eDataType = SA_dtBytes;
		break;
	case DBTYPE_STR:
		// char, char(n), varchar, varchar(n),
		// text
		if ((dwFlags & DBCOLUMNFLAGS_ISLONG) != 0)
			eDataType = SA_dtLongChar;
		else
			eDataType = SA_dtString;
		break;
	case DBTYPE_WSTR:
		// nchar, nchar(n),
		// ntext,
		// nvarchar, nvarchar(n), sysname
		// PROCEDURE_PARAMETERS::PROCEDURE_CATALOG
		// PROCEDURE_PARAMETERS::PROCEDURE_SCHEMA
		// PROCEDURE_PARAMETERS::PROCEDURE_NAME
		// PROCEDURE_PARAMETERS::PARAMETER_NAME
		// PROCEDURE_PARAMETERS::PARAMETER_DEFAULT
		// PROCEDURE_PARAMETERS::DESCRIPTION
		// PROCEDURE_PARAMETERS::TYPE_NAME
		// PROCEDURE_PARAMETERS::LOCAL_TYPE_NAME
		if ((dwFlags & DBCOLUMNFLAGS_ISLONG) != 0)
			eDataType = SA_dtLongChar;
		else
			eDataType = SA_dtString;
		break;
	case DBTYPE_VARNUMERIC:
	case DBTYPE_DECIMAL:
		//assert(false);	// do assert but then process as DBTYPE_NUMERIC
	case DBTYPE_NUMERIC:	// decimal, numeric, decimal(s), numeric(s), decimal(s,p), numeric(s,p)
		if (bScale == 0)
		{
			// check for exact type
			if (bPrecision < 5)
				eDataType = SA_dtShort;
			else if (bPrecision < 10)
				eDataType = SA_dtInt32;
			else if (bPrecision < 19)
				eDataType = SA_dtInt64;
			else
				eDataType = SA_dtNumeric;
		}
		else
			eDataType = SA_dtNumeric;
		break;
	case DBTYPE_DATE:
	case DBTYPE_DBDATE:
	case DBTYPE_DBTIME:
	case DBTYPE_DBTIMESTAMP:	// datetime, smalldatetime
		eDataType = SA_dtDateTime;
		break;

	case DBTYPE_UDT:
	case DBTYPE_HCHAPTER:
	case DBTYPE_PROPVARIANT:
	case DBTYPE_EMPTY:
	case DBTYPE_NULL:
	case DBTYPE_BSTR:
	case DBTYPE_IDISPATCH:
	case DBTYPE_ERROR:
	case DBTYPE_IUNKNOWN:
	case DBTYPE_ARRAY:
	case DBTYPE_BYREF:
	case DBTYPE_VECTOR:
	case DBTYPE_FILETIME:
	case DBTYPE_RESERVED:
	default:
		eDataType = SA_dtUnknown;
		break;
	}

	return eDataType;
}

/*static */
DBTYPE IoledbConnection::CnvtStdToNative(
	SADataType_t eDataType, int precision, int scale)
{
	DBTYPE wType = 0;

	switch (eDataType)
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownDataType, -1, IDS_UNKNOWN_DATA_TYPE);
	case SA_dtBool:
		wType = DBTYPE_BOOL;	// 
		break;
	case SA_dtShort:
		wType = DBTYPE_I2;	// 2-byte signed integer
		break;
	case SA_dtUShort:
		wType = DBTYPE_UI2;	// 2-byte unsigned integer
		break;
	case SA_dtInt32:
		wType = DBTYPE_I4;	// 4-byte signed integer
		break;
	case SA_dtUInt32:
		wType = DBTYPE_UI4;	// 4-byte unsigned integer
		break;
	case SA_dtInt64:
		wType = DBTYPE_I8;	// 4-byte unsigned integer
		break;
	case SA_dtUInt64:
		wType = DBTYPE_UI8;	// 4-byte unsigned integer
		break;
	case SA_dtDouble:
		wType = DBTYPE_R8;	// 8-byte floating-point data
		break;
	case SA_dtNumeric:
		// The NUMERIC typedef structure defined in OLEDB.H.
		// This is an exact numeric value with a fixed precision and fixed scale.
		wType = precision > 38 || precision <= scale ? DBTYPE_VARNUMERIC : DBTYPE_NUMERIC;
		break;
	case SA_dtDateTime:
		// The DBTIMESTAMP typedef defined in OLEDB.H header file.
		wType = DBTYPE_DBTIMESTAMP;
		break;
	case SA_dtString:	// let SQL Server make multi-byte/Unicode conversions if needed
#ifdef SA_UNICODE
		wType = DBTYPE_WSTR;	//
#else	// !SA_UNICODE
		wType = DBTYPE_STR;	// Null-terminated ASCII character string
#endif	// !SA_UNICODE
		break;
	case SA_dtBytes:
		wType = DBTYPE_BYTES;	// A fixed-length array of bytes (unsigned char)
		break;
	case SA_dtLongChar:	// let SQL Server make multi-byte/Unicode conversions if needed
	case SA_dtCLob:
#ifdef SA_UNICODE
		wType = DBTYPE_WSTR;	//
#else	// !SA_UNICODE
		wType = DBTYPE_STR;	// Null-terminated ASCII character string
#endif	// !SA_UNICODE
		break;
	case SA_dtLongBinary:
	case SA_dtBLob:
		wType = DBTYPE_BYTES;	// A fixed-length array of bytes (unsigned char)
		break;
	default:
		assert(false);
	}

	return wType;
}

//////////////////////////////////////////////////////////////////////
// IoledbConnection Construction/Destruction
//////////////////////////////////////////////////////////////////////

IoledbConnection::IoledbConnection(
	SAConnection* pSAConnection) : ISAConnection(pSAConnection)
{
	this->Reset();
}

IoledbConnection::~IoledbConnection()
{
}


//////////////////////////////////////////////////////////////////////
// IoledbClient Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IoledbClient::IoledbClient()
{
	m_globalOLEDB.setAutoUnInitialize(true);
}

IoledbClient::~IoledbClient()
{
}

/*virtual */
void IoledbClient::Initialize()
{
	ISAClient::Initialize();

	m_globalOLEDB.setAutoUnInitialize(false);
}

/*virtual */
void IoledbClient::UnInitialize()
{
	ISAClient::UnInitialize();

	try
	{
		m_globalOLEDB.setClient(SA_Client_NotSpecified);
	}
	catch (SAException&)
	{
		// DO NOTHING!
	}
}

/*virtual */
IsaAPI* IoledbClient::QueryAPIInterface(SAOptions* /*pOptions*/)
{
	return new oledbAPI();
}

/*virtual */
SAPI* IoledbClient::QueryGlobalAPI(SAOptions* /*pOptions*/)
{
	return &m_globalOLEDB;
}

//////////////////////////////////////////////////////////////////////
// IoledbCursor Class
//////////////////////////////////////////////////////////////////////

class IoledbCursor : public ISACursor
{
	// exported handles
	oledbCommandHandles	m_handles;
	// private handles and etc.
	DBBINDING* m_pDBBINDINGRowData;
	int m_nDBBINDINGIndex;
	IAccessor* m_pIAccessorRowData;
	HACCESSOR m_hAccessorRowData;
	HROW* m_prghRows;
	DBROWCOUNT m_cRowsToPrefetch;	// defined in ProcessBatchUntilEndOrResultSet
	DBCOUNTITEM m_cRowsObtained;
	DBCOUNTITEM m_cRowCurrent;

	DBROWCOUNT m_cRowsAffected;

	IAccessor* m_pIAccessorParamData;
	HACCESSOR m_hAccessorParamData;

	bool m_bUseScrollableCursor;

	HANDLE m_hCancelHandle;

	void ReleaseRows();
	void UnRowset(bool keepRowset = false);
	void ProcessBatchUntilEndOrResultSet();
	SAString CallSubProgramSQL();
	void DescribeParamSP_GetParamCount(
		bool& bRet,	// has return value?
		DBCOUNTITEM& cParams);	// without return value if any
	void SetParameterInfo(int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);

	IoledbConnection& Connection() const;
	oledbAPI& DBAPI() const;
	void Check(HRESULT hrOLEDB, IUnknown* pUnk, REFIID);

public:
	IoledbCursor(
		IoledbConnection* pIssOleDbConnection,
		SACommand* pCommand);
	virtual ~IoledbCursor();

protected:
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
		size_t nValueBufSize,
		saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize,
		void* pAddlData);

	virtual void DescribeParamSP();

	virtual saCommandHandles* NativeHandles();

	// Overides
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
	virtual void ConvertString(
		SAString& String,
		const void* pData,
		size_t nRealSize);
	// should return false if client binds output/return parameters
	// according to value type (coersing)
	// should return true if client binds output/return parameters
	// according to parameter type
	// defaults to false, so we overload it in SQLOLEDB client
	virtual bool OutputBindingTypeIsParamType();

	virtual size_t InputBufferSize(
		const SAParam& Param) const;
	virtual size_t OutputBufferSize(
		SADataType_t eDataType,
		size_t nDataSize) const;
	virtual bool IgnoreUnknownDataType();
};

//////////////////////////////////////////////////////////////////////
// IoledbCursor Construction/Destruction
//////////////////////////////////////////////////////////////////////

IoledbCursor::IoledbCursor(
	IoledbConnection* pIoledbConnection,
	SACommand* pCommand) :
	ISACursor(pIoledbConnection, pCommand)
{
	m_pDBBINDINGRowData = NULL;
	m_nDBBINDINGIndex = 0;
	m_prghRows = NULL;
	m_cRowsToPrefetch = 1;
	m_cRowCurrent = 0;

	this->Reset();

	m_hCancelHandle = ::CreateEvent(NULL, FALSE, FALSE, NULL);
}

/*virtual */
IoledbCursor::~IoledbCursor()
{
	if (NULL != m_pDBBINDINGRowData)
		::free(m_pDBBINDINGRowData);

	if (NULL != m_hCancelHandle)
		::CloseHandle(m_hCancelHandle);
}

IoledbConnection& IoledbCursor::Connection() const
{
	return *((IoledbConnection*)m_pISAConnection);
}

oledbAPI& IoledbCursor::DBAPI() const
{
	return Connection().DBAPI();
}

void IoledbCursor::Check(HRESULT hrOLEDB, IUnknown* pUnk, REFIID refiid)
{
	try
	{
		DBAPI().Check(m_pCommand->CommandText(), hrOLEDB, pUnk, refiid);
	}
	catch (SAException& x)
	{
		if (!PreHandleException(x))
			throw;
	}
}

//////////////////////////////////////////////////////////////////////
// IoledbConnection implementation
//////////////////////////////////////////////////////////////////////

oledbAPI& IoledbConnection::DBAPI() const
{
	return *((oledbAPI*)m_pSAConnection->NativeAPI());
}

/*virtual */
void IoledbConnection::CnvtInternalToDateTime(
	SADateTime& date_time,
	const void* pInternal,
	int	nInternalSize,
	int nNativeDataType)
{
	assert((size_t)nInternalSize == sizeof(DBTIMESTAMP));
	if ((size_t)nInternalSize != sizeof(DBTIMESTAMP))
		return;
	CnvtInternalToDateTime(date_time, *(const DBTIMESTAMP*)pInternal, nNativeDataType);
}

/*static */
void IoledbConnection::CnvtInternalToDateTime(
	SADateTime& date_time,
	const DBTIMESTAMP& Internal,
	int nNativeDataType)
{
	switch (nNativeDataType)
	{
	case DBTYPE_DBDATE:
		date_time = SADateTime(
			(int)Internal.year,
			(int)Internal.month,
			(int)Internal.day);
		break;

	case DBTYPE_DBTIME:
		date_time = SADateTime(
			(int)Internal.hour,
			(int)Internal.minute,
			(int)Internal.second,
			(unsigned int)Internal.fraction);
		break;

	case DBTYPE_DBTIMESTAMP:
	default:
		date_time = SADateTime(
			(int)Internal.year,
			(int)Internal.month,
			(int)Internal.day,
			(int)Internal.hour,
			(int)Internal.minute,
			(int)Internal.second,
			(unsigned int)Internal.fraction);
		break;
	}
}

/*virtual */
void IoledbConnection::CnvtInternalToInterval(
	SAInterval& /*interval*/,
	const void* /*pInternal*/,
	int /*nInternalSize*/)
{
	assert(false);
}

/*static */
void IoledbConnection::CnvtDateTimeToInternal(
	const SADateTime& date_time,
	DBTIMESTAMP& Internal)
{
	SADateTime dt = SADateTime::currentDateTime();

	Internal.year = (SHORT)(date_time.hasDate() ? date_time.GetYear() : dt.GetYear());
	Internal.month = (USHORT)(date_time.hasDate() ? date_time.GetMonth() : dt.GetMonth());
	Internal.day = (USHORT)(date_time.hasDate() ? date_time.GetDay() : dt.GetDay());

	Internal.hour = (USHORT)date_time.GetHour();
	Internal.minute = (USHORT)date_time.GetMinute();
	Internal.second = (USHORT)date_time.GetSecond();

	Internal.fraction = (ULONG)date_time.Fraction();
}

/*virtual */
void IoledbConnection::CnvtInternalToCursor(
	SACommand* /*pCursor*/,
	const void* /*pInternal*/)
{
	assert(false);
}

/*virtual */
void IoledbConnection::CnvtInternalToNumeric(
	SANumeric& numeric,
	const void* pInternal,
	int nInternalSize)
{
	if ((size_t)nInternalSize == sizeof(DB_NUMERIC))
	{


		sizeof(DB_VARNUMERIC);

		const DB_NUMERIC* pDB_NUMERIC = (DB_NUMERIC*)pInternal;
		numeric.precision = pDB_NUMERIC->precision;
		numeric.scale = pDB_NUMERIC->scale;
		numeric.sign = pDB_NUMERIC->sign;
		// copy mantissa
		// OLEDB: little endian format
		// SQLAPI: little endian format
		memset(numeric.val, 0, sizeof(numeric.val));
		memcpy(
			numeric.val,
			pDB_NUMERIC->val,
			sa_min(sizeof(numeric.val), sizeof(pDB_NUMERIC->val)));
	}
	else
	{
		const DB_VARNUMERIC* pDB_NUMERIC = (DB_VARNUMERIC*)pInternal;
		numeric.precision = pDB_NUMERIC->precision;
		numeric.scale = pDB_NUMERIC->scale;
		numeric.sign = pDB_NUMERIC->sign;
		// copy mantissa
		// OLEDB: little endian format
		// SQLAPI: little endian format
		memset(numeric.val, 0, sizeof(numeric.val));
		size_t mLen = size_t(0l);
		for (; BYTE(0) != pDB_NUMERIC->val[mLen]; ++mLen);
		memcpy(
			numeric.val,
			pDB_NUMERIC->val,
			sa_min(sizeof(numeric.val), mLen));
	}
}

/*static */
void IoledbConnection::CnvtNumericToInternal(
	const SANumeric& numeric,
	DB_NUMERIC& Internal)
{
	Internal.precision = numeric.precision;
	Internal.scale = numeric.scale;
	// set sign
	// OLEDB: 1 if positive, 0 if negative
	// SQLAPI: 1 if positive, 0 if negative
	Internal.sign = numeric.sign;
	// copy mantissa
	// OLEDB: little endian format
	// SQLAPI: little endian format
	memset(Internal.val, 0, sizeof(Internal.val));
	memcpy(
		Internal.val,
		numeric.val,
		sa_min(sizeof(numeric.val), sizeof(Internal.val)));
}

/*virtual */
int IoledbConnection::GetClientVersion() const
{
	if (NULL != m_handles.pIDBInitialize)
	{
		// Get DataSourceInfo properties
		IDBProperties* pIDBProperties = NULL;
		DBAPI().Check(m_handles.pIDBInitialize->QueryInterface(
			IID_IDBProperties, (void**)&pIDBProperties),
			m_handles.pIDBInitialize, IID_IDBInitialize);

		DBPROPID DataSourceInfoPropertiesIDs[] =
		{
			DBPROP_PROVIDERVER
		};

		DBPROPIDSET DataSourcePropIDsSet;
		DataSourcePropIDsSet.rgPropertyIDs = DataSourceInfoPropertiesIDs;
		DataSourcePropIDsSet.cPropertyIDs = sizeof(DataSourceInfoPropertiesIDs) / sizeof(DBPROPID);
		DataSourcePropIDsSet.guidPropertySet = DBPROPSET_DATASOURCEINFO;

		ULONG cPropertySets = 0l;
		DBPROPSET* rgPropertySets = NULL;

		short nMajor = 0;
		short nMinor = 0;
		try
		{
			DBAPI().Check(pIDBProperties->GetProperties(
				1,
				&DataSourcePropIDsSet,
				&cPropertySets,
				&rgPropertySets),
				pIDBProperties, IID_IDBProperties);

			assert(cPropertySets == 1);
			for (ULONG i = 0; i < rgPropertySets[0].cProperties; ++i)
			{
				if (rgPropertySets[0].rgProperties[i].dwPropertyID == DBPROP_PROVIDERVER)
				{
					assert(rgPropertySets[0].rgProperties[i].vValue.vt == VT_BSTR);
					const wchar_t* bstrClientVer = rgPropertySets[0].rgProperties[i].vValue.bstrVal;
					wchar_t* sPoint;
					nMajor = (short)wcstol(bstrClientVer, &sPoint, 10);
					assert(*sPoint == L'.');
					sPoint++;
					nMinor = (short)wcstol(sPoint, &sPoint, 10);
					break;
				}
			}

			oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
			pIDBProperties->Release();
		}
		catch (SAException&)	// clean-up even on error
		{
			oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
			pIDBProperties->Release();
			throw;
		}

		return nMinor + (nMajor << 16);
	}
	else
		return DBAPI().GetClientVersion();
}

/*virtual */
int IoledbConnection::GetServerVersion() const
{
	// Get DataSourceInfo properties
	IDBProperties* pIDBProperties = NULL;
	DBAPI().Check(m_handles.pIDBInitialize->QueryInterface(
		IID_IDBProperties,
		(void**)&pIDBProperties),
		m_handles.pIDBInitialize, IID_IDBInitialize);

	DBPROPID DataSourceInfoPropertiesIDs[] =
	{
		DBPROP_DBMSVER
	};

	DBPROPIDSET DataSourcePropIDsSet;
	DataSourcePropIDsSet.rgPropertyIDs = DataSourceInfoPropertiesIDs;
	DataSourcePropIDsSet.cPropertyIDs = sizeof(DataSourceInfoPropertiesIDs) / sizeof(DBPROPID);
	DataSourcePropIDsSet.guidPropertySet = SA_DBPROPSET_DATASOURCEINFO;

	ULONG cPropertySets = 0l;
	DBPROPSET* rgPropertySets = NULL;

	short nMajor = 0;
	short nMinor = 0;
	try
	{
		DBAPI().Check(pIDBProperties->GetProperties(
			1,
			&DataSourcePropIDsSet,
			&cPropertySets,
			&rgPropertySets),
			pIDBProperties, IID_IDBProperties);

		assert(cPropertySets == 1);
		for (ULONG i = 0; i < rgPropertySets[0].cProperties; ++i)
		{
			if (rgPropertySets[0].rgProperties[i].dwPropertyID == DBPROP_DBMSVER)
			{
				assert(rgPropertySets[0].rgProperties[i].vValue.vt == VT_BSTR);
				const wchar_t* bstrDBMSVer = rgPropertySets[0].rgProperties[i].vValue.bstrVal;
				wchar_t* sPoint;
				nMajor = (short)wcstol(bstrDBMSVer, &sPoint, 10);
				assert(*sPoint == L'.');
				sPoint++;
				nMinor = (short)wcstol(sPoint, &sPoint, 10);
				break;
			}
		}

		oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
		pIDBProperties->Release();
	}
	catch (SAException&)	// clean-up even on error
	{
		oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
		pIDBProperties->Release();
		throw;
	}

	return SA_MAKELONG(nMinor, nMajor);
}

/*virtual */
SAString IoledbConnection::GetServerVersionString() const
{
	// Get DataSourceInfo properties
	IDBProperties* pIDBProperties = NULL;
	DBAPI().Check(m_handles.pIDBInitialize->QueryInterface(
		IID_IDBProperties,
		(void**)&pIDBProperties),
		m_handles.pIDBInitialize, IID_IDBInitialize);

	DBPROPID DataSourceInfoPropertiesIDs[] =
	{
		DBPROP_DBMSNAME,
		DBPROP_DBMSVER
	};

	DBPROPIDSET DataSourcePropIDsSet;
	DataSourcePropIDsSet.rgPropertyIDs = DataSourceInfoPropertiesIDs;
	DataSourcePropIDsSet.cPropertyIDs = sizeof(DataSourceInfoPropertiesIDs) / sizeof(DBPROPID);
	DataSourcePropIDsSet.guidPropertySet = DBPROPSET_DATASOURCEINFO;

	ULONG cPropertySets = 0;
	DBPROPSET* rgPropertySets = NULL;

	SAString sDBMSName;
	SAString sDBMSVer;
	try
	{
		DBAPI().Check(pIDBProperties->GetProperties(
			1,
			&DataSourcePropIDsSet,
			&cPropertySets,
			&rgPropertySets),
			pIDBProperties, IID_IDBProperties);

		assert(cPropertySets == 1);
		for (ULONG i = 0; i < rgPropertySets[0].cProperties; ++i)
		{
			if (rgPropertySets[0].rgProperties[i].dwPropertyID == DBPROP_DBMSNAME)
			{
				assert(rgPropertySets[0].rgProperties[i].vValue.vt == VT_BSTR);
				sDBMSName = (wchar_t*)rgPropertySets[0].rgProperties[i].vValue.bstrVal;
			}
			else if (rgPropertySets[0].rgProperties[i].dwPropertyID == DBPROP_DBMSVER)
			{
				assert(rgPropertySets[0].rgProperties[i].vValue.vt == VT_BSTR);
				sDBMSVer = (wchar_t*)rgPropertySets[0].rgProperties[i].vValue.bstrVal;
			}
		}

		oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
		pIDBProperties->Release();
	}
	catch (SAException&)	// clean-up even on error
	{
		oledbAPI::CheckAndFreePropertySets(cPropertySets, rgPropertySets);
		pIDBProperties->Release();
		throw;
	}

	return  sDBMSName + _TSA(" ") + sDBMSVer;
}

/*virtual */
bool IoledbConnection::IsConnected() const
{
	return m_handles.pIDBCreateCommand != NULL;
}

/*virtual */
bool IoledbConnection::IsAlive() const
{
	try
	{
		SACommand cmd(m_pSAConnection,
			_TSA("select user"));
		cmd.setOption(_TSA("DBPROP_SERVERCURSOR")) = _TSA("VARIANT_TRUE");
		cmd.Execute();
	}
	catch (SAException&)
	{
		return false;
	}

	return true;
}

/*virtual */
void IoledbConnection::Connect(
	const SAString& sDBString,
	const SAString& sUserID,
	const SAString& sPassword,
	saConnectionHandler_t fHandler)
{
	assert(m_handles.pIDBInitialize == NULL);
	assert(m_handles.pIDBCreateCommand == NULL);


	SAString sServerName, sDatabase, sConnectionOptions, sProviderId;
	SAString sConnectionString = sDBString;
	size_t iPos = sConnectionString.FindOneOf(_TSA("!"));
	if (SIZE_MAX != iPos)
	{
		sProviderId = sDBString.Left(iPos);
		sConnectionString = sDBString.Mid(iPos + 1);
	}
	else
		sProviderId = m_pSAConnection->Option(SACON_OPTION_OLEDB_PROVIDER);
	iPos = sConnectionString.FindOneOf(_TSA("@"));
	size_t iPosRest = sConnectionString.Find(_TSA(';'));
	sServerName = sConnectionString.Left(iPos);
	sDatabase = (SIZE_MAX == iPosRest || iPosRest <= iPos) ?
		sConnectionString.Mid(iPos + 1) : sConnectionString.Mid(iPos + 1, iPosRest - iPos - 1);
	if (iPosRest != SIZE_MAX)
	{
		sConnectionOptions += sConnectionString.Mid(iPosRest + 1);
	}

	CLSID clsid;
	HRESULT hr = ::CLSIDFromProgID(sProviderId.GetWideChars(), &clsid);
	DBAPI().CheckHRESULT(hr);

	// create an instance of OLEDB provider
	DBAPI().CheckHRESULT(::CoCreateInstance(
		clsid, NULL, CLSCTX_INPROC_SERVER,
		IID_IDBInitialize, (void**)&m_handles.pIDBInitialize));

	// create an instance of SQLServer DBAdmin provider
	hr = ::CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER,
		IID_IDBDataSourceAdmin, (void**)&m_handles.pIDBDataSourceAdmin);
	if (!SUCCEEDED(hr))
		m_handles.pIDBDataSourceAdmin = NULL;

	// Set initialization properties
	IDBProperties* pIDBProperties = NULL;
	DBAPI().Check(m_handles.pIDBInitialize->QueryInterface(
		IID_IDBProperties,
		(void**)&pIDBProperties),
		m_handles.pIDBInitialize, IID_IDBInitialize);

	BSTR bsServerName = NULL;
	BSTR bsDatabase = NULL;
	BSTR bsConnectionOptions = NULL;
	BSTR bsUserID = NULL;
	BSTR bsPassword = NULL;

	// set connection properties
	// can be (DBPROPSET_DBINIT):
	// 1) DBPROP_INIT_PROMPT
	// 2) DBPROP_INIT_DATASOURCE
	// 3) DBPROP_AUTH_INTEGRATED
	// 4) DBPROP_AUTH_USERID
	// 5) DBPROP_AUTH_PASSWORD
	// 6) DBPROP_INIT_CATALOG
	// 7) DBPROP_INIT_TIMEOUT
	// 8) DBPROP_INIT_LCID
	// 9) DBPROP_INIT_MODE
	// 10) DBPROP_INIT_PROVIDERSTRING
	DBPROP InitProperties[10];
	// can be (DBPROPSET_DATASOURCE):
	// 1) DBPROP_MULTIPLECONNECTIONS
	// 2) DBPROP_DATASOURCENAME
	DBPROP DataSourceProperties[2];

	// Initialize common property options
	int i;
	for (i = 0; i < (int)(sizeof(InitProperties) / sizeof(DBPROP)); ++i)
	{
		::VariantInit(&InitProperties[i].vValue);
		InitProperties[i].dwOptions = DBPROPOPTIONS_REQUIRED;
		InitProperties[i].colid = SA_DB_NULLID;
	}
	for (i = 0; i < (int)(sizeof(DataSourceProperties) / sizeof(DBPROP)); ++i)
	{
		::VariantInit(&DataSourceProperties[i].vValue);
		DataSourceProperties[i].dwOptions = DBPROPOPTIONS_REQUIRED;
		DataSourceProperties[i].colid = SA_DB_NULLID;
	}

	int nProps = 0;
	// Level of prompting that will be be done to complete the connection process
	SAString sOption = m_pSAConnection->Option(_TSA("DBPROP_INIT_PROMPT"));
	InitProperties[nProps].dwPropertyID = DBPROP_INIT_PROMPT;
	InitProperties[nProps].vValue.vt = VT_I2;
	InitProperties[nProps].vValue.iVal = DBPROMPT_NOPROMPT;
	if (!sOption.CompareNoCase(_TSA("DBPROMPT_PROMPT")))
		InitProperties[nProps].vValue.iVal = DBPROMPT_PROMPT;
	else if (!sOption.CompareNoCase(_TSA("DBPROMPT_COMPLETE")))
		InitProperties[nProps].vValue.iVal = DBPROMPT_COMPLETE;
	else if (!sOption.CompareNoCase(_TSA("DBPROMPT_COMPLETEREQUIRED")))
		InitProperties[nProps].vValue.iVal = DBPROMPT_COMPLETEREQUIRED;
	++nProps;
	// Data source name
	if (!sServerName.IsEmpty())
	{
		bsServerName = SA_SysAllocString(sServerName);
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_DATASOURCE;
		InitProperties[nProps].vValue.vt = VT_BSTR;
		InitProperties[nProps].vValue.bstrVal = bsServerName;
		++nProps;
	}
	// Database (initial catalog)
	if (!sDatabase.IsEmpty())
	{
		bsDatabase = SA_SysAllocString(sDatabase);
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_CATALOG;
		InitProperties[nProps].vValue.vt = VT_BSTR;
		InitProperties[nProps].vValue.bstrVal = bsDatabase;
		++nProps;
	}
	// provider connection string
	if (!sConnectionOptions.IsEmpty())
	{
		bsConnectionOptions = SA_SysAllocString(sConnectionOptions);
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_PROVIDERSTRING;
		InitProperties[nProps].vValue.vt = VT_BSTR;
		InitProperties[nProps].vValue.bstrVal = bsConnectionOptions;
		++nProps;
	}
	// User ID
	if (!sUserID.IsEmpty())
	{
		bsUserID = SA_SysAllocString(sUserID);
		InitProperties[nProps].dwPropertyID = DBPROP_AUTH_USERID;
		InitProperties[nProps].vValue.vt = VT_BSTR;
		InitProperties[nProps].vValue.bstrVal = bsUserID;
		++nProps;
	}
	else
	{
		// Trusted connection?
		if (!getOptionValue(_TSA("DBPROP_AUTH_INTEGRATED"), _TSA("")).IsEmpty())
		{
			InitProperties[nProps].dwPropertyID = DBPROP_AUTH_INTEGRATED;
			InitProperties[nProps].vValue.vt = VT_BSTR;
			// the default authentication service should be used
			InitProperties[nProps].vValue.bstrVal = NULL;
			++nProps;
		}
	}
	// Password
	if (!sUserID.IsEmpty())
	{
		bsPassword = SA_SysAllocString(sPassword);
		InitProperties[nProps].dwPropertyID = DBPROP_AUTH_PASSWORD;
		InitProperties[nProps].vValue.vt = VT_BSTR;
		InitProperties[nProps].vValue.bstrVal = bsPassword;
		++nProps;
	}
	// Connect Timeout
	sOption = m_pSAConnection->Option(_TSA("DBPROP_INIT_TIMEOUT"));
	if (!sOption.IsEmpty())
	{
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_TIMEOUT;
		InitProperties[nProps].vValue.vt = VT_I4;
		InitProperties[nProps].vValue.lVal = sa_tstol(sOption);
		++nProps;
	}
	// Locale?
	sOption = m_pSAConnection->Option(_TSA("DBPROP_INIT_LCID"));
	if (!sOption.IsEmpty())
	{
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_LCID;
		InitProperties[nProps].vValue.vt = VT_I4;
		InitProperties[nProps].vValue.intVal = (INT)sa_tcstol(sOption, NULL, 10);
		++nProps;
	}
	// Init mode
	sOption = m_pSAConnection->Option(_TSA("DBPROP_INIT_MODE"));
	if (!sOption.IsEmpty())
	{
		InitProperties[nProps].dwPropertyID = DBPROP_INIT_MODE;
		InitProperties[nProps].vValue.vt = VT_I4;
		++nProps;
		if (0 == sOption.CompareNoCase(_TSA("DB_MODE_READ")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_READ;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_WRITE")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_WRITE;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_READWRITE")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_READWRITE;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_SHARE_DENY_READ")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_SHARE_DENY_READ;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_SHARE_DENY_WRITE")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_SHARE_DENY_WRITE;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_SHARE_EXCLUSIVE")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_SHARE_EXCLUSIVE;
		else if (0 == sOption.CompareNoCase(_TSA("DB_MODE_SHARE_DENY_NONE")))
			InitProperties[nProps - 1].vValue.intVal = DB_MODE_SHARE_DENY_NONE;
		else
			--nProps; // Unknown value
	}

	int nDataSourceProps = 0;
	sOption = m_pSAConnection->Option(_TSA("DBPROP_MULTIPLECONNECTIONS"));
	if (sOption.CompareNoCase(_TSA("VARIANT_TRUE")) == 0)
	{
		DataSourceProperties[nDataSourceProps].dwPropertyID = DBPROP_MULTIPLECONNECTIONS;
		DataSourceProperties[nDataSourceProps].vValue.vt = VT_BOOL;
		DataSourceProperties[nDataSourceProps].vValue.boolVal = VARIANT_TRUE;
		++nDataSourceProps;
	}
	else if (sOption.CompareNoCase(_TSA("VARIANT_FALSE")) == 0)
	{
		DataSourceProperties[nDataSourceProps].dwPropertyID = DBPROP_MULTIPLECONNECTIONS;
		DataSourceProperties[nDataSourceProps].vValue.vt = VT_BOOL;
		DataSourceProperties[nDataSourceProps].vValue.boolVal = VARIANT_FALSE;
		++nDataSourceProps;
	}

	DBPROPSET rgInitPropSet[2];
	rgInitPropSet[0].guidPropertySet = DBPROPSET_DBINIT;
	rgInitPropSet[0].cProperties = nProps;
	rgInitPropSet[0].rgProperties = InitProperties;

	rgInitPropSet[1].guidPropertySet = DBPROPSET_DATASOURCE;
	rgInitPropSet[1].cProperties = nDataSourceProps;
	rgInitPropSet[1].rgProperties = DataSourceProperties;

	try
	{
		DBAPI().Check(pIDBProperties->SetProperties(
			sizeof(rgInitPropSet) / sizeof(rgInitPropSet[0]), rgInitPropSet),
			pIDBProperties, IID_IDBProperties);

		pIDBProperties->Release();
		SysFreeString(bsServerName);
		SysFreeString(bsDatabase);
		SysFreeString(bsConnectionOptions);
		SysFreeString(bsUserID);
		SysFreeString(bsPassword);
	}
	catch (SAException&)	// clean-up even on error
	{
		if (NULL != m_handles.pIDBDataSourceAdmin)
		{
			m_handles.pIDBDataSourceAdmin->Release();
			m_handles.pIDBDataSourceAdmin = NULL;
		}

		pIDBProperties->Release();
		SysFreeString(bsServerName);
		SysFreeString(bsDatabase);
		SysFreeString(bsConnectionOptions);
		SysFreeString(bsUserID);
		SysFreeString(bsPassword);
		throw;
	}

	if (NULL != fHandler)
		fHandler(*m_pSAConnection, SA_PreConnectHandler);

	try
	{
		DBAPI().Check(m_handles.pIDBInitialize->Initialize(),
			m_handles.pIDBInitialize, IID_IDBInitialize);

		IDBCreateSession* pIDBCreateSession = NULL;
		DBAPI().Check(m_handles.pIDBInitialize->QueryInterface(
			IID_IDBCreateSession,
			(void**)&pIDBCreateSession),
			m_handles.pIDBInitialize, IID_IDBInitialize);

		try
		{
			DBAPI().Check(pIDBCreateSession->CreateSession(
				NULL,
				IID_IDBCreateCommand,
				(IUnknown**)&m_handles.pIDBCreateCommand),
				pIDBCreateSession, IID_IDBCreateSession);

			pIDBCreateSession->Release();

			if (NULL != fHandler)
				fHandler(*m_pSAConnection, SA_PostConnectHandler);
		}
		catch (SAException&)	// clean up on error
		{
			pIDBCreateSession->Release();
			throw;
		}
	}
	catch (SAException&)	// clean up on error
	{
		if (NULL != m_handles.pIDBDataSourceAdmin)
		{
			m_handles.pIDBDataSourceAdmin->Release();
			m_handles.pIDBDataSourceAdmin = NULL;
		}

		m_handles.pIDBInitialize->Uninitialize();
		m_handles.pIDBInitialize->Release();
		m_handles.pIDBInitialize = NULL;
		throw;
	}
}

/*virtual */
void IoledbConnection::Disconnect()
{
	assert(m_handles.pIDBCreateCommand != NULL);

	if (NULL != m_handles.pITransactionLocal)
	{
		m_handles.pITransactionLocal->Release();
		m_handles.pITransactionLocal = NULL;
	}

	m_handles.pIDBCreateCommand->Release();
	m_handles.pIDBCreateCommand = NULL;

	assert(NULL != m_handles.pIDBInitialize);

	DBAPI().Check(m_handles.pIDBInitialize->Uninitialize(),
		m_handles.pIDBInitialize, IID_IDBInitialize);
	m_handles.pIDBInitialize->Release();
	m_handles.pIDBInitialize = NULL;

	if (NULL != m_handles.pIDBDataSourceAdmin)
	{
		m_handles.pIDBDataSourceAdmin->Release();
		m_handles.pIDBDataSourceAdmin = NULL;
	}
}

/*virtual */
void IoledbConnection::Destroy()
{
	assert(m_handles.pIDBCreateCommand != NULL);

	if (m_handles.pITransactionLocal)
	{
		m_handles.pITransactionLocal->Release();
		m_handles.pITransactionLocal = NULL;
	}

	m_handles.pIDBCreateCommand->Release();
	m_handles.pIDBCreateCommand = NULL;

	assert(NULL != m_handles.pIDBInitialize);

	m_handles.pIDBInitialize->Uninitialize();
	m_handles.pIDBInitialize->Release();
	m_handles.pIDBInitialize = NULL;

	if (NULL != m_handles.pIDBDataSourceAdmin)
	{
		m_handles.pIDBDataSourceAdmin->Release();
		m_handles.pIDBDataSourceAdmin = NULL;
	}
}

/*virtual */
void IoledbConnection::Reset()
{
	m_handles.pITransactionLocal = NULL;
	m_handles.pIDBCreateCommand = NULL;

	m_handles.pIDBInitialize = NULL;
	m_handles.pIDBDataSourceAdmin = NULL;
}

void IoledbConnection::Commit(BOOL fRetaining)
{
	if (!m_handles.pITransactionLocal)	// we are in auto-commit
		return;

	// SQL Server returns XACT_E_NOTSUPPORTED
	// if fRetaining == TRUE
	DBAPI().Check(m_handles.pITransactionLocal->Commit(
		FALSE,	// fRetaining
		XACTTC_SYNC,
		0),
		m_handles.pITransactionLocal, IID_ITransactionLocal);
	m_handles.pITransactionLocal->Release();
	m_handles.pITransactionLocal = NULL;

	if (fRetaining)
		StartTransaction(m_pSAConnection->IsolationLevel());
}

void IoledbConnection::Rollback(BOOL fRetaining)
{
	if (!m_handles.pITransactionLocal)	// we are in auto-commit
		return;

	// SQL Server returns XACT_E_NOTSUPPORTED
	// if fRetaining == TRUE
	DBAPI().Check(m_handles.pITransactionLocal->Abort(
		NULL,
		FALSE,	// fRetaining
		FALSE),
		m_handles.pITransactionLocal, IID_ITransaction);

	m_handles.pITransactionLocal->Release();
	m_handles.pITransactionLocal = NULL;

	if (fRetaining)
		StartTransaction(m_pSAConnection->IsolationLevel());
}

/*virtual */
void IoledbConnection::Commit()
{
	Commit(TRUE);
}

/*virtual */
void IoledbConnection::Rollback()
{
	Rollback(TRUE);
}

/*virtual */
saConnectionHandles* IoledbConnection::NativeHandles()
{
	return &m_handles;
}

void IoledbConnection::StartTransaction(
	SAIsolationLevel_t eIsolationLevel)
{
	assert(m_handles.pITransactionLocal == NULL);
	DBAPI().Check(m_handles.pIDBCreateCommand->QueryInterface(
		IID_ITransactionLocal, (void**)&m_handles.pITransactionLocal),
		m_handles.pIDBCreateCommand, IID_IDBCreateCommand);

	ISOLEVEL isoLevel = ISOLATIONLEVEL_UNSPECIFIED;
	switch (eIsolationLevel)
	{
	case SA_ReadUncommitted:
		isoLevel = ISOLATIONLEVEL_READUNCOMMITTED;
		break;
	case SA_ReadCommitted:
		isoLevel = ISOLATIONLEVEL_READCOMMITTED;
		break;
	case SA_RepeatableRead:
		isoLevel = ISOLATIONLEVEL_REPEATABLEREAD;
		break;
	case SA_Serializable:
		isoLevel = ISOLATIONLEVEL_SERIALIZABLE;
		break;
	case SA_LevelUnknown:
		isoLevel = ISOLATIONLEVEL_READCOMMITTED;
		break;
	default:
		assert(false);
	}

	try
	{
		DBAPI().Check(m_handles.pITransactionLocal->StartTransaction(
			isoLevel,
			0,
			NULL,
			NULL),
			m_handles.pITransactionLocal, IID_ITransactionLocal);
	}
	catch (SAException&)
	{
		m_handles.pITransactionLocal->Release();
		m_handles.pITransactionLocal = NULL;

		throw;
	}
}

/*virtual */
void IoledbConnection::setIsolationLevel(
	SAIsolationLevel_t eIsolationLevel)
{
	Commit(FALSE);	// commit transaction if any without retaining

	if (m_pSAConnection->AutoCommit() == SA_AutoCommitOff)
		StartTransaction(eIsolationLevel);
}

/*virtual */
void IoledbConnection::setAutoCommit(
	SAAutoCommit_t eAutoCommit)
{
	Commit(FALSE);	// commit transaction if any without retaining

	switch (eAutoCommit)
	{
	case SA_AutoCommitOff:
		StartTransaction(m_pSAConnection->IsolationLevel());
		break;
	case SA_AutoCommitOn:
		return;	// we are already in auto-commit
	default:
		assert(false);
		return;
	}
}

/*virtual */
ISACursor* IoledbConnection::NewCursor(SACommand* m_pCommand)
{
	return new IoledbCursor(this, m_pCommand);
}

//////////////////////////////////////////////////////////////////////
// IoledbCursor implementation
//////////////////////////////////////////////////////////////////////

/*virtual */
bool IoledbCursor::IsOpened()
{
	return m_handles.pICommandText != NULL;
}

/*virtual */
void IoledbCursor::Open()
{
	assert(m_handles.pICommandText == NULL);

	oledbConnectionHandles* pHandles = (oledbConnectionHandles*)
		m_pISAConnection->NativeHandles();
	Check(pHandles->pIDBCreateCommand->CreateCommand(
		NULL, IID_ICommandText, (IUnknown**)&m_handles.pICommandText),
		pHandles->pIDBCreateCommand, IID_IDBCreateCommand);

	assert(m_handles.pICommandText != NULL);
}

/*virtual */
void IoledbCursor::Close()
{
	assert(m_handles.pICommandText != NULL);

	m_eLastFetchType = EFTYP_NONE;

	m_handles.pICommandText->Release();
	m_handles.pICommandText = NULL;
}

/*virtual */
void IoledbCursor::Destroy()
{
	assert(m_handles.pICommandText != NULL);

	m_eLastFetchType = EFTYP_NONE;

	m_handles.pICommandText->Release();
	m_handles.pICommandText = NULL;
}

/*virtual */
void IoledbCursor::Reset()
{
	if (NULL != m_pDBBINDINGRowData)
	{
		::free(m_pDBBINDINGRowData);
		m_pDBBINDINGRowData = NULL;
	}
	m_pIAccessorRowData = NULL;
	m_hAccessorRowData = NULL;
	if (m_prghRows != NULL)
	{
		::CoTaskMemFree(m_prghRows);
		m_prghRows = NULL;
	}
	m_cRowsObtained = 0;
	m_cRowsAffected = DB_COUNTUNAVAILABLE;

	m_pIAccessorParamData = NULL;
	m_hAccessorParamData = NULL;

	m_bUseScrollableCursor = false;
	m_eLastFetchType = EFTYP_NONE;

	m_handles.pICommandText = NULL;
}

SAString IoledbCursor::CallSubProgramSQL()
{
	int nParams = m_pCommand->ParamCount();

	SAString sSQL;
	sSQL.GetBuffer(m_pCommand->CommandText().GetLength() + 10 + (nParams * 3));
	sSQL = _TSA("{");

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
	if (!sParams.IsEmpty())
	{
		sSQL += _TSA("(");
		sSQL += sParams;
		sSQL += _TSA(")");
	}

	sSQL += _TSA("}");
	sSQL.ReleaseBuffer();
	return sSQL;
}

void IoledbCursor::SetParameterInfo(int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	ICommandWithParameters* pICommandWithParameters = NULL;
	Check(m_handles.pICommandText->QueryInterface(
		IID_ICommandWithParameters,
		(void**)&pICommandWithParameters),
		m_handles.pICommandText, IID_ICommandText);

	DB_UPARAMS cParams = nPlaceHolderCount;
	DB_UPARAMS* pParamOrdinals = (DB_UPARAMS*)
		malloc(sizeof(DB_UPARAMS) * cParams);
	memset(pParamOrdinals, 0, sizeof(DB_UPARAMS) * cParams);
	DBPARAMBINDINFO* pParamBindInfo = (DBPARAMBINDINFO*)
		malloc(sizeof(DBPARAMBINDINFO) * cParams);;
	memset(pParamBindInfo, 0, sizeof(DBPARAMBINDINFO) * cParams);

	for (int i = 0; i < nPlaceHolderCount; i++)
	{
		SAParam* param = ppPlaceHolders[i]->getParam();
		pParamOrdinals[i] = i + 1;

		switch (param->ParamDirType())
		{
		case SA_ParamInput:
			pParamBindInfo[i].dwFlags = DBPARAMFLAGS_ISINPUT;
			break;
		case SA_ParamInputOutput:
			pParamBindInfo[i].dwFlags = DBPARAMFLAGS_ISINPUT | DBPARAMFLAGS_ISOUTPUT;
			break;
		case SA_ParamReturn:
		case SA_ParamOutput:
			pParamBindInfo[i].dwFlags = DBPARAMFLAGS_ISOUTPUT;
			break;
		default:
			break;
		}

		pParamBindInfo[i].ulParamSize = InputBufferSize(*param);

		SADataType_t eDataType = param->DataType();
		switch (IoledbConnection::CnvtStdToNative(
			eDataType == SA_dtUnknown ? SA_dtString : eDataType,
			param->ParamPrecision(), param->ParamScale()))
		{
		case DBTYPE_BOOL:
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_BOOL";
			break;
		case DBTYPE_I2:
			pParamBindInfo[i].bPrecision = 5;
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_I2";
			break;
		case DBTYPE_UI2:
			pParamBindInfo[i].bPrecision = 5;
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_UI2";
			break;
		case DBTYPE_I4:
			pParamBindInfo[i].bPrecision = 10;
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_I4";
			break;
		case DBTYPE_UI4:
			pParamBindInfo[i].bPrecision = 10;
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_UI4";
			break;
		case DBTYPE_I8:
			pParamBindInfo[i].bPrecision = 19;
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_I8";
			break;
		case DBTYPE_R8:
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_R8";
			break;
		case DBTYPE_VARNUMERIC:
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_VARNUMERIC";
			pParamBindInfo[i].bPrecision = (BYTE)param->asNumeric().precision;
			pParamBindInfo[i].bScale = (BYTE)param->asNumeric().scale;
			break;
		case DBTYPE_NUMERIC:
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_NUMERIC";
			pParamBindInfo[i].bPrecision = (BYTE)param->asNumeric().precision;
			pParamBindInfo[i].bScale = (BYTE)param->asNumeric().scale;
			break;
		case DBTYPE_DBTIMESTAMP:
			// The DBTIMESTAMP typedef defined in OLEDB.H header file.
			pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_DBTIMESTAMP";
			break;
		case DBTYPE_WSTR:
			if (isLongOrLob(eDataType))
			{
				pParamBindInfo[i].ulParamSize |= ~0;
				pParamBindInfo[i].pwszDataSourceType = param->getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false) ?
					(LPOLESTR)L"NVARCHAR(MAX)" : (LPOLESTR)L"DBTYPE_WVARCHAR";
			}
			else
			{
				pParamBindInfo[i].ulParamSize =
					(DBLENGTH)param->asString().GetLength();
				pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_WVARCHAR";
			}
			break;
		case DBTYPE_STR:
			if (isLongOrLob(eDataType))
			{
				pParamBindInfo[i].ulParamSize |= ~0;
				pParamBindInfo[i].pwszDataSourceType = param->getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false) ?
					(LPOLESTR)L"VARCHAR(MAX)" : (LPOLESTR)L"DBTYPE_VARCHAR";
			}
			else
			{
				pParamBindInfo[i].ulParamSize =
					(DBLENGTH)param->asString().GetLength();
				pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_VARCHAR";
			}
			break;
		case DBTYPE_BYTES:
			if (isLongOrLob(eDataType))
			{
				pParamBindInfo[i].ulParamSize |= ~0;
				pParamBindInfo[i].pwszDataSourceType = param->getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false) ?
					(LPOLESTR)L"VARBINARY(MAX)" : (LPOLESTR)L"DBTYPE_LONGVARBINARY";
			}
			else
			{
				pParamBindInfo[i].ulParamSize =
					(DBLENGTH)param->asString().GetBinaryLength();
				pParamBindInfo[i].pwszDataSourceType = (LPOLESTR)L"DBTYPE_VARBINARY";
			}
			break;
		default:
			assert(false);
		}
	}

	try
	{
		Check(pICommandWithParameters->SetParameterInfo(
			cParams, pParamOrdinals, pParamBindInfo),
			pICommandWithParameters, IID_ICommandWithParameters);
	}
	catch (SAException&)
	{
		pICommandWithParameters->Release();
		free(pParamOrdinals);
		free(pParamBindInfo);
		throw;
	}

	pICommandWithParameters->Release();
	free(pParamOrdinals);
	free(pParamBindInfo);

	ICommandPrepare* pICommandPrepare = NULL;
	Check(m_handles.pICommandText->QueryInterface(
		IID_ICommandPrepare, (void**)&pICommandPrepare),
		m_handles.pICommandText, IID_ICommandText);

	try
	{
		pICommandPrepare->Unprepare();
		Check(pICommandPrepare->Prepare(0),
			pICommandPrepare, IID_ICommandPrepare);
	}
	catch (SAException&)
	{
		pICommandPrepare->Release();
		throw;
	}

	pICommandPrepare->Release();
}

// prepare statement (also convert to native format if needed)
/*virtual */
void IoledbCursor::Prepare(
	const SAString& sStmt,
	SACommandType_t eCmdType,
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	SAString sStmtOleDb;
	size_t nPos = 0l;
	int i;
	switch (eCmdType)
	{
	case SA_CmdSQLStmt:
		// replace bind variables with '?' place holder
		sStmtOleDb.GetBuffer(sStmt.GetLength());
		for (i = 0; i < nPlaceHolderCount; i++)
		{
			sStmtOleDb += sStmt.Mid(nPos, ppPlaceHolders[i]->getStart() - nPos);
			sStmtOleDb += _TSA("?");
			nPos = ppPlaceHolders[i]->getEnd() + 1;
		}
		// copy tail
		if (nPos < sStmt.GetLength())
			sStmtOleDb += sStmt.Mid(nPos);
		sStmtOleDb.ReleaseBuffer();
		break;
	case SA_CmdStoredProc:
		sStmtOleDb = CallSubProgramSQL();
		break;
	case SA_CmdSQLStmtRaw:
		sStmtOleDb = sStmt;
		break;
	default:
		assert(false);
	}

	// now actually prepare
	BSTR bsStmtOleDb = SA_SysAllocString(sStmtOleDb);
	try
	{
		SA_TRACE_CMD(sStmtOleDb);
		Check(m_handles.pICommandText->SetCommandText(
			DBGUID_DEFAULT, bsStmtOleDb),
			m_handles.pICommandText, IID_ICommandText);
		::SysFreeString(bsStmtOleDb);
	}
	catch (SAException&)
	{
		::SysFreeString(bsStmtOleDb);
		throw;
	}

	SAString sOption = m_pCommand->Option(SACMD_OPTION_OLEDB_COMMAND_PREPARE);
	// we changed the previous default from "optional" to "skip"
	// but use "optional" for stored procedures
	// 2009-04-14: we use "skip" by default for procedures too. See changes at Bind().
	if (0 == sOption.CompareNoCase(_TSA("required")) ||
		0 == sOption.CompareNoCase(_TSA("optional")) /*||
		(sOption.IsEmpty() && SA_CmdStoredProc == eCmdType)*/)
	{
		ICommandPrepare* pICommandPrepare = NULL;
		Check(m_handles.pICommandText->QueryInterface(
			IID_ICommandPrepare, (void**)&pICommandPrepare),
			m_handles.pICommandText, IID_ICommandText);

		HRESULT hr = pICommandPrepare->Prepare(0);

		// we have an option to skip errors checking from Prepare
		// because under some conditions SQL Server
		// can fail to Prepare but will Execute successfully -
		// for example when binding parameters into a sub-select
		// or into a complex batch
		// or smth. like that: SELECT 'nDaysLeft' = DATEDIFF(day, GETDATE(), :1)
		// In fact, by default SQLAPI++ skips errors checking
		// but we have an option to turn it on.
		if (0 == sOption.CompareNoCase(_TSA("required")))
		{
			try
			{
				Check(hr, pICommandPrepare, IID_ICommandPrepare);
			}
			catch (SAException&)
			{
				pICommandPrepare->Release();
				throw;
			}
		}

		pICommandPrepare->Release();
		ICommandWithParameters* pICommandWithParameters = NULL;
		DB_UPARAMS cParams = 0;
		DBPARAMINFO* rgParamInfo = NULL;
		OLECHAR* pNamesBuffer = NULL;
		Check(m_handles.pICommandText->QueryInterface(
			IID_ICommandWithParameters,
			(void**)&pICommandWithParameters),
			m_handles.pICommandText, IID_ICommandText);

		try
		{
			Check(pICommandWithParameters->GetParameterInfo(
				&cParams,
				&rgParamInfo,
				&pNamesBuffer),
				pICommandWithParameters, IID_ICommandWithParameters);
			pICommandWithParameters->Release();
			pICommandWithParameters = NULL;

			::CoTaskMemFree(rgParamInfo);
			rgParamInfo = NULL;
			::CoTaskMemFree(pNamesBuffer);
			pNamesBuffer = NULL;
		}
		catch (SAException&)	// try to clean-up
		{
			if (pICommandWithParameters)
				pICommandWithParameters->Release();
			if (rgParamInfo)
				::CoTaskMemFree(rgParamInfo);
			if (pNamesBuffer)
				::CoTaskMemFree(pNamesBuffer);
			throw;
		}
	}
}

// binds parameters
void IoledbCursor::Bind(
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	// we will use separate bindings for input and output parametrs
	// so: in/out param will be bound twice: as 'pure in' and as 'pure out'
	short nInputs = ParamDirCount(
		nPlaceHolderCount,
		ppPlaceHolders,
		2, SA_ParamInput, SA_ParamInputOutput);
	short nOutputs = ParamDirCount(
		nPlaceHolderCount,
		ppPlaceHolders,
		3, SA_ParamInputOutput, SA_ParamOutput, SA_ParamReturn);

	// we should bind for every place holder ('?')
	DBBINDING* pDBBINDINGBuf = NULL;
	AllocBindBuffer(
		nPlaceHolderCount,
		ppPlaceHolders,
		sizeof(DBSTATUS), sizeof(DBLENGTH),
		(nInputs + nOutputs) * sizeof(DBBINDING),
		(void**)&pDBBINDINGBuf);
	void* pBuf = m_pParamBuffer;
	DBBINDING* pDBBINDING = pDBBINDINGBuf;

	// DBOBJECT structure.
	static DBOBJECT dbobject;
	dbobject.dwFlags = STGM_READ;
	dbobject.iid = IID_ISequentialStream;

	for (int i = 0; i < nPlaceHolderCount; ++i)
	{
		SAParam& Param = *ppPlaceHolders[i]->getParam();

		void* pInd;
		void* pSize;
		size_t nDataBufSize;
		void* pValue;
		IncParamBuffer(pBuf, pInd, pSize, nDataBufSize, pValue);

		void* pobValue = (void*)pValue;
		DBSTATUS* pobStatus = (DBSTATUS*)pInd;
		DBLENGTH* pobLength = (DBLENGTH*)pSize;

		SADataType_t eDataType = Param.DataType();
		SADataType_t eParamType = Param.ParamType();

		DBBINDING* pBindIn = NULL;
		DBBINDING* pBindOut = NULL;
		DBTYPE wTypeIn = 0;
		DBTYPE wTypeOut = 0;

		switch (Param.ParamDirType())
		{
		case SA_ParamInput:
			pBindIn = pDBBINDING++;
			// some type should be set for input (even if Unknown, to bind NULL)
			wTypeIn = IoledbConnection::CnvtStdToNative(
				eDataType == SA_dtUnknown ? SA_dtString : eDataType,
				Param.ParamPrecision(), Param.ParamScale());
			if (isLongOrLob(eDataType) && Param.getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false))
			{
				wTypeIn = DBTYPE_IUNKNOWN; // use ISequentialStream
			}
			break;
		case SA_ParamOutput:
			pBindOut = pDBBINDING++;
			if (isLongOrLob(eParamType))
				wTypeOut = DBTYPE_IUNKNOWN; // use ISequentialStream
			else
				wTypeOut = IoledbConnection::CnvtStdToNative(eParamType, Param.ParamPrecision(), Param.ParamScale());
			break;
		case SA_ParamInputOutput:
			pBindIn = pDBBINDING++;
			// some type should be set for input (even if Unknown, to bind NULL)
			wTypeIn = IoledbConnection::CnvtStdToNative(
				eDataType == SA_dtUnknown ? SA_dtString : eDataType,
				Param.ParamPrecision(), Param.ParamScale());
			if (isLongOrLob(eParamType))
			{
				pBindOut = pDBBINDING++;
				wTypeOut = DBTYPE_IUNKNOWN; // use ISequentialStream
			}
			else
			{
				pBindOut = pDBBINDING++;
				wTypeOut = IoledbConnection::CnvtStdToNative(eParamType, Param.ParamPrecision(), Param.ParamScale());
			}
			break;
		case SA_ParamReturn:
			pBindOut = pDBBINDING++;
			wTypeOut = IoledbConnection::CnvtStdToNative(eParamType, Param.ParamPrecision(), Param.ParamScale());
			break;
		default:
			assert(false);
		}

		DBBINDING* pBindAll[] = { pBindIn, pBindOut };

		for (int iBind = 0; iBind < (int)(sizeof(pBindAll) / sizeof(DBBINDING*)); ++iBind)
		{
			if (pBindAll[iBind])
			{
				DBBINDING& dbbinding = *pBindAll[iBind];
				dbbinding.iOrdinal = (DBORDINAL)i + 1;
				dbbinding.obValue = (DBBYTEOFFSET)
					((unsigned char*)pobValue - (unsigned char*)m_pParamBuffer);
				dbbinding.obLength = (DBBYTEOFFSET)
					((unsigned char*)pobLength - (unsigned char*)m_pParamBuffer);
				dbbinding.obStatus = (DBBYTEOFFSET)
					((unsigned char*)pobStatus - (unsigned char*)m_pParamBuffer);
				dbbinding.pTypeInfo = NULL;
				dbbinding.pObject = NULL;
				dbbinding.pBindExt = NULL;
				dbbinding.dwPart = DBPART_VALUE | DBPART_LENGTH | DBPART_STATUS;
				dbbinding.dwMemOwner = DBMEMOWNER_CLIENTOWNED;
				dbbinding.cbMaxLen = nDataBufSize;
				dbbinding.dwFlags = 0;
				dbbinding.bPrecision = 0;
				dbbinding.bScale = 0;

				if (pBindAll[iBind] == pBindIn)
				{
					dbbinding.eParamIO = DBPARAMIO_INPUT;
					// 2009-04-14: The code below helps with data truncation when ICommandPrepare = skip is used
					if (NULL != pBindOut && !isLongOrLob(eDataType))
						dbbinding.eParamIO |= DBPARAMIO_OUTPUT;
				}
				else if (pBindAll[iBind] == pBindOut)
					dbbinding.eParamIO = DBPARAMIO_OUTPUT;
				else
					assert(false);

				if (pBindAll[iBind] == pBindIn)
				{
					dbbinding.wType = wTypeIn;
					if (DBTYPE_NUMERIC == (dbbinding.wType & DBTYPE_NUMERIC))
					{
						dbbinding.bPrecision = sa_max(Param.asNumeric().precision,
							(BYTE)(Param.ParamPrecision() > 0 ? Param.ParamPrecision() : 0));
						dbbinding.bScale = sa_max(Param.asNumeric().scale,
							(BYTE)(Param.ParamScale() > 0 ? Param.ParamScale() : 0));
					}
					else if (isLongOrLob(eDataType))
					{
						if (Param.getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false))
						{
							dbbinding.pObject = &dbobject;
							dbbinding.dwPart = DBPART_VALUE | DBPART_STATUS;
						}
						else
						{
							dbbinding.wType |= DBTYPE_BYREF;
						}
					}
				}
				else if (pBindAll[iBind] == pBindOut)
				{
					dbbinding.wType = wTypeOut;
					if (DBTYPE_IUNKNOWN == (dbbinding.wType & DBTYPE_IUNKNOWN))
					{
						dbbinding.pObject = &dbobject;
						dbbinding.bPrecision = 255;
					}
					else if (DBTYPE_NUMERIC == (dbbinding.wType & DBTYPE_NUMERIC) ||
						DBTYPE_VARNUMERIC == (dbbinding.wType & DBTYPE_VARNUMERIC))
					{
						dbbinding.bPrecision = (BYTE)Param.ParamPrecision();
						dbbinding.bScale = (BYTE)Param.ParamScale();
					}
				}
				else
					assert(false);
			}
		}

		// set nullness
		if (Param.isNull())
			*pobStatus = DBSTATUS_S_ISNULL;	// field is null
		else
			*pobStatus = DBSTATUS_S_OK;	// field is not null

		if (Param.isDefault())
			*pobStatus = DBSTATUS_S_DEFAULT;

		if (isInputParam(Param))
		{
			*pobLength = (DBLENGTH)InputBufferSize(Param);

			bool bSimple = false;
			if (!Param.isNull())
			{
				switch (eDataType)
				{
				case SA_dtUnknown:
					throw SAException(SA_Library_Error, SA_Library_Error_UnknownParameterType, m_pCommand->CommandText(), -1,
						IDS_UNKNOWN_PARAMETER_TYPE, (const SAChar*)Param.Name());
				case SA_dtBool:
					assert(*pobLength == sizeof(VARIANT_BOOL));
					*(VARIANT_BOOL*)pobValue = Param.asBool() ? VARIANT_TRUE : VARIANT_FALSE;
					break;
				case SA_dtShort:
					assert(*pobLength == sizeof(short));
					*(short*)pobValue = Param.asShort();
					break;
				case SA_dtUShort:
					assert(*pobLength == sizeof(unsigned short));
					*(unsigned short*)pobValue = Param.asShort();
					break;
				case SA_dtInt32:
					assert(*pobLength == sizeof(sa_int32_t));
					*(sa_int32_t*)pobValue = Param.asInt32();
					break;
				case SA_dtUInt32:
					assert(*pobLength == sizeof(sa_uint64_t));
					*(sa_uint64_t*)pobValue = Param.asUInt32();
					break;
				case SA_dtInt64:
					assert(*pobLength == sizeof(sa_int64_t));
					*(sa_int64_t*)pobValue = Param.asInt64();
					break;
				case SA_dtUInt64:
					assert(*pobLength == sizeof(sa_uint64_t));
					*(sa_uint64_t*)pobValue = Param.asUInt64();
					break;
				case SA_dtDouble:
					assert(*pobLength == sizeof(double));
					*(double*)pobValue = Param.asDouble();
					break;
				case SA_dtNumeric:
					assert(*pobLength == sizeof(DB_NUMERIC));
					IoledbConnection::CnvtNumericToInternal(
						Param.asNumeric(),
						*(DB_NUMERIC*)pobValue);
					break;
				case SA_dtDateTime:
					assert(*pobLength == sizeof(DBTIMESTAMP));
					IoledbConnection::CnvtDateTimeToInternal(
						Param.asDateTime(),
						*(DBTIMESTAMP*)pobValue);
					break;
				case SA_dtString:
					// here multi-byte or Unicode data can be bound
					// but *pobLength should always be in bytes
					assert(*pobLength == (DBLENGTH)Param.asString().GetLength() * sizeof(SAChar));
					memcpy(pobValue, (const SAChar*)Param.asString(), *pobLength);
					break;
				case SA_dtBytes:
					assert(*pobLength == (DBLENGTH)Param.asBytes().GetBinaryLength());
					memcpy(pobValue, (const void*)Param.asBytes(), *pobLength);
					break;
				case SA_dtLongBinary:
				case SA_dtBLob:
					assert(*pobLength == sizeof(void*));
					if (Param.getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false))
					{
						IoledbSequentialStream* pStream = new IoledbSequentialStream(Param);
						*(void**)pobValue = (void*)(const void*)pStream;
						*pobLength = ~0;
					}
					else
					{
						// use internal buffer as temp
						WriteLongOrLobToInternalValue(Param);
						*(void**)pobValue = (void*)(const void*)(*Param.m_pString);
						*pobLength = Param.m_pString->GetBinaryLength();
					}
					break;
				case SA_dtLongChar:
				case SA_dtCLob:
					assert(*pobLength == sizeof(void*));
					if (Param.getOptionValue(SAPAR_OPTION_OLEDB_USE_STREAM, false))
					{
						IoledbSequentialStream* pStream = new IoledbSequentialStream(Param);
						*(void**)pobValue = (void*)(const void*)pStream;
						*pobLength = ~0;
					}
					else
					{
						// use internal buffer as temp
						WriteLongOrLobToInternalValue(Param);
						*(void**)pobValue = (void*)(const SAChar*)(*Param.m_pString);
						// here multi-byte or Unicode data can be bound
						// but *pobLength should always be in bytes
						*pobLength = Param.m_pString->GetLength() * sizeof(SAChar);
					}
					break;
				case SA_dtCursor:
				default:
					assert(false);
				}
			}
			// We need this because NULL value bind cannot use DBTYPE_WSTR but only DBTYPE_STR
			else if (eParamType == SA_dtUnknown && pBindIn->wType == DBTYPE_WSTR && !bSimple)
				pBindIn->wType = DBTYPE_STR;
		}
	}

	assert(m_pIAccessorParamData == NULL);
	assert(m_hAccessorParamData == NULL);

	// create parameters data accessor
	Check(m_handles.pICommandText->QueryInterface(
		SA_IID_IAccessor, (void**)&m_pIAccessorParamData),
		m_handles.pICommandText, IID_ICommandText);

	try
	{
		Check(m_pIAccessorParamData->CreateAccessor(
			DBACCESSOR_PARAMETERDATA,
			nInputs + nOutputs,
			pDBBINDINGBuf,	// Structure containing bind info
			0,	// The number of bytes allocated for a single set of parameters or criteria values in the consumer's buffer
			&m_hAccessorParamData,	// Returned accessor handle
			NULL),	// Information about binding validity
			m_pIAccessorParamData, SA_IID_IAccessor);
	}
	catch (SAException&)
	{
		if (m_pIAccessorParamData)
		{
			m_pIAccessorParamData->Release();
			m_pIAccessorParamData = NULL;
		}

		throw;
	}
}

// process SQL Server command batch or stored proc results
// stop if all commands processed or result set encounted
void IoledbCursor::ProcessBatchUntilEndOrResultSet()
{
	if (m_handles.pIMultipleResults)	// if IID_IMultipleResults has been requested
	{
		assert(m_handles.pIRowset == NULL);
		while (m_handles.pIRowset == NULL)
		{
			DBROWCOUNT cRowsAffected = DB_COUNTUNAVAILABLE;
			HRESULT hr = m_handles.pIMultipleResults->GetResult(
				NULL, DBRESULTFLAG_ROWSET, IID_IRowset,
				&cRowsAffected, (IUnknown**)&m_handles.pIRowset);
			if (hr == DB_E_OBJECTOPEN)
			{
				// long output parameter?
				ConvertOutputParams();
				break;
			}
			else if (hr == DB_S_NORESULT)
			{
				// if there are output params (or return param)
				// they are returned now
				ConvertOutputParams();
				break;
			}
			else
			{
				Check(hr, m_handles.pIMultipleResults, IID_IMultipleResults);

				// check cancel event
				if (WAIT_OBJECT_0 == ::WaitForSingleObject(m_hCancelHandle, 0))
				{
					UnRowset();

					m_handles.pIMultipleResults->Release();
					m_handles.pIMultipleResults = NULL;

					break;
				}
			}

			m_cRowsAffected = cRowsAffected;
		}
	}
	else if (!m_handles.pIRowset)
		// if there are output params (or return param)
		// they are returned now (after all rowsets have been processed)
		ConvertOutputParams();

	SAString sOption = m_pCommand->Option(SACMD_PREFETCH_ROWS);
	if (!sOption.IsEmpty())
	{
		m_cRowsToPrefetch = sa_tstol(sOption);
		if (!m_cRowsToPrefetch)
			m_cRowsToPrefetch = 1;
	}
	else
		m_cRowsToPrefetch = 1;

	if (m_bUseScrollableCursor)
		m_cRowsToPrefetch = 1;

	m_cRowsObtained = 0;
	m_cRowCurrent = 0;
}

void IoledbCursor::ReleaseRows()
{
	// release rows from previous call to FetchNext() if any
	if (m_prghRows)
	{
		assert(m_handles.pIRowset);
		if (m_handles.pIRowset)
			Check(m_handles.pIRowset->ReleaseRows(
				m_cRowsObtained,	// cRows
				m_prghRows,	// const HROW     rghRows[]
				NULL,	// rgRowOptions[]
				NULL, // rgRefCounts[]
				NULL), // rgRowStatus[]
				m_handles.pIRowset, IID_IRowset);

		::CoTaskMemFree(m_prghRows);
		m_prghRows = NULL;
	}
}

void IoledbCursor::UnRowset(bool keepRowset/* = false*/)
{
	// release resources from previous fetch if any
	if (!keepRowset && m_pIAccessorRowData)
	{
		if (m_hAccessorRowData)
		{
			Check(m_pIAccessorRowData->ReleaseAccessor(
				m_hAccessorRowData,
				NULL),	// pcRefCount
				m_pIAccessorRowData, SA_IID_IAccessor);
			m_hAccessorRowData = NULL;
		}
		m_pIAccessorRowData->Release();
		m_pIAccessorRowData = NULL;
	}

	// release rows from previous call to FetchNext() if any
	ReleaseRows();

	if (!keepRowset)
	{
		// release results from previous Execute() if any
		if (m_handles.pIRowset)
		{
			m_handles.pIRowset->Release();
			m_handles.pIRowset = NULL;
		}
	}
}

/*virtual */
void IoledbCursor::UnExecute()
{
	// release resources from binding if any
	if (NULL != m_pIAccessorParamData)
	{
		if (NULL != m_hAccessorParamData)
		{
			Check(m_pIAccessorParamData->ReleaseAccessor(
				m_hAccessorParamData, NULL),
				m_pIAccessorParamData, SA_IID_IAccessor);
			m_hAccessorParamData = NULL;
		}
		m_pIAccessorParamData->Release();
		m_pIAccessorParamData = NULL;
	}

	UnRowset();

	m_eLastFetchType = EFTYP_NONE;

	if (NULL != m_handles.pIMultipleResults)
	{
		m_handles.pIMultipleResults->Release();
		m_handles.pIMultipleResults = NULL;
	}
}

struct RowsetOption
{
	const SAChar* NAME;
	DWORD dwPropertyID;
};

// executes statement
/*virtual */
void IoledbCursor::Execute(
	int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	assert(m_handles.pIMultipleResults == NULL);

	m_eLastFetchType = EFTYP_NONE;

	SAString sOption = m_pCommand->Option(SACMD_OPTION_OLEDB_COMMAND_PREPARE);
	if (nPlaceHolderCount > 0 &&
		SA_CmdSQLStmt == m_pCommand->CommandType() &&
		0 == sOption.CompareNoCase(_TSA("SetParameterInfo")))
		SetParameterInfo(nPlaceHolderCount, ppPlaceHolders);

	if (nPlaceHolderCount)
		Bind(nPlaceHolderCount, ppPlaceHolders);

	DBPARAMS dbparam;
	dbparam.pData = m_pParamBuffer;
	dbparam.cParamSets = 1;
	dbparam.hAccessor = m_hAccessorParamData;

	sOption = m_pCommand->Option(_TSA("UseDynamicCursor"));
	if (!sOption.IsEmpty() &&
		(sOption.CompareNoCase(_TSA("1")) == 0 || sOption.CompareNoCase(_TSA("TRUE")) == 0))
	{
		// In a dynamic cursor, the membership, ordering, and values of the rowset can change after
		// the rowset is opened. The row updated, deleted, or inserted after the rowset is opened is
		// visible to the rowset the next time the row is fetched.
		// To obtain a dynamic cursor, the application sets the properties:

		m_pCommand->setOption(SACMD_SCROLLABLE) = _TSA("1");
		m_pCommand->setOption(_TSA("DBPROP_OTHERINSERT")) = _TSA("VARIANT_TRUE");
		m_pCommand->setOption(_TSA("DBPROP_OTHERUPDATEDELETE")) = _TSA("VARIANT_TRUE");
	}

	if (isSetScrollable())
	{
		m_pCommand->setOption(_TSA("DBPROP_CANSCROLLBACKWARDS")) = _TSA("VARIANT_TRUE");
		m_bUseScrollableCursor = true;
	}
	else
	{
		m_bUseScrollableCursor = false;
	}

	try
	{
		// check if some of statement properties are specified
		// currently supported:
		// 1) DBPROP_SERVERCURSOR = (VARIANT_TRUE, VARIANT_FALSE)
		// 2) DBPROP_OTHERINSERT = (VARIANT_TRUE, VARIANT_FALSE)
		// 3) DBPROP_OTHERUPDATEDELETE = (VARIANT_TRUE, VARIANT_FALSE)
		// 4) DBPROP_OWNINSERT = (VARIANT_TRUE, VARIANT_FALSE)
		// 5) DBPROP_OWNUPDATEDELETE = (VARIANT_TRUE, VARIANT_FALSE)
		// 6) DBPROP_REMOVEDELETED = (VARIANT_TRUE, VARIANT_FALSE)
		// 7) DBPROP_COMMANDTIMEOUT = (VT_I4, 0 = an infinite time-out)
		// 8) DBPROP_CANSCROLLBACKWARDS = (VARIANT_TRUE, VARIANT_FALSE)
		// 9) DBPROP_COMMITPRESERVE = (VARIANT_TRUE, VARIANT_FALSE)
		// 10) DBPROP_CLIENTCURSOR = (VARIANT_TRUE, VARIANT_FALSE)
		DBPROP rgProperties[10];

		int i;
		// Initialize common property options
		for (i = 0; i < (int)(sizeof(rgProperties) / sizeof(DBPROP)); ++i)
		{
			::VariantInit(&rgProperties[i].vValue);
			rgProperties[i].dwOptions = DBPROPOPTIONS_REQUIRED;
			rgProperties[i].colid = SA_DB_NULLID;
		}

		int nProps = 0;

		struct RowsetOption ROWSET_OPTIONS[] =
		{
			{ _TSA("DBPROP_SERVERCURSOR"), DBPROP_SERVERCURSOR },
			{ _TSA("DBPROP_OTHERINSERT"), DBPROP_OTHERINSERT },
			{ _TSA("DBPROP_OTHERUPDATEDELETE"), DBPROP_OTHERUPDATEDELETE },
			{ _TSA("DBPROP_OWNINSERT"), DBPROP_OWNINSERT },
			{ _TSA("DBPROP_OWNUPDATEDELETE"), DBPROP_OWNUPDATEDELETE },
			{ _TSA("DBPROP_REMOVEDELETED"), DBPROP_REMOVEDELETED },
			{ _TSA("DBPROP_CANSCROLLBACKWARDS"), DBPROP_CANSCROLLBACKWARDS },
			{ _TSA("DBPROP_COMMITPRESERVE"), DBPROP_COMMITPRESERVE },
			{ _TSA("DBPROP_CLIENTCURSOR"), DBPROP_CLIENTCURSOR }
		};

		for (i = 0; i < (int)(sizeof(ROWSET_OPTIONS) / sizeof(struct RowsetOption)); ++i)
		{
			sOption = m_pCommand->Option(ROWSET_OPTIONS[i].NAME);
			if (sOption.CompareNoCase(_TSA("VARIANT_TRUE")) == 0)
			{
				rgProperties[nProps].dwPropertyID = ROWSET_OPTIONS[i].dwPropertyID;
				rgProperties[nProps].vValue.vt = VT_BOOL;
				rgProperties[nProps].vValue.boolVal = VARIANT_TRUE;
				++nProps;
			}
			else if (sOption.CompareNoCase(_TSA("VARIANT_FALSE")) == 0)
			{
				rgProperties[nProps].dwPropertyID = ROWSET_OPTIONS[i].dwPropertyID;
				rgProperties[nProps].vValue.vt = VT_BOOL;
				rgProperties[nProps].vValue.boolVal = VARIANT_FALSE;
				++nProps;
			}
		}

		// DBPROP_COMMANDTIMEOUT
		sOption = m_pCommand->Option(_TSA("DBPROP_COMMANDTIMEOUT"));
		if (!sOption.IsEmpty())
		{
			rgProperties[nProps].dwPropertyID = DBPROP_COMMANDTIMEOUT;
			rgProperties[nProps].vValue.vt = VT_I4;
			rgProperties[nProps].vValue.lVal = sa_tstol(sOption);
			++nProps;
		}

		if (nProps)
		{
			DBPROPSET rgPropertySets;
			rgPropertySets.guidPropertySet = DBPROPSET_ROWSET;
			rgPropertySets.cProperties = nProps;
			rgPropertySets.rgProperties = rgProperties;

			ICommandProperties* pICommandProperties = NULL;
			Check(m_handles.pICommandText->QueryInterface(
				IID_ICommandProperties,
				(void**)&pICommandProperties),
				m_handles.pICommandText, IID_ICommandText);

			try
			{
				Check(pICommandProperties->SetProperties(
					sizeof(rgPropertySets) / sizeof(DBPROPSET),
					&rgPropertySets),
					pICommandProperties, IID_ICommandProperties);
			}
			catch (SAException&)
			{
				pICommandProperties->Release();
				throw;
			}
			pICommandProperties->Release();
		}

		IID riid = IID_IMultipleResults;
		IUnknown** ppRowset = (IUnknown**)&m_handles.pIMultipleResults;

		SAString sExecute_riid = m_pCommand->Option(SACMD_OPTION_OLEDB_COMMAND_EXECUTE_RIID);
		if (!sExecute_riid.IsEmpty())
		{
			if (sExecute_riid.CompareNoCase(_TSA("IID_NULL")) == 0)
				riid = IID_NULL;
			else if (sExecute_riid.CompareNoCase(_TSA("IID_IRowset")) == 0)
			{
				riid = IID_IRowset;
				ppRowset = (IUnknown**)&m_handles.pIRowset;
			}
			else if (sExecute_riid.CompareNoCase(_TSA("IID_IStream")) == 0)
			{
				riid = IID_IStream;
				ppRowset = NULL;
			}
			else if (sExecute_riid.CompareNoCase(_TSA("IID_ISequentialStream")) == 0)
			{
				riid = IID_ISequentialStream;
				ppRowset = NULL;
			}
		}
		else
		{
			riid = IID_IRowset;
			ppRowset = (IUnknown**)&m_handles.pIRowset;
		}

		::ResetEvent(m_hCancelHandle);

		Check(m_handles.pICommandText->Execute(
			NULL, riid,
			NULL != m_hAccessorParamData ? &dbparam : NULL,
			&m_cRowsAffected, ppRowset),
			m_handles.pICommandText, IID_ICommandText);

		ProcessBatchUntilEndOrResultSet();
	}
	catch (SAException&)
	{
		UnExecute();
		throw;
	}
}

/*virtual */
void IoledbCursor::Cancel()
{
	Check(m_handles.pICommandText->Cancel(),
		m_handles.pICommandText, IID_ICommandText);

	::SetEvent(m_hCancelHandle);
}

/*virtual */
bool IoledbCursor::ResultSetExists()
{
	return (m_bUseScrollableCursor && m_eLastFetchType != EFTYP_NONE) ? false : (m_handles.pIRowset != NULL);
}

/*virtual */
void IoledbCursor::DescribeFields(
	DescribeFields_cb_t fn)
{
	// on SQL Server (and in OLE DB) command should be executed 
	// before fields can be described
	// Prepare() is not enough
	assert(m_handles.pIRowset);
	if (!m_handles.pIRowset)
		return;

	IColumnsInfo* pIColumnsInfo = NULL;
	Check(m_handles.pIRowset->QueryInterface(
		IID_IColumnsInfo,
		(void**)&pIColumnsInfo),
		m_handles.pIRowset, IID_IRowset);

	try
	{
		DBORDINAL cColumns = 0;
		DBCOLUMNINFO* pDBCOLUMNINFO = NULL;
		OLECHAR* pStringsBuffer = NULL;
		Check(pIColumnsInfo->GetColumnInfo(
			&cColumns,
			&pDBCOLUMNINFO,
			&pStringsBuffer),
			pIColumnsInfo, IID_IColumnsInfo);

		for (DBORDINAL iColumn = 0; iColumn < cColumns; ++iColumn)
		{
			// Check it's the bookmark column of the row
			if (0 == pDBCOLUMNINFO[iColumn].iOrdinal)
				continue;

			// For types with well-known scale
			// SQL Server can return (BYTE)-1
			// So, scale will be adjusted by SQLAPI++ in that case
			BYTE bScale = pDBCOLUMNINFO[iColumn].bScale;
			SADataType_t eDataType =
				Connection().CnvtNativeToStd(
					pDBCOLUMNINFO[iColumn].wType,
					pDBCOLUMNINFO[iColumn].bPrecision,
					bScale,
					pDBCOLUMNINFO[iColumn].dwFlags);

			bool bSimple = false;
			if (bSimple)
			{
				if (SA_dtUShort == eDataType)
					eDataType = SA_dtInt32;
				else if (SA_dtNumeric == eDataType)
				{
					eDataType = SA_dtString;
					// we should correct the field size for
					// decimal delimiter and sigh value
					pDBCOLUMNINFO[iColumn].ulColumnSize =
						DBLENGTH(pDBCOLUMNINFO[iColumn].bPrecision) + (bScale > 0 ? 2 : 1);
				}
				else if (DBTYPE_GUID == pDBCOLUMNINFO[iColumn].wType)
				{
					eDataType = SA_dtString;
					// correct field lenght for:
					// {6F9619FF-8B86-D011-B42D-00C04FC964FF}
					pDBCOLUMNINFO[iColumn].ulColumnSize = 38;
				}
			}

			(m_pCommand->*fn)(
				pDBCOLUMNINFO[iColumn].pwszName,
				eDataType,
				pDBCOLUMNINFO[iColumn].wType,
				(int)pDBCOLUMNINFO[iColumn].ulColumnSize,
				pDBCOLUMNINFO[iColumn].bPrecision,
				bScale,	// pass adjusted scale, not original
				(pDBCOLUMNINFO[iColumn].dwFlags & DBCOLUMNFLAGS_MAYBENULL) == 0,
				(int)cColumns);
		}

		if (pDBCOLUMNINFO)
			::CoTaskMemFree(pDBCOLUMNINFO);
		if (pStringsBuffer)
			::CoTaskMemFree(pStringsBuffer);

		pIColumnsInfo->Release();
	}
	catch (SAException&)
	{
		if (pIColumnsInfo)
			pIColumnsInfo->Release();

		throw;
	}
}

/*virtual */
void IoledbCursor::SetSelectBuffers()
{
	if (!m_handles.pIRowset)
		return;

	assert(m_pIAccessorRowData == NULL);
	assert(m_hAccessorRowData == NULL);

	DBCOUNTITEM cFields = FieldCountKnownOnly();
	if (cFields > 0)
	{
		// create row data accessor
		Check(m_handles.pIRowset->QueryInterface(
			SA_IID_IAccessor, (void**)&m_pIAccessorRowData),
			m_handles.pIRowset, IID_IRowset);

		sa_realloc((void**)&m_pDBBINDINGRowData, sizeof(DBBINDING) * cFields);
		m_nDBBINDINGIndex = 0;

		try
		{
			// use default helpers, will fill m_pDBBINDINGRowData[]
			AllocSelectBuffer(sizeof(DBSTATUS), sizeof(DBLENGTH));

			Check(m_pIAccessorRowData->CreateAccessor(
				DBACCESSOR_ROWDATA,	// Accessor will be used to retrieve row data
				cFields,	// Number of columns being bound
				m_pDBBINDINGRowData,	// Structure containing bind info
				0,	// Not used for row accessors
				&m_hAccessorRowData,	// Returned accessor handle
				NULL),	// Information about binding validity
				m_pIAccessorRowData, SA_IID_IAccessor);
		}
		catch (SAException&)
		{
			if (m_pIAccessorRowData)
			{
				m_pIAccessorRowData->Release();
				m_pIAccessorRowData = NULL;
			}

			throw;
		}
	}
}

/*virtual */
size_t IoledbCursor::InputBufferSize(
	const SAParam& Param) const
{
	if (!Param.isNull())
	{
		switch (Param.DataType())
		{
		case SA_dtUInt32:
			return sizeof(sa_uint64_t);
		case SA_dtBool:
			return sizeof(VARIANT_BOOL);
		case SA_dtNumeric:
			return sizeof(DB_VARNUMERIC) + SA_NUMERIC_MANTISSA_SIZE;
		case SA_dtDateTime:
			return sizeof(DBTIMESTAMP);
		case SA_dtString:
			// Under Unicode build we bind Unicode strings directly (in SQLOLEDB)
			// without converting them to multi-byte before binding.
			// So we have to convert characters 
			// to bytes (* sizeof(SAChar)).
			return Param.asString().GetLength() * sizeof(SAChar);
		case SA_dtLongBinary:
		case SA_dtLongChar:
		case SA_dtBLob:
		case SA_dtCLob:
			return sizeof(void*); // for input and output
		default:
			break;
		}
	}

	return ISACursor::InputBufferSize(Param);
}

/*virtual */
size_t IoledbCursor::OutputBufferSize(
	SADataType_t eDataType,
	size_t nDataSize) const
{
	switch (eDataType)
	{
	case SA_dtNumeric:
		return sizeof(DB_VARNUMERIC) + SA_NUMERIC_MANTISSA_SIZE;
	case SA_dtDateTime:
		return sizeof(DBTIMESTAMP);
	case SA_dtString:
		// 1) Always allocate space for NULL (+1).
		// 2) Under Unicode build we will receive strings in Unicode,
		// but buffer should be reported in bytes, not characters
		// so we have to convert nDataSize (reported in characters 
		// by SQLOLEDB) to bytes (* sizeof(SAChar)).
		return (nDataSize + 1) * sizeof(SAChar);
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		return sizeof(void*); // for input and output
	case SA_dtBool:
		return sizeof(VARIANT_BOOL);
	case SA_dtUnknown: // we have to ignore unknown data types
		return 0;
	default:
		break;
	}

	return ISACursor::OutputBufferSize(eDataType, nDataSize);
}

/*virtual */
void IoledbCursor::SetFieldBuffer(
	int nCol,	// 1-based
	void* pInd,
	size_t/* nIndSize*/,
	void* pSize,
	size_t/* nSizeSize*/,
	void* pValue,
	size_t nValueSize)
{
	assert(m_pDBBINDINGRowData);

	SAField& Field = m_pCommand->Field(nCol);

	if (Field.FieldType() == SA_dtUnknown) // ignore unknown field type
		return;

	DBBINDING& DBBINDINGColData = m_pDBBINDINGRowData[m_nDBBINDINGIndex++];
	DBBINDINGColData.iOrdinal = nCol;
	DBBINDINGColData.obValue = (DBBYTEOFFSET)((char*)pValue - (char*)m_pSelectBuffer);
	DBBINDINGColData.obLength = (DBBYTEOFFSET)((char*)pSize - (char*)m_pSelectBuffer);
	DBBINDINGColData.obStatus = (DBBYTEOFFSET)((char*)pInd - (char*)m_pSelectBuffer);
	DBBINDINGColData.pTypeInfo = NULL;
	DBBINDINGColData.pObject = NULL;
	DBBINDINGColData.pBindExt = NULL;
	if (isLongOrLob(Field.FieldType()))
		DBBINDINGColData.dwPart = DBPART_STATUS;
	else
		DBBINDINGColData.dwPart = DBPART_VALUE | DBPART_LENGTH | DBPART_STATUS;
	DBBINDINGColData.dwMemOwner = DBMEMOWNER_CLIENTOWNED;
	DBBINDINGColData.eParamIO = DBPARAMIO_NOTPARAM;
	DBBINDINGColData.cbMaxLen = nValueSize;
	DBBINDINGColData.dwFlags = 0;
	DBBINDINGColData.wType = IoledbConnection::CnvtStdToNative(Field.FieldType(), Field.FieldPrecision(), Field.FieldScale());
	bool bSimple = false;
	if (bSimple)
	{
		// correct wType for SQLServer CE
		if (DBTYPE_R4 == Field.FieldNativeType())
			DBBINDINGColData.wType = DBTYPE_R4;
		else if (DBTYPE_UI1 == Field.FieldNativeType())
			DBBINDINGColData.wType = DBTYPE_UI1;
	}
	DBBINDINGColData.bPrecision = (BYTE)Field.FieldPrecision();
	DBBINDINGColData.bScale = (BYTE)Field.FieldScale();
}

/*virtual */
bool IoledbCursor::ConvertIndicator(
	int/* nPos*/,	// 1-based, can be field or param pos
	int/* nNotConverted*/,
	SAValueRead& vr,
	ValueType_t eValueType,
	void* pInd, size_t nIndSize,
	void* pSize, size_t nSizeSize,
	size_t& nRealSize,
	size_t /*nBulkReadingBufPos*/) const
{
	assert(nIndSize == sizeof(DBSTATUS));
	assert(nSizeSize == sizeof(DBLENGTH));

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

	// set unknown data size to null
	*vr.m_pbNull = eDataType == SA_dtUnknown || *(DBSTATUS*)pInd == DBSTATUS_S_ISNULL;
	if (*vr.m_pbNull)
		return true;	// converted, no need to convert size

	nRealSize = (*(DBLENGTH*)pSize);
	return true;	// converted
}

/*virtual */
bool IoledbCursor::IgnoreUnknownDataType()
{
	return true;
}

// default implementation (ISACursor::OutputBindingTypeIsParamType)
// returns false
// But in SQLOLEDB there is a possibility to bind in/out separately
// and we use this
/*virtual */
bool IoledbCursor::OutputBindingTypeIsParamType()
{
	return true;
}

// default implementation (ISACursor::ConvertString) assumes that data for
// string is in multibyte format always
// (in both Unicode and multi-byte builds)
// it also assumes that nRealSize is always in bytes not characters
// We overload this because our buffer is multi-byte
// under multi-byte build, but Unicode under Unicode build
/*virtual */
void IoledbCursor::ConvertString(SAString& String, const void* pData, size_t nRealSize)
{
	// nRealSize is in bytes but we need in characters,
	// so nRealSize should be a multiply of character size
	assert(nRealSize % sizeof(SAChar) == 0);
	String = SAString((const SAChar*)pData, nRealSize / sizeof(SAChar));
}


/*virtual */
bool IoledbCursor::FetchNext()
{
	if (m_eLastFetchType == EFTYP_LAST) // no record behind last record
	{
		UnRowset(m_bUseScrollableCursor);
		return false;
	}

	if (m_eLastFetchType == EFTYP_PRIOR)
	{
		m_eLastFetchType = EFTYP_NEXT;
		DBROWCOUNT cSaveRowsToPrefetch = m_cRowsToPrefetch;
		m_cRowsToPrefetch = 1;
		FetchNext();
		m_cRowsToPrefetch = cSaveRowsToPrefetch;
	}

	m_eLastFetchType = EFTYP_NEXT;

	if (m_cRowCurrent == m_cRowsObtained)
	{
		// release rows from previous call to FetchNext() if any
		ReleaseRows();

		// get row(s) from server
		if (NULL != m_handles.pIRowset)
			Check(m_handles.pIRowset->GetNextRows(
				DB_NULL_HCHAPTER,	// hChapter
				0,	// lRowsOffset
				m_cRowsToPrefetch,	// cRows
				&m_cRowsObtained,	// pcRowsObtained
				&m_prghRows),	// prghRows
				m_handles.pIRowset, IID_IRowset);
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;
	}

	if (m_cRowsObtained)
	{
		if (NULL != m_hAccessorRowData)
		{
			// ensure that m_cRowCurrent is incremented before the conversion
			// to be compatible with manual LOB retrieving
			Check(m_handles.pIRowset->GetData(
				m_prghRows[m_cRowCurrent++],
				m_hAccessorRowData,
				m_pSelectBuffer),
				m_handles.pIRowset, IID_IRowset);
		}
		// use default helpers
		ConvertSelectBufferToFields(0);
	}
	else
	{
		UnRowset(m_bUseScrollableCursor);
		if (!m_bUseScrollableCursor)
			ProcessBatchUntilEndOrResultSet();
		else
			m_eLastFetchType = EFTYP_LAST;
	}

	return m_cRowsObtained != 0;
}

/*virtual */
bool IoledbCursor::FetchPrior()
{
	bool bRet = false;

	if (m_bUseScrollableCursor)
	{
		if (m_eLastFetchType == EFTYP_FIRST) // no record before first record
		{
			UnRowset(m_bUseScrollableCursor);
			return false;
		}

		if (m_eLastFetchType == EFTYP_NEXT)
		{
			m_eLastFetchType = EFTYP_PRIOR;
			DBROWCOUNT cSaveRowsToPrefetch = m_cRowsToPrefetch;
			m_cRowsToPrefetch = 1;
			FetchPrior();
			m_cRowsToPrefetch = cSaveRowsToPrefetch;
		}

		m_eLastFetchType = EFTYP_PRIOR;

		if (m_cRowCurrent == m_cRowsObtained)
		{
			// release rows from previous call to FetchNext() if any
			ReleaseRows();

			// get row(s) from server
			if (NULL != m_handles.pIRowset)
				Check(m_handles.pIRowset->GetNextRows(
					DB_NULL_HCHAPTER,		// hChapter
					0,						// lRowsOffset
					-1 * m_cRowsToPrefetch,	// cRows (negative number)
					&m_cRowsObtained,	// pcRowsObtained
					&m_prghRows),			// prghRows
					m_handles.pIRowset, IID_IRowset);
			else
				m_cRowsObtained = 0;

			m_cRowCurrent = 0;
		}

		if (m_cRowsObtained)
		{
			if (NULL != m_hAccessorRowData)
			{
				// ensure that m_cRowCurrent is incremented before the conversion
				// to be compatible with manual LOB retrieving
				Check(m_handles.pIRowset->GetData(
					m_prghRows[m_cRowCurrent++],
					m_hAccessorRowData,
					m_pSelectBuffer),
					m_handles.pIRowset, IID_IRowset);
			}
			// use default helpers
			ConvertSelectBufferToFields(0);
		}
		else
		{
			UnRowset(m_bUseScrollableCursor);
		}

		bRet = m_cRowsObtained != 0;
		if (!bRet)
			m_eLastFetchType = EFTYP_FIRST;
	}

	return bRet;
}

/*virtual */
bool IoledbCursor::FetchFirst()
{
	bool bRet = false;

	if (m_bUseScrollableCursor)
	{
		m_eLastFetchType = EFTYP_FIRST;

		// release rows from previous call to FetchNext() if any
		ReleaseRows();

		// get row(s) from server
		if (NULL != m_handles.pIRowset)
		{
			Check(m_handles.pIRowset->RestartPosition(
				DB_NULL_HCHAPTER),	// hChapter			
				m_handles.pIRowset, IID_IRowset);

			assert(m_handles.pIRowset);

			// get row(s) from server
			Check(m_handles.pIRowset->GetNextRows(
				DB_NULL_HCHAPTER,	// hChapter
				0,					// lRowsOffset
				1,					// cRows
				&m_cRowsObtained,	// pcRowsObtained
				&m_prghRows),		// prghRows
				m_handles.pIRowset, IID_IRowset);
		}
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;

		if (m_cRowsObtained)
		{
			if (NULL != m_hAccessorRowData)
			{
				// ensure that m_cRowCurrent is incremented before the conversion
				// to be compatible with manual LOB retrieving
				Check(m_handles.pIRowset->GetData(
					m_prghRows[m_cRowCurrent++],
					m_hAccessorRowData,
					m_pSelectBuffer),
					m_handles.pIRowset, IID_IRowset);
			}
			// use default helpers
			ConvertSelectBufferToFields(0);
		}
		else
		{
			UnRowset(m_bUseScrollableCursor);
		}

		bRet = m_cRowsObtained != 0;
	}

	return bRet;
}

/*virtual */
bool IoledbCursor::FetchLast()
{
	bool bRet = false;

	if (m_bUseScrollableCursor)
	{
		m_eLastFetchType = EFTYP_LAST;

		// release rows from previous call to FetchNext() if any
		ReleaseRows();

		// get row(s) from server
		if (NULL != m_handles.pIRowset)
		{
			Check(m_handles.pIRowset->RestartPosition(
				DB_NULL_HCHAPTER),	// hChapter			
				m_handles.pIRowset, IID_IRowset);

			assert(m_handles.pIRowset);
			assert(m_prghRows == NULL);

			// get row(s) from server
			Check(m_handles.pIRowset->GetNextRows(
				DB_NULL_HCHAPTER,	// hChapter
				0,					// lRowsOffset
				-1,					// cRows (fetch exactly one)
				&m_cRowsObtained,	// pcRowsObtained
				&m_prghRows),		// prghRows
				m_handles.pIRowset, IID_IRowset);
		}
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;

		if (m_cRowsObtained)
		{
			if (NULL != m_hAccessorRowData)
			{
				// ensure that m_cRowCurrent is incremented before the conversion
				// to be compatible with manual LOB retrieving
				Check(m_handles.pIRowset->GetData(
					m_prghRows[m_cRowCurrent++],
					m_hAccessorRowData,
					m_pSelectBuffer),
					m_handles.pIRowset, IID_IRowset);
			}
			// use default helpers
			ConvertSelectBufferToFields(0);
		}
		else
		{
			UnRowset(m_bUseScrollableCursor);
		}

		bRet = m_cRowsObtained != 0;
	}

	return bRet;
}

/*virtual */
bool IoledbCursor::FetchPos(int offset, bool Relative/* = false*/)
{
	bool bRet = false;

	if (m_bUseScrollableCursor)
	{
		m_eLastFetchType = EFTYP_NEXT;

		// release rows from previous call to FetchNext() if any
		ReleaseRows();

		// get row(s) from server
		if (NULL != m_handles.pIRowset)
		{
			if (!Relative)
			{
				Check(m_handles.pIRowset->RestartPosition(
					DB_NULL_HCHAPTER),	// hChapter
					m_handles.pIRowset, IID_IRowset);
			}

			assert(m_handles.pIRowset);
			assert(m_prghRows == NULL);

			DBROWOFFSET lRowsOffset = offset - (Relative ? 1 : 0);

			// get row(s) from server
			Check(m_handles.pIRowset->GetNextRows(
				DB_NULL_HCHAPTER,	// hChapter
				lRowsOffset,		// lRowsOffset
				m_cRowsToPrefetch,	// cRows (fetch exactly one)
				&m_cRowsObtained,	// pcRowsObtained
				&m_prghRows),		// prghRows
				m_handles.pIRowset, IID_IRowset);
		}
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;

		if (m_cRowsObtained)
		{
			if (NULL != m_hAccessorRowData)
			{
				// ensure that m_cRowCurrent is incremented before the conversion
				// to be compatible with manual LOB retrieving
				Check(m_handles.pIRowset->GetData(
					m_prghRows[m_cRowCurrent++],
					m_hAccessorRowData,
					m_pSelectBuffer),
					m_handles.pIRowset, IID_IRowset);
			}
			// use default helpers
			ConvertSelectBufferToFields(0);
		}
		else
		{
			UnRowset(m_bUseScrollableCursor);
		}

		bRet = m_cRowsObtained != 0;
	}

	return bRet;
}

/*virtual */
sa_uint64_t IoledbCursor::GetRowsAffected()
{
	return sa_uint64_t(m_cRowsAffected);
}

/*virtual */
void IoledbCursor::ReadLongOrLOB(
	ValueType_t eValueType,
	SAValueRead& vr,
	void* pValue,
	size_t/* nValueBufSize*/,
	saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize,
	void* pAddlData)
{
	DBTYPE wType = 0;	// native type
	ISequentialStream* pISequentialStream = NULL;
	unsigned int nLongSize = 0;

	// Create the accessor for result set fields
	IAccessor* pIAccessor = NULL;
	HACCESSOR haccessor = NULL;

	switch (eValueType)
	{
	case ISA_FieldValue:
	{
		DBORDINAL iOrdinal = ((SAField&)vr).Pos();
		wType = (DBTYPE)((SAField&)vr).FieldNativeType();

		// Set up the DBOBJECT structure.
		DBOBJECT dbobject;
		dbobject.dwFlags = STGM_READ;
		dbobject.iid = IID_ISequentialStream;

		struct
		{
			ISequentialStream* pISequentialStream;
			DBLENGTH ulLenght;
			DBSTATUS dwStatus;
		} Row =
		{
			NULL,
			0,
			0
		};

		// Create the DBBINDING,
		// requesting a storage-object pointer from SQLOLEDB.
		DBBINDING dbbinding;
		dbbinding.iOrdinal = iOrdinal;
		dbbinding.obValue = 0;
		dbbinding.obLength = (DBBYTEOFFSET)((char*)&Row.ulLenght - (char*)&Row);
		dbbinding.obStatus = (DBBYTEOFFSET)((char*)&Row.dwStatus - (char*)&Row);
		dbbinding.pTypeInfo = NULL;
		dbbinding.pObject = &dbobject;
		dbbinding.pBindExt = NULL;
		dbbinding.dwPart = DBPART_VALUE | DBPART_LENGTH | DBPART_STATUS;
		dbbinding.dwMemOwner = DBMEMOWNER_CLIENTOWNED;
		dbbinding.eParamIO = DBPARAMIO_NOTPARAM;
		dbbinding.cbMaxLen = 0;
		dbbinding.dwFlags = 0;
		dbbinding.wType = DBTYPE_IUNKNOWN;
		dbbinding.bPrecision = 0;
		dbbinding.bScale = 0;

		try
		{
			Check(m_handles.pIRowset->QueryInterface(
				SA_IID_IAccessor,
				(void**)&pIAccessor),
				m_handles.pIRowset, IID_IRowset);
			Check(pIAccessor->CreateAccessor(
				DBACCESSOR_ROWDATA,
				1,
				&dbbinding,
				0,
				&haccessor,
				NULL),
				pIAccessor, SA_IID_IAccessor);


			Check(m_handles.pIRowset->GetData(
				m_prghRows[m_cRowCurrent - 1],
				haccessor,
				&Row),
				m_handles.pIRowset, IID_IRowset);
			if (Row.dwStatus == DBSTATUS_S_ISNULL)
			{
				*(vr.m_pbNull) = true;
				if (Row.pISequentialStream)
					Row.pISequentialStream->Release();
				pIAccessor->ReleaseAccessor(haccessor, NULL);
				pIAccessor->Release();
				return;
			}
			assert(Row.dwStatus == DBSTATUS_S_OK || Row.dwStatus == DBSTATUS_S_ISNULL);

			// Determine size of data if possible
			// From MSDN documentation:
			// When getting data through ISequentialStream,
			// the length is either sizeof(IUnknown *)
			// or the total number of bytes that will be returned
			// through ISequentialStream.
			nLongSize = (unsigned int)(Row.ulLenght == sizeof(IUnknown*) ?
				0 :	// unknown
				Row.ulLenght);

			pISequentialStream = Row.pISequentialStream;
		}
		catch (SAException&) // try to clean-up
		{
			if (NULL != Row.pISequentialStream)
				Row.pISequentialStream->Release();

			if (NULL != pIAccessor)
			{
				if (NULL != haccessor)
					pIAccessor->ReleaseAccessor(haccessor, NULL);
				pIAccessor->Release();
			}

			throw;
		}
	}
	break;
	case ISA_ParamValue:
	{
		wType = (DBTYPE)((SAParam&)vr).ParamNativeType();
		IUnknown* pIUnknown = (IUnknown*)(*(void**)pValue);
		pIUnknown->QueryInterface(
			IID_ISequentialStream,
			(void**)&pISequentialStream);
	}
	break;
	default:
		assert(false);
	}

	assert(NULL != pISequentialStream);

	try
	{
		// OLE-DB can not convert data from ISequentialStream between UNICODE and multibyte
		// So we have to do this if needed
		// Determine if conversion of data beeing read is needed
		// 1. DBTYPE == DBTYPE_WSTR and we are in ANSI build. Convert from UNICODE to multibyte
		// 2. DBTYPE == DBTYPE_STR and we are in UNICODE build. Convert from multibyte to UNICODE
		SADummyConverter DummyConverter;
		SAUnicode2MultibyteConverter Unicode2MultibyteConverter;
		SAMultibyte2UnicodeConverter Multibyte2UnicodeConverter;
		ISADataConverter* pIConverter = &DummyConverter;
		unsigned int nCnvtLongSizeMax = nLongSize;
#ifdef SA_UNICODE
		if (wType == DBTYPE_STR)
		{
			pIConverter = &Multibyte2UnicodeConverter;
			// in the worst case each byte can represent a Unicode character
			nCnvtLongSizeMax = nLongSize * sizeof(wchar_t);
		}
#else	// !SA_UNICODE
		if (wType == DBTYPE_WSTR)
		{
			pIConverter = &Unicode2MultibyteConverter;
			// in the worst case each Unicode char can be converted into MB_CUR_MAX bytes sequence
			nCnvtLongSizeMax = (nLongSize / sizeof(wchar_t)) * MB_CUR_MAX;
		}
#endif	// !SA_UNICODE

		// Read and process nReaderWantedPieceSize bytes at a time.
		unsigned char* pBuf;
		size_t nPieceSize = vr.PrepareReader(
			sa_max(nCnvtLongSizeMax, nLongSize),	// real size is nCnvtLongSizeMax
			IoledbConnection::MaxLongPiece,
			pBuf,
			fnReader,
			nReaderWantedPieceSize,
			pAddlData);
		assert(nPieceSize > 0 && nPieceSize <= IoledbConnection::MaxLongPiece);
		size_t nCnvtPieceSize = nPieceSize;

		SAPieceType_t ePieceType = SA_FirstPiece;
		ULONG nTotalRead = 0l;
		size_t nTotalPassedToReader = 0l;

		do
		{
			if (nLongSize)	// known
				nPieceSize = sa_min(nPieceSize, nLongSize - nTotalRead);

			ULONG cbRead;

			Check(pISequentialStream->Read(
				pBuf,
				(ULONG)nPieceSize,
				&cbRead),
				pISequentialStream, IID_ISequentialStream);

			nTotalRead += cbRead;

			if (nLongSize)	// known
			{
				assert(nTotalRead <= nLongSize);
				if (nTotalRead == nLongSize)
				{
					if (ePieceType == SA_NextPiece)
						ePieceType = SA_LastPiece;
					else    // the whole Long has been read in one piece
					{
						assert(ePieceType == SA_FirstPiece);
						ePieceType = SA_OnePiece;
					}
				}
			}
			else
			{
				if (cbRead < nPieceSize)
				{
					if (ePieceType == SA_NextPiece)
						ePieceType = SA_LastPiece;
					else    // the whole Long has been read in one piece
					{
						assert(ePieceType == SA_FirstPiece);
						ePieceType = SA_OnePiece;
					}
				}
			}

			pIConverter->PutStream(pBuf, cbRead, ePieceType);
			size_t nCnvtSize;
			SAPieceType_t eCnvtPieceType;
			// smart while: initialize nCnvtPieceSize before calling pIConverter->GetStream
			while (nCnvtPieceSize = (nCnvtLongSizeMax ? // known
				sa_min(nCnvtPieceSize, nCnvtLongSizeMax - nTotalPassedToReader) : nCnvtPieceSize),
				pIConverter->GetStream(pBuf, nCnvtPieceSize, nCnvtSize, eCnvtPieceType))
			{
				vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);
				nTotalPassedToReader += nCnvtSize;
			}

			if (ePieceType == SA_FirstPiece)
				ePieceType = SA_NextPiece;
		} while (ePieceType != SA_OnePiece && ePieceType != SA_LastPiece);
		assert(pIConverter->IsEmpty());

		if (NULL != pISequentialStream)
			pISequentialStream->Release();
		pISequentialStream = NULL;

		if (NULL != pIAccessor)
		{
			Check(pIAccessor->ReleaseAccessor(
				haccessor, NULL),
				pIAccessor, SA_IID_IAccessor);
			haccessor = NULL;
			pIAccessor->Release();
			pIAccessor = NULL;
		}
	}
	catch (SAException&) // try to clean-up
	{
		if (NULL != pISequentialStream)
			pISequentialStream->Release();

		if (NULL != pIAccessor)
		{
			if (NULL != haccessor)
				pIAccessor->ReleaseAccessor(haccessor, NULL);
			pIAccessor->Release();
		}

		throw;
	}
}

void IoledbCursor::DescribeParamSP_GetParamCount(
	bool& bRet,	// has return value?
	DBCOUNTITEM& cParams)	// without return value if any
{
	IDBSchemaRowset* pIDBSchemaRowset = NULL;
	IRowset* pIParametersRowset = NULL;
	DBCOUNTITEM cRowsObtained = 0;
	HROW* rghRows = NULL;

	SAString sStoredProc = m_pCommand->CommandText();
	SAString sName, sSchema, sCatalog;

	// the sProcName can be (SQLServer/OLE DB):
	// a) qualifier.owner.name (CATALOG.SCHEMA.NAME)
	// b) owner.name (SCHEMA.NAME)
	// c) name (NAME)
	size_t pos1 = sStoredProc.Find('.');
	if (SIZE_MAX == pos1)	// c)
		sName = sStoredProc;
	else
	{
		size_t pos2 = sStoredProc.Find('.', pos1 + 1);
		if (SIZE_MAX == pos2)	// b)
		{
			sSchema = sStoredProc.Left(pos1);
			sName = sStoredProc.Mid(pos1 + 1);
		}
		else	// a)
		{
			sCatalog = sStoredProc.Left(pos1);
			sSchema = sStoredProc.Mid(pos1 + 1, pos2 - pos1 - 1);
			sName = sStoredProc.Mid(pos2 + 1);
		}
	}

	// get IDBSchemaRowset interface
	// we only need it to get the number of parameters
	// to construct proper {?= call spname(?, ?)}
	// the actual describing then will be done with ICommandWithParameters
	SAConnection* pConnection = m_pCommand->Connection();
	oledbConnectionHandles* pConnectionHandles = (oledbConnectionHandles*)
		pConnection->NativeHandles();

	Check(pConnectionHandles->pIDBCreateCommand->QueryInterface(
		IID_IDBSchemaRowset,
		(void**)&pIDBSchemaRowset),
		pConnectionHandles->pIDBCreateCommand, IID_IDBCreateCommand);

	// construct OLE DB restrictions array
	const SAString* sRestrictions[] =
	{
		&sCatalog,
		&sSchema,
		&sName
	};
	VARIANT rgRestrictions[sizeof(sRestrictions) / sizeof(const SAString*)];
	ULONG cRestrictions = sizeof(rgRestrictions) / sizeof(VARIANT);
	for (ULONG i = 0; i < cRestrictions; ++i)
	{
		if (sRestrictions[i]->IsEmpty())
		{
			rgRestrictions[i].vt = VT_EMPTY;
			rgRestrictions[i].bstrVal = NULL;
		}
		else
		{
			rgRestrictions[i].vt = VT_BSTR;
			rgRestrictions[i].bstrVal = SA_SysAllocString(*sRestrictions[i]);
		}
	}

	try
	{
		Check(pIDBSchemaRowset->GetRowset(
			NULL,
			DBSCHEMA_PROCEDURE_PARAMETERS,
			cRestrictions,
			rgRestrictions,
			IID_IRowset,
			0,
			NULL,
			(IUnknown**)&pIParametersRowset),
			pIDBSchemaRowset, IID_IDBSchemaRowset);

		pIDBSchemaRowset->Release();
		pIDBSchemaRowset = NULL;
		for (ULONG i = 0; i < cRestrictions; ++i)
		{
			::SysFreeString(rgRestrictions[i].bstrVal);
			rgRestrictions[i].bstrVal = NULL;
		}

		// get all rows from server at once
		Check(pIParametersRowset->GetNextRows(
			DB_NULL_HCHAPTER,	// hChapter
			0,	// lRowsOffset
			0x7fffffff,	// cRows
			&cRowsObtained,	// pcRowsObtained
			&rghRows),	// prghRows
			pIParametersRowset, IID_IRowset);

		if (cRowsObtained)
		{
			bRet = true;	// return status code from SP or return value from function - ALWAYS
			cParams = cRowsObtained - 1;
		}
		else
		{
			bRet = false;
			cParams = cRowsObtained;
		}

		if (rghRows)
		{
			Check(pIParametersRowset->ReleaseRows(
				cRowsObtained,	// cRows
				rghRows,	// const HROW     rghRows[]
				NULL,	// rgRowOptions[]
				NULL, // rgRefCounts[]
				NULL), // rgRowStatus[]
				pIParametersRowset, IID_IRowset);
			::CoTaskMemFree(rghRows);
			rghRows = NULL;
		}

		pIParametersRowset->Release();
		pIParametersRowset = NULL;
	}
	catch (SAException&)	// try to clean-up
	{
		if (pIParametersRowset)
		{
			if (rghRows)
			{
				pIParametersRowset->ReleaseRows(
					cRowsObtained,	// cRows
					rghRows,	// const HROW     rghRows[]
					NULL,	// rgRowOptions[]
					NULL, // rgRefCounts[]
					NULL); // rgRowStatus[]
				::CoTaskMemFree(rghRows);
				rghRows = NULL;
			}

			pIParametersRowset->Release();
		}
		if (pIDBSchemaRowset)
			pIDBSchemaRowset->Release();
		for (ULONG i = 0; i < cRestrictions; ++i)
			::SysFreeString(rgRestrictions[i].bstrVal);

		throw;
	}
}

/*virtual */
void IoledbCursor::DescribeParamSP()
{
	bool bRet = false;
	DBCOUNTITEM cParamsMeta = 0;
	DescribeParamSP_GetParamCount(bRet, cParamsMeta);

	SAString sSQL;
	sSQL.GetBuffer(m_pCommand->CommandText().GetLength() + 10 + (int)(cParamsMeta * 3));
	sSQL = _TSA("{");
	if (bRet)
		sSQL += _TSA("?=");

	sSQL += _TSA("call ");
	sSQL += m_pCommand->CommandText();

	// specify parameters
	SAString sParams;
	for (DBCOUNTITEM iParam = 0; iParam < cParamsMeta; ++iParam)
	{
		if (!sParams.IsEmpty())
			sParams += _TSA(", ");
		sParams += _TSA("?");
	}
	if (!sParams.IsEmpty())
	{
		sSQL += _TSA("(");
		sSQL += sParams;
		sSQL += _TSA(")");
	}

	sSQL += _TSA("}");
	sSQL.ReleaseBuffer();

	SACommand cmd(m_pCommand->Connection(), sSQL);
	cmd.setOption(_TSA("ICommandPrepare")) = _TSA("required");
	cmd.Prepare();
	oledbCommandHandles* pCommandHandles = (oledbCommandHandles*)
		cmd.NativeHandles();

	ICommandWithParameters* pICommandWithParameters = NULL;
	DB_UPARAMS cParams = 0;
	DBPARAMINFO* rgParamInfo = NULL;
	OLECHAR* pNamesBuffer = NULL;
	Check(pCommandHandles->pICommandText->QueryInterface(
		IID_ICommandWithParameters,
		(void**)&pICommandWithParameters),
		pCommandHandles->pICommandText, IID_ICommandText);

	try
	{
		Check(pICommandWithParameters->GetParameterInfo(
			&cParams,
			&rgParamInfo,
			&pNamesBuffer),
			pICommandWithParameters, IID_ICommandWithParameters);
		pICommandWithParameters->Release();
		pICommandWithParameters = NULL;

		for (DB_UPARAMS iParam = 0; iParam < cParams; ++iParam)
		{
			SAParamDirType_t eDirType = SA_ParamInput;
			if (iParam == 0 && bRet)
			{
				assert(rgParamInfo[iParam].dwFlags & DBPARAMFLAGS_ISOUTPUT);
				eDirType = SA_ParamReturn;
			}
			else
			{
				if (rgParamInfo[iParam].dwFlags & DBPARAMFLAGS_ISINPUT)
				{
					if (rgParamInfo[iParam].dwFlags & DBPARAMFLAGS_ISOUTPUT)
						eDirType = SA_ParamInputOutput;
					else
						eDirType = SA_ParamInput;
				}
				else if (rgParamInfo[iParam].dwFlags & DBPARAMFLAGS_ISOUTPUT)
					eDirType = SA_ParamOutput;
				else
					assert(false);
			}

			SAString sParamName = rgParamInfo[iParam].pwszName;
			if (sParamName.Left(1) == _TSA("@") && sParamName.Left(2) != _TSA("@@"))
				sParamName.Delete(0);

			// For types with well-known scale
			// SQL Server can return (BYTE)-1
			// So, scale will be adjusted by SQLAPI++ in that case
			BYTE bScale = rgParamInfo[iParam].bScale;
			SADataType_t eDataType =
				Connection().CnvtNativeToStd(
					rgParamInfo[iParam].wType,
					rgParamInfo[iParam].bPrecision,
					bScale,
					rgParamInfo[iParam].dwFlags);

#ifdef SA_PARAM_USE_DEFAULT
			SAParam& p =
#endif
				m_pCommand->CreateParam(
					sParamName,
					eDataType,
					rgParamInfo[iParam].wType,
					(int)rgParamInfo[iParam].ulParamSize,
					rgParamInfo[iParam].bPrecision,
					bScale,	// pass adjusted scale, not original
					eDirType);
#ifdef SA_PARAM_USE_DEFAULT
			if (DBPARAMFLAGS_ISINPUT ==
				(rgParamInfo[iParam].dwFlags & DBPARAMFLAGS_ISINPUT))
				p.setAsDefault();
#endif
		}

		::CoTaskMemFree(rgParamInfo);
		rgParamInfo = NULL;
		::CoTaskMemFree(pNamesBuffer);
		pNamesBuffer = NULL;
	}
	catch (SAException&)	// try to clean-up
	{
		if (pICommandWithParameters)
			pICommandWithParameters->Release();
		if (rgParamInfo)
			::CoTaskMemFree(rgParamInfo);
		if (pNamesBuffer)
			::CoTaskMemFree(pNamesBuffer);
		throw;
	}
}

/*virtual */
saCommandHandles* IoledbCursor::NativeHandles()
{
	return &m_handles;
}

//////////////////////////////////////////////////////////////////////
// oledbAPI class
//////////////////////////////////////////////////////////////////////

oledbAPI::oledbAPI()
{
	ResetAPI();
}

void oledbAPI::ResetAPI()
{

}

oledbConnectionHandles::oledbConnectionHandles()
{
	pIDBInitialize = NULL;
	pIDBDataSourceAdmin = NULL;

	pIDBCreateCommand = NULL;
	pITransactionLocal = NULL;
}

oledbCommandHandles::oledbCommandHandles()
{
	pICommandText = NULL;
	pIMultipleResults = NULL;
	pIRowset = NULL;
}

/*virtual */
ISAConnection* oledbAPI::NewConnection(SAConnection* pConnection)
{
	return new IoledbConnection(pConnection);
}

/*static */
void oledbAPI::CheckAndFreePropertySets(
	ULONG cPropertySets,
	DBPROPSET* rgPropertySets)
{
	if (rgPropertySets)
	{
		for (ULONG nSet = 0; nSet < cPropertySets; ++nSet)
		{
			for (ULONG nProperty = 0; nProperty < rgPropertySets[nSet].cProperties; ++nProperty)
				::VariantClear(&rgPropertySets[nSet].rgProperties[nProperty].vValue);

			::CoTaskMemFree(rgPropertySets[nSet].rgProperties);
		}

		::CoTaskMemFree(rgPropertySets);
	}
}

BSTR oledbAPI::SysAllocString(const SAString& s) const
{
	return SA_SysAllocString(s);
}

void oledbAPI::SysFreeString(BSTR bstr) const
{
	if (bstr)
		::SysFreeString(bstr);
}

/*static */
void oledbAPI::CheckHRESULT(HRESULT hr)
{
	if (SUCCEEDED(hr))
		return;

	void* pMsgBuf;
	FormatMessage(
		FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
		NULL,
		hr,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
		(LPTSTR)&pMsgBuf,
		0,
		NULL);

	SAString s = (LPTSTR)pMsgBuf;
	::LocalFree(pMsgBuf);

	throw SAException(SA_DBMS_API_Error, hr, -1, s);
}

/*virtual */
int oledbAPI::GetClientVersion() const
{
	return 0;	// unknown
}

/*virtual */
void oledbAPI::ThreadInit()
{
#if defined(SA_NO_WIN32_DCOM)
	CheckHRESULT(::CoInitialize(NULL));
#else
	// CoInitializeEx can fail if calling application
	// already initialized COM with different threading model
	// We will be ready
	HRESULT hr = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (hr == RPC_E_CHANGED_MODE)
		CheckHRESULT(::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED));
	else
		CheckHRESULT(hr); // don't worry S_FALSE doesn't throw an exception.
#endif
}

/*virtual */
void oledbAPI::ThreadEnd()
{
	::CoUninitialize();
}

void oledbAPI::Check(HRESULT hrOLEDB, IUnknown* pIUnknown, REFIID riid) const
{
	Check(SAString(), hrOLEDB, pIUnknown, riid);
}

void oledbAPI::Check(const SAString& sCommandText, HRESULT hrOLEDB, IUnknown* /*pIUnknown*/, REFIID /*riid*/) const
{
	if (SUCCEEDED(hrOLEDB))
		return;

	SAString sErr;
	int iErrPos = -1;

	IErrorInfo* pIErrorInfo = NULL;
	IErrorRecords* pIErrorRecords = NULL;
	LONG lFinalNativeError = 0l;
	SAException* pNested = NULL;

	// Obtain the current Error object, if any, by using the
	// OLE Automation GetErrorInfo function, which will give
	// us back an IErrorInfo interface pointer if successful
	if (SUCCEEDED(::GetErrorInfo(0, &pIErrorInfo)) && pIErrorInfo)
	{
		// OLE DB extends the OLE Automation error model by allowing
		// Error objects to support the IErrorRecords interface; this
		// interface can expose information on multiple errors.

		if (SUCCEEDED(pIErrorInfo->QueryInterface(
			IID_IErrorRecords,
			(void**)&pIErrorRecords) && pIErrorRecords))
		{
			pIErrorInfo->Release();
			pIErrorInfo = NULL;
			ERRORINFO ErrorInfo;

			ULONG cRecords = 0;

			pIErrorRecords->GetRecordCount(&cRecords);

			LCID lcids[] =
			{
				::GetUserDefaultLCID(),
				::GetSystemDefaultLCID(),
				MAKELCID(MAKELANGID(
				LANG_ENGLISH, SUBLANG_DEFAULT), SORT_DEFAULT)
			};

			for (ULONG ulRecordNum = cRecords; ulRecordNum > 0; --ulRecordNum)
			{
				LONG lNativeError = 0;
				SAString sState;
				ISQLErrorInfo* pISQLErrorInfo = NULL;

				if (!sErr.IsEmpty())
					pNested = new SAException(pNested, SA_DBMS_API_Error, lFinalNativeError, sCommandText, -1, sErr);

				sErr.Empty();
				sState.Empty();

				// try ISQLErrorInfo
				if (SUCCEEDED(pIErrorRecords->GetCustomErrorObject(
					ulRecordNum - 1,
					IID_ISQLErrorInfo,
					(IUnknown**)&pISQLErrorInfo)) && pISQLErrorInfo)
				{
					BSTR bstrSQLState = NULL;

					pISQLErrorInfo->GetSQLInfo(&bstrSQLState, &lNativeError);
					sState = SAString(bstrSQLState, ::SysStringLen(bstrSQLState));

					if (bstrSQLState)
						::SysFreeString(bstrSQLState);
					pISQLErrorInfo->Release();
				}
				else if (SUCCEEDED(pIErrorRecords->GetBasicErrorInfo(ulRecordNum - 1, &ErrorInfo)))
				{
					// Attempt to retrieve basic error information for this error.
					lNativeError = ErrorInfo.dwMinor;
				}

				if (!sState.IsEmpty())
					sErr = sState + _TSA(" ");

				SAString s;
				for (int iLCID = 0; iLCID < (int)(sizeof(lcids) / sizeof(LCID)); ++iLCID)
				{
					pIErrorRecords->GetErrorInfo(
						ulRecordNum - 1,
						lcids[iLCID],
						&pIErrorInfo);

					if (pIErrorInfo)
					{
						BSTR bstrDescription = NULL;
						if (SUCCEEDED(pIErrorInfo->GetDescription(&bstrDescription)))
						{
							if (!s.IsEmpty())
								s += _TSA("\n");
							s += SAString(bstrDescription, ::SysStringLen(bstrDescription));
							::SysFreeString(bstrDescription);

							pIErrorInfo->Release();
							pIErrorInfo = NULL;

							break;
						}

						pIErrorInfo->Release();
						pIErrorInfo = NULL;
					}
				}

				if (!s.IsEmpty())
					sErr += s;

				lFinalNativeError = lNativeError;
			}
		}
		else
		{
			// The object doesn't support IErrorRecords; 
			// get error information for this single error
			BSTR bstrDescription;
			if (SUCCEEDED(pIErrorInfo->GetDescription(&bstrDescription)))
			{
				sErr = SAString(bstrDescription, ::SysStringLen(bstrDescription));
				::SysFreeString(bstrDescription);
			}
		}
	}
	else
	{
		// There was no Error object, so just display the HRESULT to the user
		void* pMsgBuf;
		::FormatMessage(
			FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
			NULL,
			hrOLEDB,
			::GetUserDefaultLCID(),
			(LPTSTR)&pMsgBuf,
			0,
			NULL);

		sErr = (LPTSTR)pMsgBuf;
		::LocalFree(pMsgBuf);
	}

	if (pIErrorRecords)
		pIErrorRecords->Release();
	if (pIErrorInfo)
		pIErrorInfo->Release();

	throw SAException(pNested, SA_DBMS_API_Error, lFinalNativeError > 0 ? lFinalNativeError : hrOLEDB, sCommandText, iErrPos, sErr);
}

/*virtual */
void oledbAPI::InitializeClient(const SAOptions* pOptions)
{
	// "COINIT_MULTITHREADED"
	// "COINIT_APARTMENTTHREADED"
	// "Skip"
	// "Default"
	SAString sOption = pOptions->Option(SACON_OPTION_OLEDB_INIT);
	if (0 != sOption.CompareNoCase(_TSA("Skip")))
	{
#if defined(SA_NO_WIN32_DCOM)
		CheckHRESULT(::CoInitialize(NULL));
#else
		if (sOption.CompareNoCase(_TSA("COINIT_MULTITHREADED")) == 0)
			CheckHRESULT(::CoInitializeEx(NULL, COINIT_MULTITHREADED));
		else if (sOption.CompareNoCase(_TSA("COINIT_APARTMENTTHREADED")) == 0)
			CheckHRESULT(::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED));
		else	// default
		{
			// CoInitializeEx can fail if calling application
			// already initialized COM with different threading model
			// We will be ready
			HRESULT hr = ::CoInitializeEx(NULL, COINIT_MULTITHREADED);
			if (hr == RPC_E_CHANGED_MODE)
				CheckHRESULT(::CoInitializeEx(NULL, COINIT_APARTMENTTHREADED));
			else
				CheckHRESULT(hr); // don't worry S_FALSE doesn't throw an exception.
		}
#endif
	}
}

/*virtual */
void oledbAPI::UnInitializeClient(const SAPI* /* pSAPI*/, const SAOptions* pOptions)
{
	if (pOptions->Option(SACON_OPTION_OLEDB_INIT).CompareNoCase(_TSA("Skip")))
	{
		::CoUninitialize();
	}

	ResetAPI();
}


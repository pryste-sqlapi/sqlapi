// odbcAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <odbcAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sODBCDLLNames = _TSA("odbc32.dll");
#else
static const char* g_sODBCDLLNames =
#if defined(SQLAPI_OSX)
"libiodbc" SHARED_OBJ_EXT ":libiodbc.3" SHARED_OBJ_EXT ":libiodbc.2" SHARED_OBJ_EXT ":libodbc" SHARED_OBJ_EXT;
#else
"libiodbc" SHARED_OBJ_EXT ":libiodbc" SHARED_OBJ_EXT ".3:libiodbc" SHARED_OBJ_EXT ".2:libodbc" SHARED_OBJ_EXT ":libodbc" SHARED_OBJ_EXT ".1";
#endif
#endif

#ifdef SA_UNICODE
#define API_FN_SUFFIX	"W"
#else
#define API_FN_SUFFIX	"A"
#endif

//////////////////////////////////////////////////////////////////////
// odbcConnectionHandles Class
//////////////////////////////////////////////////////////////////////
odbcConnectionHandles::odbcConnectionHandles()
{
	m_hdbc = NULL;
}

//////////////////////////////////////////////////////////////////////
// odbcCommandHandles Class
//////////////////////////////////////////////////////////////////////
odbcCommandHandles::odbcCommandHandles()
{
	m_hstmt = NULL;
}

//////////////////////////////////////////////////////////////////////
// odbcAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void odbcAPI::LoadAPI()
{
	this->SQLAllocConnect = (SQLAllocConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocConnect");			SALibraryFuncionAssert(this->SQLAllocConnect != NULL, _TSA("SQLAllocConnect"));
	this->SQLAllocEnv = (SQLAllocEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocEnv");					SALibraryFuncionAssert(this->SQLAllocEnv != NULL, _TSA("SQLAllocEnv"));
	this->SQLAllocHandle = (SQLAllocHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocHandle");				SALibraryFuncionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLAllocStmt = (SQLAllocStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocStmt");					SALibraryFuncionAssert(this->SQLAllocStmt != NULL, _TSA("SQLAllocStmt"));
	this->SQLBindCol = (SQLBindCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindCol");						SALibraryFuncionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)SALoadLibraryFunction(m_hLibrary, "SQLBindParameter");			SALibraryFuncionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnect = (SQLBrowseConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLBrowseConnect" API_FN_SUFFIX);
	this->SQLBulkOperations = (SQLBulkOperations_t)SALoadLibraryFunction(m_hLibrary, "SQLBulkOperations");
	this->SQLCancel = (SQLCancel_t)SALoadLibraryFunction(m_hLibrary, "SQLCancel");						SALibraryFuncionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)SALoadLibraryFunction(m_hLibrary, "SQLCloseCursor");				SALibraryFuncionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttribute = (SQLColAttribute_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttribute" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLColAttribute != NULL, _TSA("SQLColAttribute"));
	this->SQLColAttributes = (SQLColAttributes_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttributes" API_FN_SUFFIX);
	this->SQLColumnPrivileges = (SQLColumnPrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnPrivileges" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColumnPrivileges != NULL, _TSA("SQLColumnPrivileges"));
	this->SQLColumns = (SQLColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLColumns" API_FN_SUFFIX);						SALibraryFuncionAssert(this->SQLColumns != NULL, _TSA("SQLColumns"));
	this->SQLConnect = (SQLConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLConnect" API_FN_SUFFIX);						SALibraryFuncionAssert(this->SQLConnect != NULL, _TSA("SQLConnect"));
	this->SQLCopyDesc = (SQLCopyDesc_t)SALoadLibraryFunction(m_hLibrary, "SQLCopyDesc");					SALibraryFuncionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDataSources = (SQLDataSources_t)SALoadLibraryFunction(m_hLibrary, "SQLDataSources" API_FN_SUFFIX);
	this->SQLDescribeCol = (SQLDescribeCol_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeCol" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLDescribeCol != NULL, _TSA("SQLDescribeCol"));
	this->SQLDescribeParam = (SQLDescribeParam_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeParam");
	this->SQLDisconnect = (SQLDisconnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDisconnect");				SALibraryFuncionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnect = (SQLDriverConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDriverConnect" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLDriverConnect != NULL, _TSA("SQLDriverConnect"));
	this->SQLDrivers = (SQLDrivers_t)SALoadLibraryFunction(m_hLibrary, "SQLDrivers" API_FN_SUFFIX);
	this->SQLEndTran = (SQLEndTran_t)SALoadLibraryFunction(m_hLibrary, "SQLEndTran");						SALibraryFuncionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLError = (SQLError_t)SALoadLibraryFunction(m_hLibrary, "SQLError" API_FN_SUFFIX);							SALibraryFuncionAssert(this->SQLError != NULL, _TSA("SQLError"));
	this->SQLExecDirect = (SQLExecDirect_t)SALoadLibraryFunction(m_hLibrary, "SQLExecDirect" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLExecDirect != NULL, _TSA("SQLExecDirect"));
	this->SQLExecute = (SQLExecute_t)SALoadLibraryFunction(m_hLibrary, "SQLExecute");						SALibraryFuncionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedFetch");			SALibraryFuncionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLFetch");							SALibraryFuncionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)SALoadLibraryFunction(m_hLibrary, "SQLFetchScroll");				SALibraryFuncionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeys = (SQLForeignKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLForeignKeys" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLForeignKeys != NULL, _TSA("SQLForeignKeys"));
	this->SQLFreeConnect = (SQLFreeConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeConnect");				SALibraryFuncionAssert(this->SQLFreeConnect != NULL, _TSA("SQLFreeConnect"));
	this->SQLFreeEnv = (SQLFreeEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeEnv");						SALibraryFuncionAssert(this->SQLFreeEnv != NULL, _TSA("SQLFreeEnv"));
	this->SQLFreeHandle = (SQLFreeHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeHandle");				SALibraryFuncionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeStmt");					SALibraryFuncionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttr = (SQLGetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectAttr" API_FN_SUFFIX);		SALibraryFuncionAssert(this->SQLGetConnectAttr != NULL, _TSA("SQLGetConnectAttr"));
	this->SQLGetConnectOption = (SQLGetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectOption" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetConnectOption != NULL, _TSA("SQLGetConnectOption"));
	this->SQLGetCursorName = (SQLGetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLGetCursorName" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLGetCursorName != NULL, _TSA("SQLGetCursorName"));
	this->SQLGetData = (SQLGetData_t)SALoadLibraryFunction(m_hLibrary, "SQLGetData");						SALibraryFuncionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescField = (SQLGetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescField" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLGetDescField != NULL, _TSA("SQLGetDescField"));
	this->SQLGetDescRec = (SQLGetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescRec" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLGetDescRec != NULL, _TSA("SQLGetDescRec"));
	this->SQLGetDiagField = (SQLGetDiagField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagField" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLGetDiagField != NULL, _TSA("SQLGetDiagField"));
	this->SQLGetDiagRec = (SQLGetDiagRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagRec" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLGetDiagRec != NULL, _TSA("SQLGetDiagRec"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetEnvAttr");				SALibraryFuncionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)SALoadLibraryFunction(m_hLibrary, "SQLGetFunctions");			SALibraryFuncionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfo = (SQLGetInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetInfo" API_FN_SUFFIX);						SALibraryFuncionAssert(this->SQLGetInfo != NULL, _TSA("SQLGetInfo"));
	this->SQLGetStmtAttr = (SQLGetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtAttr" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLGetStmtAttr != NULL, _TSA("SQLGetStmtAttr"));
	this->SQLGetStmtOption = (SQLGetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtOption");			SALibraryFuncionAssert(this->SQLGetStmtOption != NULL, _TSA("SQLGetStmtOption"));
	this->SQLGetTypeInfo = (SQLGetTypeInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetTypeInfo");				SALibraryFuncionAssert(this->SQLGetTypeInfo != NULL, _TSA("SQLGetTypeInfo"));
	this->SQLMoreResults = (SQLMoreResults_t)SALoadLibraryFunction(m_hLibrary, "SQLMoreResults");				SALibraryFuncionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSql = (SQLNativeSql_t)SALoadLibraryFunction(m_hLibrary, "SQLNativeSql" API_FN_SUFFIX);					SALibraryFuncionAssert(this->SQLNativeSql != NULL, _TSA("SQLNativeSql"));
	this->SQLNumParams = (SQLNumParams_t)SALoadLibraryFunction(m_hLibrary, "SQLNumParams");					SALibraryFuncionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)SALoadLibraryFunction(m_hLibrary, "SQLNumResultCols");			SALibraryFuncionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)SALoadLibraryFunction(m_hLibrary, "SQLParamData");					SALibraryFuncionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLParamOptions");			SALibraryFuncionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepare = (SQLPrepare_t)SALoadLibraryFunction(m_hLibrary, "SQLPrepare" API_FN_SUFFIX);						SALibraryFuncionAssert(this->SQLPrepare != NULL, _TSA("SQLPrepare"));
	this->SQLPrimaryKeys = (SQLPrimaryKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLPrimaryKeys" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLPrimaryKeys != NULL, _TSA("SQLPrimaryKeys"));
	this->SQLProcedureColumns = (SQLProcedureColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedureColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLProcedureColumns != NULL, _TSA("SQLProcedureColumns"));
	this->SQLProcedures = (SQLProcedures_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedures" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLProcedures != NULL, _TSA("SQLProcedures"));
	this->SQLPutData = (SQLPutData_t)SALoadLibraryFunction(m_hLibrary, "SQLPutData");						SALibraryFuncionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)SALoadLibraryFunction(m_hLibrary, "SQLRowCount");					SALibraryFuncionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttr = (SQLSetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectAttr" API_FN_SUFFIX);		SALibraryFuncionAssert(this->SQLSetConnectAttr != NULL, _TSA("SQLSetConnectAttr"));
	this->SQLSetConnectOption = (SQLSetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectOption" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetConnectOption != NULL, _TSA("SQLSetConnectOption"));
	this->SQLSetCursorName = (SQLSetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLSetCursorName" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLSetCursorName != NULL, _TSA("SQLSetCursorName"));
	this->SQLSetDescField = (SQLSetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescField" API_FN_SUFFIX);			SALibraryFuncionAssert(this->SQLSetDescField != NULL, _TSA("SQLSetDescField"));
	this->SQLSetDescRec = (SQLSetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescRec");				SALibraryFuncionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetEnvAttr");				SALibraryFuncionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetParam = (SQLSetParam_t)SALoadLibraryFunction(m_hLibrary, "SQLSetParam");					SALibraryFuncionAssert(this->SQLSetParam != NULL, _TSA("SQLSetParam"));
	this->SQLSetPos = (SQLSetPos_t)SALoadLibraryFunction(m_hLibrary, "SQLSetPos");						SALibraryFuncionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetScrollOptions = (SQLSetScrollOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLSetScrollOptions");	SALibraryFuncionAssert(this->SQLSetScrollOptions != NULL, _TSA("SQLSetScrollOptions"));
	this->SQLSetStmtAttr = (SQLSetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtAttr" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLSetStmtAttr != NULL, _TSA("SQLSetStmtAttr"));
	this->SQLSetStmtOption = (SQLSetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtOption");			SALibraryFuncionAssert(this->SQLSetStmtOption != NULL, _TSA("SQLSetStmtOption"));
	this->SQLSpecialColumns = (SQLSpecialColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLSpecialColumns" API_FN_SUFFIX);		SALibraryFuncionAssert(this->SQLSpecialColumns != NULL, _TSA("SQLSpecialColumns"));
	this->SQLStatistics = (SQLStatistics_t)SALoadLibraryFunction(m_hLibrary, "SQLStatistics" API_FN_SUFFIX);				SALibraryFuncionAssert(this->SQLStatistics != NULL, _TSA("SQLStatistics"));
	this->SQLTablePrivileges = (SQLTablePrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLTablePrivileges" API_FN_SUFFIX);		SALibraryFuncionAssert(this->SQLTablePrivileges != NULL, _TSA("SQLTablePrivileges"));
	this->SQLTables = (SQLTables_t)SALoadLibraryFunction(m_hLibrary, "SQLTables" API_FN_SUFFIX);						SALibraryFuncionAssert(this->SQLTables != NULL, _TSA("SQLTables"));
	this->SQLTransact = (SQLTransact_t)SALoadLibraryFunction(m_hLibrary, "SQLTransact");					SALibraryFuncionAssert(this->SQLTransact != NULL, _TSA("SQLTransact"));
}

/*virtual */
void odbcAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("ODBC.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sODBCDLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINODWS
		long nVersion;
		try
		{
			nVersion = ::SAGetFileVersionFromString(sLibName);

			if (HIWORD(nVersion) >= 3)
			{
				m_nDLLVersionLoaded = nVersion;
			}
			else
				throw SAException(SA_Library_Error, SA_Library_Error_ClienVersionOld, -1, IDS_CLIENT_VERSION_OLD, HIWORD(nVersion), LOWORD(nVersion));
		}
		catch (SAException &)
		{
			// clean up
			::FreeLibrary((HMODULE)m_hLibrary);
			m_hLibrary = NULL;
			throw;
		}
#else
		m_nDLLVersionLoaded = 0l;
#endif

		LoadAPI();

	}

	if (!m_henv)
		InitEnv(pOptions);
}

/*virtual */
void odbcAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_henv)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		// SegFault on Linux
#ifdef SQLAPI_WINDOWS
		SAFreeLibrary(m_hLibrary);
#endif
		m_hLibrary = NULL;
	}
}

odbcAPI::odbcAPI()
{
	m_hLibrary = NULL;
	m_henv = SQL_NULL_HENV;

	ResetAPI();
}

/*virtual */
long odbcAPI::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

#define SA_ODBC_MAX_MESSAGE_LENGTH	4096

void odbcAPI::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	Check(SAString(), return_code, HandleType, Handle);
}

void odbcAPI::Check(
	const SAString& sCommandText,
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	if (return_code == SQL_SUCCESS)
		return;
	if (return_code == SQL_SUCCESS_WITH_INFO)
		return;

	SQLTCHAR Sqlstate[5 + 1];
	SQLINTEGER NativeError = SQLINTEGER(0), NativeError2;
	SQLTCHAR szMsg[SA_ODBC_MAX_MESSAGE_LENGTH + 1];
	SAString sMsg;
	SQLSMALLINT TextLength;

	SQLSMALLINT i = SQLSMALLINT(1);
	SQLRETURN rc;
	SAException* pNested = NULL;

	do
	{
		// Zero fill the string buffers - some drivers doesn't null terminate this strings
		memset(Sqlstate, 0, sizeof(Sqlstate));
		memset(szMsg, 0, sizeof(szMsg));

		rc = this->SQLGetDiagRec(HandleType, Handle,
			i++, Sqlstate, &NativeError2,
			szMsg, SA_ODBC_MAX_MESSAGE_LENGTH, &TextLength);

		if (SQL_SUCCESS == rc || SQL_SUCCESS_WITH_INFO == rc)
		{
			if (sMsg.GetLength() > 0)
				pNested = new SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMsg);

			NativeError = NativeError2;

#if defined(SA_UNICODE) && (SA_ODBC_SQL_WCHART_CONVERT <= 0)
			SAString s; s.SetUTF16Chars(Sqlstate);
			sMsg += s;
#else
			sMsg += Sqlstate;
#endif
			sMsg += _TSA(" ");
#if defined(SA_UNICODE) && (SA_ODBC_SQL_WCHART_CONVERT <= 0)
			s.SetUTF16Chars(szMsg);
			sMsg += s;
#else
			sMsg += szMsg;
#endif
		}
	} while (SQL_SUCCESS == rc);


	if (SQL_SUCCESS != rc &&
		SQL_SUCCESS_WITH_INFO != rc &&
		SQL_NO_DATA != rc)
	{
		// iODBC can return SQL_ERROR after all errors was fetched successfully
		if (!sMsg.IsEmpty())
			sMsg += _TSA("\n");
		if (!NativeError)
			NativeError = return_code;
		sMsg += _TSA("rc != SQL_SUCCESS");
	}

	throw SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMsg);
}

void odbcAPI::ResetAPI()
{
	m_nDLLVersionLoaded = 0l;

	this->SQLAllocConnect = NULL;		// 1.0
	this->SQLAllocEnv = NULL;			// 1.0
	this->SQLAllocHandle = NULL;		// 3.0
	this->SQLAllocStmt = NULL;			// 1.0
	this->SQLBindCol = NULL;			// 1.0
	this->SQLBindParameter = NULL;		// 2.0
	this->SQLBrowseConnect = NULL;		// 1.0
	this->SQLBulkOperations = NULL;		// 3.0
	this->SQLCancel = NULL;				// 1.0
	this->SQLCloseCursor = NULL;		// 3.0
	this->SQLColAttribute = NULL;		// 3,0
	this->SQLColAttributes = NULL;		// 1.0
	this->SQLColumnPrivileges = NULL;	// 1.0
	this->SQLColumns = NULL;			// 1.0
	this->SQLConnect = NULL;			// 1.0
	this->SQLCopyDesc = NULL;			// 3.0
	this->SQLDataSources = NULL;		// 1.0
	this->SQLDescribeCol = NULL;		// 1.0
	this->SQLDescribeParam = NULL;		// 1.0
	this->SQLDisconnect = NULL;			// 1.0
	this->SQLDriverConnect = NULL;		// 1.0
	this->SQLDrivers = NULL;			// 2.0
	this->SQLEndTran = NULL;			// 3.0
	this->SQLError = NULL;				// 1.0
	this->SQLExecDirect = NULL;			// 1.0
	this->SQLExecute = NULL;			// 1.0
	this->SQLExtendedFetch = NULL;		// 1.0
	this->SQLFetch = NULL;				// 1.0
	this->SQLFetchScroll = NULL;		// 1.0
	this->SQLForeignKeys = NULL;		// 1.0
	this->SQLFreeConnect = NULL;		// 1.0
	this->SQLFreeEnv = NULL;			// 1.0
	this->SQLFreeHandle = NULL;			// 3.0
	this->SQLFreeStmt = NULL;			// 1.0
	this->SQLGetConnectAttr = NULL;		// 3.0
	this->SQLGetConnectOption = NULL;	// 1.0
	this->SQLGetCursorName = NULL;		// 1.0
	this->SQLGetData = NULL;			// 1.0
	this->SQLGetDescField = NULL;		// 3.0
	this->SQLGetDescRec = NULL;			// 3.0
	this->SQLGetDiagField = NULL;		// 3.0
	this->SQLGetDiagRec = NULL;			// 3.0
	this->SQLGetEnvAttr = NULL;			// 3.0
	this->SQLGetFunctions = NULL;		// 1.0
	this->SQLGetInfo = NULL;			// 1.0
	this->SQLGetStmtAttr = NULL;		// 3.0
	this->SQLGetStmtOption = NULL;		// 1.0
	this->SQLGetTypeInfo = NULL;		// 1.0
	this->SQLMoreResults = NULL;		// 1.0
	this->SQLNativeSql = NULL;			// 1.0
	this->SQLNumParams = NULL;			// 1.0
	this->SQLNumResultCols = NULL;		// 1.0
	this->SQLParamData = NULL;			// 1.0
	this->SQLParamOptions = NULL;		// 1.0
	this->SQLPrepare = NULL;			// 1.0
	this->SQLPrimaryKeys = NULL;		// 1.0
	this->SQLProcedureColumns = NULL;	// 1.0
	this->SQLProcedures = NULL;			// 1.0
	this->SQLPutData = NULL;			// 1.0
	this->SQLRowCount = NULL;			// 1.0
	this->SQLSetConnectAttr = NULL;		// 3.0
	this->SQLSetConnectOption = NULL;	// 1.0
	this->SQLSetCursorName = NULL;		// 1.0
	this->SQLSetDescField = NULL;		// 3.0
	this->SQLSetDescRec = NULL;			// 3.0
	this->SQLSetEnvAttr = NULL;			// 3.0
	this->SQLSetParam = NULL;			// 1.0
	this->SQLSetPos = NULL;				// 1.0
	this->SQLSetScrollOptions = NULL;	// 1.0
	this->SQLSetStmtAttr = NULL;		// 3.0
	this->SQLSetStmtOption = NULL;		// 1.0
	this->SQLSpecialColumns = NULL;		// 1.0
	this->SQLStatistics = NULL;			// 1.0
	this->SQLTablePrivileges = NULL;	// 1.0
	this->SQLTables = NULL;				// 1.0
	this->SQLTransact = NULL;			// 1.0
}

void odbcAPI::InitEnv(const SAOptions* pOptions)
{
	// check if connection pooling is requested
	// connection pooling must be enabled in the environment 
	// before any handles are allocated
	const struct
	{
		const SAChar* SQL_CP_Name;
		SQLULEN SQL_CP_Attr;
	} SQL_CP_Enable[] =
	{
		{ _TSA("SQL_CP_OFF"), SQL_CP_OFF },
		{ _TSA("SQL_CP_ONE_PER_DRIVER"), SQL_CP_ONE_PER_DRIVER },
		{ _TSA("SQL_CP_ONE_PER_HENV"), SQL_CP_ONE_PER_HENV }
	};

	SAString sEnable = pOptions->Option(_TSA("SQL_ATTR_CONNECTION_POOLING"));
	if (!sEnable.IsEmpty())
	{
		for (unsigned int iEnable = 0; iEnable < sizeof(SQL_CP_Enable) / sizeof(SQL_CP_Enable[0]); ++iEnable)
			if (sEnable.CompareNoCase(SQL_CP_Enable[iEnable].SQL_CP_Name) == 0)
			{
				SQLRETURN ret = this->SQLSetEnvAttr(
					SQL_NULL_HANDLE,
					SQL_ATTR_CONNECTION_POOLING,
					SQLPOINTER(SQL_CP_Enable[iEnable].SQL_CP_Attr), SQL_IS_INTEGER);
				if (ret != SQL_SUCCESS && ret != SQL_SUCCESS_WITH_INFO)
					throw SAException(
						SA_DBMS_API_Error,
						ret, -1,
						_TSA("SQLSetEnvAttr(SQL_ATTR_CONNECTION_POOLING) != SQL_SUCCESS"));
				break;
			}
	}


	assert(!m_henv);

	Check(this->SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_henv),
		SQL_HANDLE_ENV, m_henv);

	assert(m_henv);

	try
	{
		// 3.0 level?
		SAString sVersion = pOptions->Option(_TSA("SQL_ATTR_ODBC_VERSION"));
		Check(this->SQLSetEnvAttr(m_henv,
			SQL_ATTR_ODBC_VERSION,
			0 == sVersion.CompareNoCase(_TSA("SQL_OV_ODBC2")) ?
			SQLPOINTER(SQL_OV_ODBC2) : SQLPOINTER(SQL_OV_ODBC3), 0),
			SQL_HANDLE_ENV, m_henv);

		// if connection pooling has been requested set the matching condition
		const struct
		{
			const SAChar* SQL_CP_Name;
			SQLULEN SQL_CP_Attr;
		} SQL_CP_Match[] =
		{
			{ _TSA("SQL_CP_STRICT_MATCH"), SQL_CP_STRICT_MATCH },
			{ _TSA("SQL_CP_RELAXED_MATCH"), SQL_CP_RELAXED_MATCH }
		};
		SAString sMatch = pOptions->Option(_TSA("SQL_ATTR_CP_MATCH"));
		if (!sMatch.IsEmpty())
		{
			for (unsigned int iMatch = 0; iMatch < sizeof(SQL_CP_Match) / sizeof(SQL_CP_Match[0]); ++iMatch)
				if (sMatch.CompareNoCase(SQL_CP_Match[iMatch].SQL_CP_Name) == 0)
				{
					Check(this->SQLSetEnvAttr(
						m_henv,
						SQL_ATTR_CP_MATCH,
						SQLPOINTER(SQL_CP_Match[iMatch].SQL_CP_Attr),
						SQL_IS_INTEGER), SQL_HANDLE_ENV, m_henv);
					break;
				}
		}
	}
	catch (SAException&)	// clean up
	{
		if (m_henv)
		{
			this->SQLFreeHandle(SQL_HANDLE_ENV, m_henv);
			m_henv = SQL_NULL_HENV;
		}

		throw;
	}
}

void odbcAPI::UnInitEnv()
{
	assert(m_henv);

	Check(this->SQLFreeHandle(SQL_HANDLE_ENV, m_henv),
		SQL_HANDLE_ENV, m_henv);

	m_henv = SQL_NULL_HENV;
}

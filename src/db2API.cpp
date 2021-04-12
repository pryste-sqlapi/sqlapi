// db2API.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <db2API.h>

#ifdef SQLAPI_WINDOWS
#if defined(SA_64BIT)
#ifdef ODBC64
#define DB2_SHARED_LIBRARY_NAME	_TSA("db2clio.dll")
#else
#define DB2_SHARED_LIBRARY_NAME	_TSA("db2cli64.dll")
#endif
#else
#define DB2_SHARED_LIBRARY_NAME	_TSA("db2cli.dll")
#endif

static const SAChar *g_sDB2DLLNames = DB2_SHARED_LIBRARY_NAME;
#else
#ifdef ODBC64
#define DB2LIB_NAME "libdb2o"
#else
#define DB2LIB_NAME "libdb2"
#endif

#if defined(SQLAPI_AIX)
#ifdef SA_64BIT
static const char* g_sDB2DLLNames = DB2LIB_NAME SHARED_OBJ_EXT;
#else
static const char* g_sDB2DLLNames = "libdb2ar.so:libdb2ar" SHARED_OBJ_EXT ":" DB2LIB_NAME ".so:" DB2LIB_NAME SHARED_OBJ_EXT;
#endif
#else
static const char* g_sDB2DLLNames = DB2LIB_NAME SHARED_OBJ_EXT;
#endif
#endif

#ifdef SA_UNICODE
#define API_FN_SUFFIX	"W"
#else
#define API_FN_SUFFIX	""
#endif

//////////////////////////////////////////////////////////////////////
// db2ConnectionHandles Class
//////////////////////////////////////////////////////////////////////
db2ConnectionHandles::db2ConnectionHandles()
{
	m_hdbc = SQL_NULL_HDBC;
}

//////////////////////////////////////////////////////////////////////
// db2CommandHandles Class
//////////////////////////////////////////////////////////////////////
db2CommandHandles::db2CommandHandles()
{
	m_hstmt = SQL_NULL_HSTMT;
}

//////////////////////////////////////////////////////////////////////
// db2API Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void db2API::LoadAPI()
{
	this->SQLAllocConnect = (SQLAllocConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocConnect");	SALibraryFunctionAssert(this->SQLAllocConnect != NULL, _TSA("SQLAllocConnect"));
	this->SQLAllocEnv = (SQLAllocEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocEnv");	SALibraryFunctionAssert(this->SQLAllocEnv != NULL, _TSA("SQLAllocEnv"));
	this->SQLAllocHandle = (SQLAllocHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocHandle");	SALibraryFunctionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLAllocStmt = (SQLAllocStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocStmt");	SALibraryFunctionAssert(this->SQLAllocStmt != NULL, _TSA("SQLAllocStmt"));
	this->SQLBindCol = (SQLBindCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindCol");	SALibraryFunctionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindFileToCol = (SQLBindFileToCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindFileToCol");	SALibraryFunctionAssert(this->SQLBindFileToCol != NULL, _TSA("SQLBindFileToCol"));
	this->SQLBindFileToParam = (SQLBindFileToParam_t)SALoadLibraryFunction(m_hLibrary, "SQLBindFileToParam");	SALibraryFunctionAssert(this->SQLBindFileToParam != NULL, _TSA("SQLBindFileToParam"));
	this->SQLBindParameter = (SQLBindParameter_t)SALoadLibraryFunction(m_hLibrary, "SQLBindParameter");	SALibraryFunctionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnect = (SQLBrowseConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLBrowseConnect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLBrowseConnect != NULL, _TSA("SQLBrowseConnect"));
	this->SQLBulkOperations = (SQLBulkOperations_t)SALoadLibraryFunction(m_hLibrary, "SQLBulkOperations");	SALibraryFunctionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel = (SQLCancel_t)SALoadLibraryFunction(m_hLibrary, "SQLCancel");	SALibraryFunctionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)SALoadLibraryFunction(m_hLibrary, "SQLCloseCursor");	SALibraryFunctionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttribute = (SQLColAttribute_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttribute" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLColAttribute != NULL, _TSA("SQLColAttribute"));
	this->SQLColAttributes = (SQLColAttributes_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttributes" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLColAttributes != NULL, _TSA("SQLColAttributes"));
	this->SQLColumnPrivileges = (SQLColumnPrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnPrivileges" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLColumnPrivileges != NULL, _TSA("SQLColumnPrivileges"));
	this->SQLColumns = (SQLColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLColumns" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLColumns != NULL, _TSA("SQLColumns"));
	this->SQLConnect = (SQLConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLConnect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLConnect != NULL, _TSA("SQLConnect"));
	this->SQLCopyDesc = (SQLCopyDesc_t)SALoadLibraryFunction(m_hLibrary, "SQLCopyDesc");	SALibraryFunctionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDataSources = (SQLDataSources_t)SALoadLibraryFunction(m_hLibrary, "SQLDataSources" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLDataSources != NULL, _TSA("SQLDataSources"));
	this->SQLDescribeCol = (SQLDescribeCol_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeCol" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLDescribeCol != NULL, _TSA("SQLDescribeCol"));
	this->SQLDescribeParam = (SQLDescribeParam_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeParam");	SALibraryFunctionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect = (SQLDisconnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDisconnect");	SALibraryFunctionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnect = (SQLDriverConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDriverConnect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLDriverConnect != NULL, _TSA("SQLDriverConnect"));
	this->SQLEndTran = (SQLEndTran_t)SALoadLibraryFunction(m_hLibrary, "SQLEndTran");	SALibraryFunctionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLError = (SQLError_t)SALoadLibraryFunction(m_hLibrary, "SQLError" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLError != NULL, _TSA("SQLError"));
	this->SQLExecDirect = (SQLExecDirect_t)SALoadLibraryFunction(m_hLibrary, "SQLExecDirect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLExecDirect != NULL, _TSA("SQLExecDirect"));
	this->SQLExecute = (SQLExecute_t)SALoadLibraryFunction(m_hLibrary, "SQLExecute");	SALibraryFunctionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedBind = (SQLExtendedBind_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedBind");	SALibraryFunctionAssert(this->SQLExtendedBind != NULL, _TSA("SQLExtendedBind"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedFetch");	SALibraryFunctionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLExtendedPrepare = (SQLExtendedPrepare_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedPrepare" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLExtendedPrepare != NULL, _TSA("SQLExtendedPrepare"));
	this->SQLFetch = (SQLFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLFetch");	SALibraryFunctionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)SALoadLibraryFunction(m_hLibrary, "SQLFetchScroll");	SALibraryFunctionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeys = (SQLForeignKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLForeignKeys" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLForeignKeys != NULL, _TSA("SQLForeignKeys"));
	this->SQLFreeConnect = (SQLFreeConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeConnect");	SALibraryFunctionAssert(this->SQLFreeConnect != NULL, _TSA("SQLFreeConnect"));
	this->SQLFreeEnv = (SQLFreeEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeEnv");	SALibraryFunctionAssert(this->SQLFreeEnv != NULL, _TSA("SQLFreeEnv"));
	this->SQLFreeHandle = (SQLFreeHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeHandle");	SALibraryFunctionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeStmt");	SALibraryFunctionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttr = (SQLGetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetConnectAttr != NULL, _TSA("SQLGetConnectAttr"));
	this->SQLGetConnectOption = (SQLGetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectOption" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetConnectOption != NULL, _TSA("SQLGetConnectOption"));
	this->SQLGetCursorName = (SQLGetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLGetCursorName" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetCursorName != NULL, _TSA("SQLGetCursorName"));
	this->SQLGetData = (SQLGetData_t)SALoadLibraryFunction(m_hLibrary, "SQLGetData");	SALibraryFunctionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescField = (SQLGetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescField" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetDescField != NULL, _TSA("SQLGetDescField"));
	this->SQLGetDescRec = (SQLGetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescRec" API_FN_SUFFIX); // SALibraryFunctionAssert(this->SQLGetDescRec != NULL, _TSA("SQLGetDescRec"));
	this->SQLGetDiagField = (SQLGetDiagField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagField" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetDiagField != NULL, _TSA("SQLGetDiagField"));
	this->SQLGetDiagRec = (SQLGetDiagRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagRec" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetDiagRec != NULL, _TSA("SQLGetDiagRec"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetEnvAttr");	SALibraryFunctionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)SALoadLibraryFunction(m_hLibrary, "SQLGetFunctions");	SALibraryFunctionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfo = (SQLGetInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetInfo" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetInfo != NULL, _TSA("SQLGetInfo"));
	this->SQLGetLength = (SQLGetLength_t)SALoadLibraryFunction(m_hLibrary, "SQLGetLength");	SALibraryFunctionAssert(this->SQLGetLength != NULL, _TSA("SQLGetLength"));
	this->SQLGetPosition = (SQLGetPosition_t)SALoadLibraryFunction(m_hLibrary, "SQLGetPosition");	SALibraryFunctionAssert(this->SQLGetPosition != NULL, _TSA("SQLGetPosition"));
	this->SQLGetSQLCA = (SQLGetSQLCA_t)SALoadLibraryFunction(m_hLibrary, "SQLGetSQLCA");	SALibraryFunctionAssert(this->SQLGetSQLCA != NULL, _TSA("SQLGetSQLCA"));
	this->SQLGetStmtAttr = (SQLGetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetStmtAttr != NULL, _TSA("SQLGetStmtAttr"));
	this->SQLGetStmtOption = (SQLGetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtOption");	SALibraryFunctionAssert(this->SQLGetStmtOption != NULL, _TSA("SQLGetStmtOption"));
	this->SQLGetSubString = (SQLGetSubString_t)SALoadLibraryFunction(m_hLibrary, "SQLGetSubString");	SALibraryFunctionAssert(this->SQLGetSubString != NULL, _TSA("SQLGetSubString"));
	this->SQLGetTypeInfo = (SQLGetTypeInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetTypeInfo");	SALibraryFunctionAssert(this->SQLGetTypeInfo != NULL, _TSA("SQLGetTypeInfo"));
	this->SQLMoreResults = (SQLMoreResults_t)SALoadLibraryFunction(m_hLibrary, "SQLMoreResults");	SALibraryFunctionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSql = (SQLNativeSql_t)SALoadLibraryFunction(m_hLibrary, "SQLNativeSql" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLNativeSql != NULL, _TSA("SQLNativeSql"));
	this->SQLNumParams = (SQLNumParams_t)SALoadLibraryFunction(m_hLibrary, "SQLNumParams");	SALibraryFunctionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)SALoadLibraryFunction(m_hLibrary, "SQLNumResultCols");	SALibraryFunctionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)SALoadLibraryFunction(m_hLibrary, "SQLParamData");	SALibraryFunctionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLParamOptions");	SALibraryFunctionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepare = (SQLPrepare_t)SALoadLibraryFunction(m_hLibrary, "SQLPrepare" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLPrepare != NULL, _TSA("SQLPrepare"));
	this->SQLPrimaryKeys = (SQLPrimaryKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLPrimaryKeys" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLPrimaryKeys != NULL, _TSA("SQLPrimaryKeys"));
	this->SQLProcedureColumns = (SQLProcedureColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedureColumns" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLProcedureColumns != NULL, _TSA("SQLProcedureColumns"));
	this->SQLProcedures = (SQLProcedures_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedures" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLProcedures != NULL, _TSA("SQLProcedures"));
	this->SQLPutData = (SQLPutData_t)SALoadLibraryFunction(m_hLibrary, "SQLPutData");	SALibraryFunctionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)SALoadLibraryFunction(m_hLibrary, "SQLRowCount");	SALibraryFunctionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetColAttributes = (SQLSetColAttributes_t)SALoadLibraryFunction(m_hLibrary, "SQLSetColAttributes");	SALibraryFunctionAssert(this->SQLSetColAttributes != NULL, _TSA("SQLSetColAttributes"));
	this->SQLSetConnectAttr = (SQLSetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetConnectAttr != NULL, _TSA("SQLSetConnectAttr"));
	this->SQLSetConnection = (SQLSetConnection_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnection");	SALibraryFunctionAssert(this->SQLSetConnection != NULL, _TSA("SQLSetConnection"));
	this->SQLSetConnectOption = (SQLSetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectOption" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetConnectOption != NULL, _TSA("SQLSetConnectOption"));
	this->SQLSetCursorName = (SQLSetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLSetCursorName" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetCursorName != NULL, _TSA("SQLSetCursorName"));
	this->SQLSetDescField = (SQLSetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescField" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetDescField != NULL, _TSA("SQLSetDescField"));
	this->SQLSetDescRec = (SQLSetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescRec");	SALibraryFunctionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetEnvAttr");	SALibraryFunctionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetParam = (SQLSetParam_t)SALoadLibraryFunction(m_hLibrary, "SQLSetParam");	SALibraryFunctionAssert(this->SQLSetParam != NULL, _TSA("SQLSetParam"));
	this->SQLSetPos = (SQLSetPos_t)SALoadLibraryFunction(m_hLibrary, "SQLSetPos");	SALibraryFunctionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetStmtAttr = (SQLSetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetStmtAttr != NULL, _TSA("SQLSetStmtAttr"));
	this->SQLSetStmtOption = (SQLSetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtOption");	SALibraryFunctionAssert(this->SQLSetStmtOption != NULL, _TSA("SQLSetStmtOption"));
	this->SQLSpecialColumns = (SQLSpecialColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLSpecialColumns" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSpecialColumns != NULL, _TSA("SQLSpecialColumns"));
	this->SQLStatistics = (SQLStatistics_t)SALoadLibraryFunction(m_hLibrary, "SQLStatistics" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLStatistics != NULL, _TSA("SQLStatistics"));
	this->SQLTablePrivileges = (SQLTablePrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLTablePrivileges" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLTablePrivileges != NULL, _TSA("SQLTablePrivileges"));
	this->SQLTables = (SQLTables_t)SALoadLibraryFunction(m_hLibrary, "SQLTables" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLTables != NULL, _TSA("SQLTables"));
	this->SQLTransact = (SQLTransact_t)SALoadLibraryFunction(m_hLibrary, "SQLTransact");	SALibraryFunctionAssert(this->SQLTransact != NULL, _TSA("SQLTransact"));
}

/*virtual */
void db2API::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		// load DB2 API library
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("DB2CLI.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sDB2DLLNames;

			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINDOWS
			long nVersion;
			try
			{
				nVersion = ::SAGetFileVersionFromString(sLibName);

				if (HIWORD(nVersion) >= 3)
					m_nDLLVersionLoaded = nVersion;
				else
					throw SAException(SA_Library_Error, SA_Library_Error_ClientVersionOld, -1, IDS_CLIENT_VERSION_OLD, HIWORD(nVersion), LOWORD(nVersion));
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
	}

	if (!m_hevn)
		InitEnv();
}

/*virtual */
void db2API::UnInitializeClient(const SAPI *pSAPI, const SAOptions*/* pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_hevn)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

db2API::db2API()
{
	m_hLibrary = NULL;
	m_hevn = SQL_NULL_HENV;

	ResetAPI();
}

/*virtual */
long db2API::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

#define SA_ODBC_MAX_MESSAGE_LENGTH	4096

void db2API::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	Check(SAString(), return_code, HandleType, Handle);
}

void db2API::Check(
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
		Sqlstate[0] = '\0';
		szMsg[0] = '\0';

		rc = this->SQLGetDiagRec(HandleType, Handle,
			i++, Sqlstate, &NativeError2,
			szMsg, SA_ODBC_MAX_MESSAGE_LENGTH, &TextLength);

		if (SQL_SUCCESS == rc || SQL_SUCCESS_WITH_INFO == rc)
		{
			if (sMsg.GetLength() > 0)
				pNested = new SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMsg);

			NativeError = NativeError2;

#ifdef SA_UNICODE
			SAString s; s.SetUTF16Chars(Sqlstate);
			sMsg += s;
#else
			sMsg += Sqlstate;
#endif
			sMsg += _TSA(" ");
#ifdef SA_UNICODE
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
		if (!sMsg.IsEmpty())
			sMsg += _TSA("\n");
		if (!NativeError)
			NativeError = return_code;
		sMsg += _TSA("rc != SQL_SUCCESS");
	}

	throw SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMsg);
}

void db2API::ResetAPI()
{
	m_nDLLVersionLoaded = 0l;

	this->SQLAllocConnect = NULL;
	this->SQLAllocEnv = NULL;
	this->SQLAllocHandle = NULL;
	this->SQLAllocStmt = NULL;
	this->SQLBindCol = NULL;
	this->SQLBindFileToCol = NULL;
	this->SQLBindFileToParam = NULL;
	this->SQLBindParameter = NULL;
	this->SQLBrowseConnect = NULL;
	this->SQLBulkOperations = NULL;
	this->SQLCancel = NULL;
	this->SQLCloseCursor = NULL;
	this->SQLColAttribute = NULL;
	this->SQLColAttributes = NULL;
	this->SQLColumnPrivileges = NULL;
	this->SQLColumns = NULL;
	this->SQLConnect = NULL;
	this->SQLCopyDesc = NULL;
	this->SQLDataSources = NULL;
	this->SQLDescribeCol = NULL;
	this->SQLDescribeParam = NULL;
	this->SQLDisconnect = NULL;
	this->SQLDriverConnect = NULL;
	this->SQLEndTran = NULL;
	this->SQLError = NULL;
	this->SQLExecDirect = NULL;
	this->SQLExecute = NULL;
	this->SQLExtendedBind = NULL;
	this->SQLExtendedFetch = NULL;
	this->SQLExtendedPrepare = NULL;
	this->SQLFetch = NULL;
	this->SQLFetchScroll = NULL;
	this->SQLForeignKeys = NULL;
	this->SQLFreeConnect = NULL;
	this->SQLFreeEnv = NULL;
	this->SQLFreeHandle = NULL;
	this->SQLFreeStmt = NULL;
	this->SQLGetConnectAttr = NULL;
	this->SQLGetConnectOption = NULL;
	this->SQLGetCursorName = NULL;
	this->SQLGetData = NULL;
	this->SQLGetDescField = NULL;
	this->SQLGetDescRec = NULL;
	this->SQLGetDiagField = NULL;
	this->SQLGetDiagRec = NULL;
	this->SQLGetEnvAttr = NULL;
	this->SQLGetFunctions = NULL;
	this->SQLGetInfo = NULL;
	this->SQLGetLength = NULL;
	this->SQLGetPosition = NULL;
	this->SQLGetSQLCA = NULL;
	this->SQLGetStmtAttr = NULL;
	this->SQLGetStmtOption = NULL;
	this->SQLGetSubString = NULL;
	this->SQLGetTypeInfo = NULL;
	this->SQLMoreResults = NULL;
	this->SQLNativeSql = NULL;
	this->SQLNumParams = NULL;
	this->SQLNumResultCols = NULL;
	this->SQLParamData = NULL;
	this->SQLParamOptions = NULL;
	this->SQLPrepare = NULL;
	this->SQLPrimaryKeys = NULL;
	this->SQLProcedureColumns = NULL;
	this->SQLProcedures = NULL;
	this->SQLPutData = NULL;
	this->SQLRowCount = NULL;
	this->SQLSetColAttributes = NULL;
	this->SQLSetConnectAttr = NULL;
	this->SQLSetConnection = NULL;
	this->SQLSetConnectOption = NULL;
	this->SQLSetCursorName = NULL;
	this->SQLSetDescField = NULL;
	this->SQLSetDescRec = NULL;
	this->SQLSetEnvAttr = NULL;
	this->SQLSetParam = NULL;
	this->SQLSetPos = NULL;
	this->SQLSetStmtAttr = NULL;
	this->SQLSetStmtOption = NULL;
	this->SQLSpecialColumns = NULL;
	this->SQLStatistics = NULL;
	this->SQLTablePrivileges = NULL;
	this->SQLTables = NULL;
	this->SQLTransact = NULL;
}

void db2API::InitEnv()
{
	assert(!m_hevn);

	Check(this->SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hevn),
		SQL_HANDLE_ENV, m_hevn);

	assert(m_hevn);

	// Do not check result - it can fails on AIX at least
	this->SQLSetEnvAttr(m_hevn, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
}

void db2API::UnInitEnv()
{
	assert(m_hevn);

	Check(this->SQLFreeHandle(SQL_HANDLE_ENV, m_hevn),
		SQL_HANDLE_ENV, m_hevn);

	m_hevn = SQL_NULL_HENV;
}

void db2API::LoadStaticAPI()
{
#ifdef SA_STATIC_DB2
	this->SQLAllocConnect = ::SQLAllocConnect;
	this->SQLAllocEnv = ::SQLAllocEnv;
	this->SQLAllocHandle = ::SQLAllocHandle;
	this->SQLAllocStmt = ::SQLAllocStmt;
	this->SQLBindCol = ::SQLBindCol;
	this->SQLBindFileToCol = ::SQLBindFileToCol;
	this->SQLBindFileToParam = ::SQLBindFileToParam;
	this->SQLBindParameter = ::SQLBindParameter;
	this->SQLBrowseConnect =
#ifdef SA_UNICODE
		::SQLBrowseConnectW;
#else
		::SQLBrowseConnect;
#endif
	this->SQLBulkOperations = ::SQLBulkOperations;
	this->SQLCancel = ::SQLCancel;
	this->SQLCloseCursor = ::SQLCloseCursor;
	this->SQLColAttribute =
#ifdef SA_UNICODE
		::SQLColAttributeW;
#else
		::SQLColAttribute;
#endif
	this->SQLColAttributes =
#ifdef SA_UNICODE
		::SQLColAttributesW;
#else
		::SQLColAttributes;
#endif
	this->SQLColumnPrivileges =
#ifdef SA_UNICODE
		::SQLColumnPrivilegesW;
#else
		::SQLColumnPrivileges;
#endif
	this->SQLColumns =
#ifdef SA_UNICODE
		::SQLColumnsW;
#else
		::SQLColumns;
#endif
	this->SQLConnect =
#ifdef SA_UNICODE
		::SQLConnectW;
#else
		::SQLConnect;
#endif
	this->SQLCopyDesc = ::SQLCopyDesc;
	this->SQLDataSources =
#ifdef SA_UNICODE
		::SQLDataSourcesW;
#else
		::SQLDataSources;
#endif
	this->SQLDescribeCol =
#ifdef SA_UNICODE
		::SQLDescribeColW;
#else
		::SQLDescribeCol;
#endif
	this->SQLDescribeParam = ::SQLDescribeParam;
	this->SQLDisconnect = ::SQLDisconnect;
	this->SQLDriverConnect =
#ifdef SA_UNICODE
		::SQLDriverConnectW;
#else
		::SQLDriverConnect;
#endif
	this->SQLEndTran = ::SQLEndTran;
	this->SQLError =
#ifdef SA_UNICODE
		::SQLErrorW;
#else
		::SQLError;
#endif
	this->SQLExecDirect =
#ifdef SA_UNICODE
		::SQLExecDirectW;
#else
		::SQLExecDirect;
#endif
	this->SQLExecute = ::SQLExecute;
	this->SQLExtendedBind = ::SQLExtendedBind;
	this->SQLExtendedFetch = ::SQLExtendedFetch;
	this->SQLExtendedPrepare =
#ifdef SA_UNICODE
		::SQLExtendedPrepareW;
#else
		::SQLExtendedPrepare;
#endif
	this->SQLFetch = ::SQLFetch;
	this->SQLFetchScroll = ::SQLFetchScroll;
	this->SQLForeignKeys =
#ifdef SA_UNICODE
		::SQLForeignKeysW;
#else
		::SQLForeignKeys;
#endif
	this->SQLFreeConnect = ::SQLFreeConnect;
	this->SQLFreeEnv = ::SQLFreeEnv;
	this->SQLFreeHandle = ::SQLFreeHandle;
	this->SQLFreeStmt = ::SQLFreeStmt;
	this->SQLGetConnectAttr =
#ifdef SA_UNICODE
		::SQLGetConnectAttrW;
#else
		::SQLGetConnectAttr;
#endif
	this->SQLGetConnectOption =
#ifdef SA_UNICODE
		::SQLGetConnectOptionW;
#else
		::SQLGetConnectOption;
#endif
	this->SQLGetCursorName =
#ifdef SA_UNICODE
		::SQLGetCursorNameW;
#else
		::SQLGetCursorName;
#endif
	this->SQLGetData = ::SQLGetData;
	this->SQLGetDescField =
#ifdef SA_UNICODE
		::SQLGetDescFieldW;
#else
		::SQLGetDescField;
#endif
	/*
	this->SQLGetDescRec	=
#ifdef SA_UNICODE
		::SQLGetDescRecW;
#else
		::SQLGetDescRec;
#endif
		*/
	this->SQLGetDiagField =
#ifdef SA_UNICODE
		::SQLGetDiagFieldW;
#else
		::SQLGetDiagField;
#endif
	this->SQLGetDiagRec =
#ifdef SA_UNICODE
		::SQLGetDiagRecW;
#else
		::SQLGetDiagRec;
#endif
	this->SQLGetEnvAttr = ::SQLGetEnvAttr;
	this->SQLGetFunctions = ::SQLGetFunctions;
	this->SQLGetInfo =
#ifdef SA_UNICODE
		::SQLGetInfoW;
#else
		::SQLGetInfo;
#endif
	this->SQLGetLength = ::SQLGetLength;
	this->SQLGetPosition = ::SQLGetPosition;
	this->SQLGetSQLCA = ::SQLGetSQLCA;
	this->SQLGetStmtAttr =
#ifdef SA_UNICODE
		::SQLGetStmtAttrW;
#else
		::SQLGetStmtAttr;
#endif
	this->SQLGetStmtOption = ::SQLGetStmtOption;
	this->SQLGetSubString = ::SQLGetSubString;
	this->SQLGetTypeInfo = ::SQLGetTypeInfo;
	this->SQLMoreResults = ::SQLMoreResults;
	this->SQLNativeSql =
#ifdef SA_UNICODE
		::SQLNativeSqlW;
#else
		::SQLNativeSql;
#endif
	this->SQLNumParams = ::SQLNumParams;
	this->SQLNumResultCols = ::SQLNumResultCols;
	this->SQLParamData = ::SQLParamData;
	this->SQLParamOptions = ::SQLParamOptions;
	this->SQLPrepare =
#ifdef SA_UNICODE
		::SQLPrepareW;
#else
		::SQLPrepare;
#endif
	this->SQLPrimaryKeys =
#ifdef SA_UNICODE
		::SQLPrimaryKeysW;
#else
		::SQLPrimaryKeys;
#endif
	this->SQLProcedureColumns =
#ifdef SA_UNICODE
		::SQLProcedureColumnsW;
#else
		::SQLProcedureColumns;
#endif
	this->SQLProcedures =
#ifdef SA_UNICODE
		::SQLProceduresW;
#else
		::SQLProcedures;
#endif
	this->SQLPutData = ::SQLPutData;
	this->SQLRowCount = ::SQLRowCount;
	this->SQLSetColAttributes = ::SQLSetColAttributes;
	this->SQLSetConnectAttr =
#ifdef SA_UNICODE
		::SQLSetConnectAttrW;
#else
		::SQLSetConnectAttr;
#endif
	this->SQLSetConnection = ::SQLSetConnection;
	this->SQLSetConnectOption =
#ifdef SA_UNICODE
		::SQLSetConnectOptionW;
#else
		::SQLSetConnectOption;
#endif
	this->SQLSetCursorName =
#ifdef SA_UNICODE
		::SQLSetCursorNameW;
#else
		::SQLSetCursorName;
#endif
	this->SQLSetDescField =
#ifdef SA_UNICODE
		::SQLSetDescFieldW;
#else
		::SQLSetDescField;
#endif
	this->SQLSetDescRec = ::SQLSetDescRec;
	this->SQLSetEnvAttr = ::SQLSetEnvAttr;
	this->SQLSetParam = ::SQLSetParam;
	this->SQLSetPos = ::SQLSetPos;
	this->SQLSetStmtAttr =
#ifdef SA_UNICODE
		::SQLSetStmtAttrW;
#else
		::SQLSetStmtAttr;
#endif
	this->SQLSetStmtOption = ::SQLSetStmtOption;
	this->SQLSpecialColumns =
#ifdef SA_UNICODE
		::SQLSpecialColumnsW;
#else
		::SQLSpecialColumns;
#endif
	this->SQLStatistics =
#ifdef SA_UNICODE
		::SQLStatisticsW;
#else
		::SQLStatistics;
#endif
	this->SQLTablePrivileges =
#ifdef SA_UNICODE
		::SQLTablePrivilegesW;
#else
		::SQLTablePrivileges;
#endif
	this->SQLTables =
#ifdef SA_UNICODE
		::SQLTablesW;
#else
		::SQLTables;
#endif
	this->SQLTransact = ::SQLTransact;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_DB2
}


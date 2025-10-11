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
odbcConnectionHandles::odbcConnectionHandles() : m_hdbc(NULL)
{
}

//////////////////////////////////////////////////////////////////////
// odbcCommandHandles Class
//////////////////////////////////////////////////////////////////////
odbcCommandHandles::odbcCommandHandles() : m_hstmt(NULL)
{
}

//////////////////////////////////////////////////////////////////////
// odbcAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void odbcAPI::LoadAPI()
{
	this->SQLAllocConnect = (SQLAllocConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocConnect");	// SALibraryFunctionAssert(this->SQLAllocConnect != NULL, _TSA("SQLAllocConnect"));
	this->SQLAllocEnv = (SQLAllocEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocEnv");	// SALibraryFunctionAssert(this->SQLAllocEnv != NULL, _TSA("SQLAllocEnv"));
	this->SQLAllocHandle = (SQLAllocHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocHandle");				SALibraryFunctionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLAllocStmt = (SQLAllocStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocStmt"); // SALibraryFunctionAssert(this->SQLAllocStmt != NULL, _TSA("SQLAllocStmt"));
	this->SQLBindCol = (SQLBindCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindCol");	SALibraryFunctionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)SALoadLibraryFunction(m_hLibrary, "SQLBindParameter");	SALibraryFunctionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnect = (SQLBrowseConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLBrowseConnect" API_FN_SUFFIX);
	this->SQLBulkOperations = (SQLBulkOperations_t)SALoadLibraryFunction(m_hLibrary, "SQLBulkOperations");
	this->SQLCancel = (SQLCancel_t)SALoadLibraryFunction(m_hLibrary, "SQLCancel");	SALibraryFunctionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)SALoadLibraryFunction(m_hLibrary, "SQLCloseCursor");	// SALibraryFunctionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttribute = (SQLColAttribute_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttribute" API_FN_SUFFIX);	// SALibraryFunctionAssert(this->SQLColAttribute != NULL, _TSA("SQLColAttribute"));
	this->SQLColAttributes = (SQLColAttributes_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttributes" API_FN_SUFFIX);
	this->SQLColumnPrivileges = (SQLColumnPrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnPrivileges" API_FN_SUFFIX);	// SALibraryFunctionAssert(this->SQLColumnPrivileges != NULL, _TSA("SQLColumnPrivileges"));
	this->SQLColumns = (SQLColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLColumns" API_FN_SUFFIX);	// SALibraryFunctionAssert(this->SQLColumns != NULL, _TSA("SQLColumns"));
	this->SQLConnect = (SQLConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLConnect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLConnect != NULL, _TSA("SQLConnect"));
	this->SQLCopyDesc = (SQLCopyDesc_t)SALoadLibraryFunction(m_hLibrary, "SQLCopyDesc"); // SALibraryFunctionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDataSources = (SQLDataSources_t)SALoadLibraryFunction(m_hLibrary, "SQLDataSources" API_FN_SUFFIX);
	this->SQLDescribeCol = (SQLDescribeCol_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeCol" API_FN_SUFFIX);	 SALibraryFunctionAssert(this->SQLDescribeCol != NULL, _TSA("SQLDescribeCol"));
	this->SQLDescribeParam = (SQLDescribeParam_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeParam");
	this->SQLDisconnect = (SQLDisconnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDisconnect");	SALibraryFunctionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnect = (SQLDriverConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDriverConnect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLDriverConnect != NULL, _TSA("SQLDriverConnect"));
	this->SQLDrivers = (SQLDrivers_t)SALoadLibraryFunction(m_hLibrary, "SQLDrivers" API_FN_SUFFIX);
	this->SQLEndTran = (SQLEndTran_t)SALoadLibraryFunction(m_hLibrary, "SQLEndTran");	SALibraryFunctionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLError = (SQLError_t)SALoadLibraryFunction(m_hLibrary, "SQLError" API_FN_SUFFIX);	// SALibraryFunctionAssert(this->SQLError != NULL, _TSA("SQLError"));
	this->SQLExecDirect = (SQLExecDirect_t)SALoadLibraryFunction(m_hLibrary, "SQLExecDirect" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLExecDirect != NULL, _TSA("SQLExecDirect"));
	this->SQLExecute = (SQLExecute_t)SALoadLibraryFunction(m_hLibrary, "SQLExecute");	SALibraryFunctionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedFetch");	 // SALibraryFunctionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLFetch");	SALibraryFunctionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)SALoadLibraryFunction(m_hLibrary, "SQLFetchScroll");	SALibraryFunctionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeys = (SQLForeignKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLForeignKeys" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLForeignKeys != NULL, _TSA("SQLForeignKeys"));
	this->SQLFreeConnect = (SQLFreeConnect_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeConnect");	 // SALibraryFunctionAssert(this->SQLFreeConnect != NULL, _TSA("SQLFreeConnect"));
	this->SQLFreeEnv = (SQLFreeEnv_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeEnv");	 // SALibraryFunctionAssert(this->SQLFreeEnv != NULL, _TSA("SQLFreeEnv"));
	this->SQLFreeHandle = (SQLFreeHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeHandle");	SALibraryFunctionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeStmt");	SALibraryFunctionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttr = (SQLGetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetConnectAttr != NULL, _TSA("SQLGetConnectAttr"));
	this->SQLGetConnectOption = (SQLGetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectOption" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLGetConnectOption != NULL, _TSA("SQLGetConnectOption"));
	this->SQLGetCursorName = (SQLGetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLGetCursorName" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLGetCursorName != NULL, _TSA("SQLGetCursorName"));
	this->SQLGetData = (SQLGetData_t)SALoadLibraryFunction(m_hLibrary, "SQLGetData");	SALibraryFunctionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescField = (SQLGetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescField" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLGetDescField != NULL, _TSA("SQLGetDescField"));
	this->SQLGetDescRec = (SQLGetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescRec" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLGetDescRec != NULL, _TSA("SQLGetDescRec"));
	this->SQLGetDiagField = (SQLGetDiagField_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagField" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLGetDiagField != NULL, _TSA("SQLGetDiagField"));
	this->SQLGetDiagRec = (SQLGetDiagRec_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagRec" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetDiagRec != NULL, _TSA("SQLGetDiagRec"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetEnvAttr");	 // SALibraryFunctionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)SALoadLibraryFunction(m_hLibrary, "SQLGetFunctions");	 // SALibraryFunctionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfo = (SQLGetInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetInfo" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetInfo != NULL, _TSA("SQLGetInfo"));
	this->SQLGetStmtAttr = (SQLGetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLGetStmtAttr != NULL, _TSA("SQLGetStmtAttr"));
	this->SQLGetStmtOption = (SQLGetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtOption");	 // SALibraryFunctionAssert(this->SQLGetStmtOption != NULL, _TSA("SQLGetStmtOption"));
	this->SQLGetTypeInfo = (SQLGetTypeInfo_t)SALoadLibraryFunction(m_hLibrary, "SQLGetTypeInfo");	 // SALibraryFunctionAssert(this->SQLGetTypeInfo != NULL, _TSA("SQLGetTypeInfo"));
	this->SQLMoreResults = (SQLMoreResults_t)SALoadLibraryFunction(m_hLibrary, "SQLMoreResults");	SALibraryFunctionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSql = (SQLNativeSql_t)SALoadLibraryFunction(m_hLibrary, "SQLNativeSql" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLNativeSql != NULL, _TSA("SQLNativeSql"));
	this->SQLNumParams = (SQLNumParams_t)SALoadLibraryFunction(m_hLibrary, "SQLNumParams");	 // SALibraryFunctionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)SALoadLibraryFunction(m_hLibrary, "SQLNumResultCols");	SALibraryFunctionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)SALoadLibraryFunction(m_hLibrary, "SQLParamData");	SALibraryFunctionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLParamOptions");	 // SALibraryFunctionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepare = (SQLPrepare_t)SALoadLibraryFunction(m_hLibrary, "SQLPrepare" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLPrepare != NULL, _TSA("SQLPrepare"));
	this->SQLPrimaryKeys = (SQLPrimaryKeys_t)SALoadLibraryFunction(m_hLibrary, "SQLPrimaryKeys" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLPrimaryKeys != NULL, _TSA("SQLPrimaryKeys"));
	this->SQLProcedureColumns = (SQLProcedureColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedureColumns" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLProcedureColumns != NULL, _TSA("SQLProcedureColumns"));
	this->SQLProcedures = (SQLProcedures_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedures" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLProcedures != NULL, _TSA("SQLProcedures"));
	this->SQLPutData = (SQLPutData_t)SALoadLibraryFunction(m_hLibrary, "SQLPutData");	SALibraryFunctionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)SALoadLibraryFunction(m_hLibrary, "SQLRowCount");	SALibraryFunctionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttr = (SQLSetConnectAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetConnectAttr != NULL, _TSA("SQLSetConnectAttr"));
	this->SQLSetConnectOption = (SQLSetConnectOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectOption" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLSetConnectOption != NULL, _TSA("SQLSetConnectOption"));
	this->SQLSetCursorName = (SQLSetCursorName_t)SALoadLibraryFunction(m_hLibrary, "SQLSetCursorName" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetCursorName != NULL, _TSA("SQLSetCursorName"));
	this->SQLSetDescField = (SQLSetDescField_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescField" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetDescField != NULL, _TSA("SQLSetDescField"));
	this->SQLSetDescRec = (SQLSetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescRec");	SALibraryFunctionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetEnvAttr");	SALibraryFunctionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetParam = (SQLSetParam_t)SALoadLibraryFunction(m_hLibrary, "SQLSetParam");	 // SALibraryFunctionAssert(this->SQLSetParam != NULL, _TSA("SQLSetParam"));
	this->SQLSetPos = (SQLSetPos_t)SALoadLibraryFunction(m_hLibrary, "SQLSetPos");	 // SALibraryFunctionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetScrollOptions = (SQLSetScrollOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLSetScrollOptions");	 // SALibraryFunctionAssert(this->SQLSetScrollOptions != NULL, _TSA("SQLSetScrollOptions"));
	this->SQLSetStmtAttr = (SQLSetStmtAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtAttr" API_FN_SUFFIX);	SALibraryFunctionAssert(this->SQLSetStmtAttr != NULL, _TSA("SQLSetStmtAttr"));
	this->SQLSetStmtOption = (SQLSetStmtOption_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtOption");	 // SALibraryFunctionAssert(this->SQLSetStmtOption != NULL, _TSA("SQLSetStmtOption"));
	this->SQLSpecialColumns = (SQLSpecialColumns_t)SALoadLibraryFunction(m_hLibrary, "SQLSpecialColumns" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLSpecialColumns != NULL, _TSA("SQLSpecialColumns"));
	this->SQLStatistics = (SQLStatistics_t)SALoadLibraryFunction(m_hLibrary, "SQLStatistics" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLStatistics != NULL, _TSA("SQLStatistics"));
	this->SQLTablePrivileges = (SQLTablePrivileges_t)SALoadLibraryFunction(m_hLibrary, "SQLTablePrivileges" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLTablePrivileges != NULL, _TSA("SQLTablePrivileges"));
	this->SQLTables = (SQLTables_t)SALoadLibraryFunction(m_hLibrary, "SQLTables" API_FN_SUFFIX);	 // SALibraryFunctionAssert(this->SQLTables != NULL, _TSA("SQLTables"));
	this->SQLTransact = (SQLTransact_t)SALoadLibraryFunction(m_hLibrary, "SQLTransact");	 // SALibraryFunctionAssert(this->SQLTransact != NULL, _TSA("SQLTransact"));
}

/*virtual */
void odbcAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("ODBC.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sODBCDLLNames;

			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINDOWS
			try
			{
				int nVersion = ::SAGetFileVersionFromString(sLibName);

				if (HIWORD(nVersion) >= 3)
				{
					m_nDLLVersionLoaded = nVersion;
				}
				else
					throw SAException(SA_Library_Error, SA_Library_Error_ClientVersionOld, -1, IDS_CLIENT_VERSION_OLD, HIWORD(nVersion), LOWORD(nVersion));
			}
			catch (SAException&)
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

	if (!m_henv)
		InitEnv(pOptions);
}

/*virtual */
void odbcAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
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

odbcAPI::odbcAPI() : m_henv(SQL_NULL_HENV), m_hLibrary(NULL)
{
	ResetAPI();
}

/*virtual */
int odbcAPI::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

void odbcAPI::SetMessageCallback(odbcMsgHandler_t fHandler, void* pAddInfo, SAConnection* pCon/* = NULL*/)
{
	SACriticalSectionScope cs(&m_loaderMutex);

	if (NULL == pCon)
	{
		this->msgCallbackData.fHandler = fHandler;
		this->msgCallbackData.pAddInfo = pAddInfo;
	}
	else if (pCon->isConnected() && SA_ODBC_Client == pCon->Client())
	{
		odbcConnectionHandles* pHCon = (odbcConnectionHandles*)pCon->NativeHandles();
		pHCon->msgCallbackData.fHandler = fHandler;
		pHCon->msgCallbackData.pAddInfo = pAddInfo;
	}
}

void odbcAPI::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	Check(SAString(), return_code, HandleType, Handle);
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

void odbcAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_ODBC
	this->SQLAllocHandle = ::SQLAllocHandle;
	this->SQLBindCol = ::SQLBindCol;
	this->SQLBindParameter = ::SQLBindParameter;
	this->SQLCancel = ::SQLCancel;
	this->SQLConnect =
#ifdef SA_UNICODE
		::SQLConnectW;
#else
		::SQLConnect;
#endif
	this->SQLDescribeCol =
#ifdef SA_UNICODE
		::SQLDescribeColW;
#else
		::SQLDescribeCol;
#endif
	this->SQLDisconnect = ::SQLDisconnect;
	this->SQLDriverConnect =
#ifdef SA_UNICODE
		::SQLDriverConnectW;
#else
		::SQLDriverConnect;
#endif
	this->SQLEndTran = ::SQLEndTran;
	this->SQLExecDirect =
#ifdef SA_UNICODE
		::SQLExecDirectW;
#else
		::SQLExecDirect;
#endif
	this->SQLExecute = ::SQLExecute;
	this->SQLFetch = ::SQLFetch;
	this->SQLFetchScroll = ::SQLFetchScroll;
	this->SQLFreeHandle = ::SQLFreeHandle;
	this->SQLFreeStmt = ::SQLFreeStmt;
	this->SQLGetConnectAttr = 
#ifdef SA_UNICODE
		::SQLGetConnectAttrW;
#else
		::SQLGetConnectAttr;
#endif
	this->SQLGetData = ::SQLGetData;
	this->SQLGetDiagRec = 
#ifdef SA_UNICODE
		::SQLGetDiagRecW;
#else
		::SQLGetDiagRec;
#endif		
	this->SQLGetInfo =
#ifdef SA_UNICODE
		::SQLGetInfoW;
#else
		::SQLGetInfo;
#endif		
	this->SQLGetStmtAttr =
#ifdef SA_UNICODE
		::SQLGetStmtAttrW;
#else
		::SQLGetStmtAttr;
#endif		
	this->SQLMoreResults = ::SQLMoreResults;
	this->SQLNumResultCols = ::SQLNumResultCols;
	this->SQLParamData = ::SQLParamData;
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
	this->SQLPutData = ::SQLPutData;
	this->SQLRowCount = ::SQLRowCount;
	this->SQLSetConnectAttr = 
#ifdef SA_UNICODE
		::SQLSetConnectAttrW;
#else
		::SQLSetConnectAttr;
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
	this->SQLSetStmtAttr =
#ifdef SA_UNICODE
		::SQLSetStmtAttrW;
#else
		::SQLSetStmtAttr;
#endif		
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif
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

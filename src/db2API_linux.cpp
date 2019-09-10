// db2API_linux.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <db2API.h>

#ifdef ODBC64
#define DB2LIB_NAME "libdb2o"
#else
#define DB2LIB_NAME "libdb2"
#endif

#if defined(SQLAPI_AIX)
#ifdef SA_64BIT
static const char *g_sDB2DLLNames = DB2LIB_NAME SHARED_OBJ_EXT;
#else
static const char *g_sDB2DLLNames = "libdb2ar.so:libdb2ar" SHARED_OBJ_EXT ":" DB2LIB_NAME ".so:" DB2LIB_NAME SHARED_OBJ_EXT;
#endif
#else
static const char *g_sDB2DLLNames = DB2LIB_NAME SHARED_OBJ_EXT;
#endif

#ifdef SA_UNICODE
#define API_FN_SUFFIX	"W"
#else
#define API_FN_SUFFIX	""
#endif

/*virtual */
void db2API::LoadAPI()
{
	this->SQLAllocConnect	= (SQLAllocConnect_t)::dlsym(m_hLibrary, "SQLAllocConnect");	SALibraryFuncionAssert(this->SQLAllocConnect != NULL, _TSA("SQLAllocConnect"));
	this->SQLAllocEnv		= (SQLAllocEnv_t)::dlsym(m_hLibrary, "SQLAllocEnv");	SALibraryFuncionAssert(this->SQLAllocEnv != NULL, _TSA("SQLAllocEnv"));
	this->SQLAllocHandle		= (SQLAllocHandle_t)::dlsym(m_hLibrary, "SQLAllocHandle");	SALibraryFuncionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLAllocStmt		= (SQLAllocStmt_t)::dlsym(m_hLibrary, "SQLAllocStmt");	SALibraryFuncionAssert(this->SQLAllocStmt != NULL, _TSA("SQLAllocStmt"));
	this->SQLBindCol			= (SQLBindCol_t)::dlsym(m_hLibrary, "SQLBindCol");	SALibraryFuncionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindFileToCol	= (SQLBindFileToCol_t)::dlsym(m_hLibrary, "SQLBindFileToCol");	SALibraryFuncionAssert(this->SQLBindFileToCol != NULL, _TSA("SQLBindFileToCol"));
	this->SQLBindFileToParam	= (SQLBindFileToParam_t)::dlsym(m_hLibrary, "SQLBindFileToParam");	SALibraryFuncionAssert(this->SQLBindFileToParam != NULL, _TSA("SQLBindFileToParam"));
	this->SQLBindParameter	= (SQLBindParameter_t)::dlsym(m_hLibrary, "SQLBindParameter");	SALibraryFuncionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnect	= (SQLBrowseConnect_t)::dlsym(m_hLibrary, "SQLBrowseConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLBrowseConnect != NULL, _TSA("SQLBrowseConnect"));
	this->SQLBulkOperations	= (SQLBulkOperations_t)::dlsym(m_hLibrary, "SQLBulkOperations");	SALibraryFuncionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel			= (SQLCancel_t)::dlsym(m_hLibrary, "SQLCancel");	SALibraryFuncionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor		= (SQLCloseCursor_t)::dlsym(m_hLibrary, "SQLCloseCursor");	SALibraryFuncionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttribute	= (SQLColAttribute_t)::dlsym(m_hLibrary, "SQLColAttribute" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColAttribute != NULL, _TSA("SQLColAttribute"));
	this->SQLColAttributes	= (SQLColAttributes_t)::dlsym(m_hLibrary, "SQLColAttributes" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColAttributes != NULL, _TSA("SQLColAttributes"));
	this->SQLColumnPrivileges= (SQLColumnPrivileges_t)::dlsym(m_hLibrary, "SQLColumnPrivileges" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColumnPrivileges != NULL, _TSA("SQLColumnPrivileges"));
	this->SQLColumns			= (SQLColumns_t)::dlsym(m_hLibrary, "SQLColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColumns != NULL, _TSA("SQLColumns"));
	this->SQLConnect			= (SQLConnect_t)::dlsym(m_hLibrary, "SQLConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLConnect != NULL, _TSA("SQLConnect"));
	this->SQLCopyDesc		= (SQLCopyDesc_t)::dlsym(m_hLibrary, "SQLCopyDesc");	SALibraryFuncionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDataSources		= (SQLDataSources_t)::dlsym(m_hLibrary, "SQLDataSources" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLDataSources != NULL, _TSA("SQLDataSources"));
	this->SQLDescribeCol		= (SQLDescribeCol_t)::dlsym(m_hLibrary, "SQLDescribeCol" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLDescribeCol != NULL, _TSA("SQLDescribeCol"));
	this->SQLDescribeParam	= (SQLDescribeParam_t)::dlsym(m_hLibrary, "SQLDescribeParam");	SALibraryFuncionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect		= (SQLDisconnect_t)::dlsym(m_hLibrary, "SQLDisconnect");	SALibraryFuncionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnect	= (SQLDriverConnect_t)::dlsym(m_hLibrary, "SQLDriverConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLDriverConnect != NULL, _TSA("SQLDriverConnect"));
	this->SQLEndTran			= (SQLEndTran_t)::dlsym(m_hLibrary, "SQLEndTran");	SALibraryFuncionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLError			= (SQLError_t)::dlsym(m_hLibrary, "SQLError" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLError != NULL, _TSA("SQLError"));
	this->SQLExecDirect		= (SQLExecDirect_t)::dlsym(m_hLibrary, "SQLExecDirect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLExecDirect != NULL, _TSA("SQLExecDirect"));
	this->SQLExecute			= (SQLExecute_t)::dlsym(m_hLibrary, "SQLExecute");	SALibraryFuncionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedBind	= (SQLExtendedBind_t)::dlsym(m_hLibrary, "SQLExtendedBind");	SALibraryFuncionAssert(this->SQLExtendedBind != NULL, _TSA("SQLExtendedBind"));
	this->SQLExtendedFetch	= (SQLExtendedFetch_t)::dlsym(m_hLibrary, "SQLExtendedFetch");	SALibraryFuncionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLExtendedPrepare	= (SQLExtendedPrepare_t)::dlsym(m_hLibrary, "SQLExtendedPrepare" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLExtendedPrepare != NULL, _TSA("SQLExtendedPrepare"));
	this->SQLFetch			= (SQLFetch_t)::dlsym(m_hLibrary, "SQLFetch");	SALibraryFuncionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll		= (SQLFetchScroll_t)::dlsym(m_hLibrary, "SQLFetchScroll");	SALibraryFuncionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeys		= (SQLForeignKeys_t)::dlsym(m_hLibrary, "SQLForeignKeys");	SALibraryFuncionAssert(this->SQLForeignKeys != NULL, _TSA("SQLForeignKeys"));
	this->SQLFreeConnect		= (SQLFreeConnect_t)::dlsym(m_hLibrary, "SQLFreeConnect");	SALibraryFuncionAssert(this->SQLFreeConnect != NULL, _TSA("SQLFreeConnect"));
	this->SQLFreeEnv			= (SQLFreeEnv_t)::dlsym(m_hLibrary, "SQLFreeEnv");	SALibraryFuncionAssert(this->SQLFreeEnv != NULL, _TSA("SQLFreeEnv"));
	this->SQLFreeHandle		= (SQLFreeHandle_t)::dlsym(m_hLibrary, "SQLFreeHandle");	SALibraryFuncionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt		= (SQLFreeStmt_t)::dlsym(m_hLibrary, "SQLFreeStmt");	SALibraryFuncionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttr	= (SQLGetConnectAttr_t)::dlsym(m_hLibrary, "SQLGetConnectAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetConnectAttr != NULL, _TSA("SQLGetConnectAttr"));
	this->SQLGetConnectOption= (SQLGetConnectOption_t)::dlsym(m_hLibrary, "SQLGetConnectOption" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetConnectOption != NULL, _TSA("SQLGetConnectOption"));
	this->SQLGetCursorName	= (SQLGetCursorName_t)::dlsym(m_hLibrary, "SQLGetCursorName" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetCursorName != NULL, _TSA("SQLGetCursorName"));
	this->SQLGetData			= (SQLGetData_t)::dlsym(m_hLibrary, "SQLGetData");	SALibraryFuncionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescField	= (SQLGetDescField_t)::dlsym(m_hLibrary, "SQLGetDescField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDescField != NULL, _TSA("SQLGetDescField"));
	this->SQLGetDescRec		= (SQLGetDescRec_t)::dlsym(m_hLibrary, "SQLGetDescRec" API_FN_SUFFIX);	// SALibraryFuncionAssert(this->SQLGetDescRec != NULL, _TSA("SQLGetDescRec"));
	this->SQLGetDiagField	= (SQLGetDiagField_t)::dlsym(m_hLibrary, "SQLGetDiagField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDiagField != NULL, _TSA("SQLGetDiagField"));
	this->SQLGetDiagRec		= (SQLGetDiagRec_t)::dlsym(m_hLibrary, "SQLGetDiagRec" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDiagRec != NULL, _TSA("SQLGetDiagRec"));
	this->SQLGetEnvAttr		= (SQLGetEnvAttr_t)::dlsym(m_hLibrary, "SQLGetEnvAttr");	SALibraryFuncionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions	= (SQLGetFunctions_t)::dlsym(m_hLibrary, "SQLGetFunctions");	SALibraryFuncionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfo			= (SQLGetInfo_t)::dlsym(m_hLibrary, "SQLGetInfo" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetInfo != NULL, _TSA("SQLGetInfo"));
	this->SQLGetLength		= (SQLGetLength_t)::dlsym(m_hLibrary, "SQLGetLength");	SALibraryFuncionAssert(this->SQLGetLength != NULL, _TSA("SQLGetLength"));
	this->SQLGetPosition		= (SQLGetPosition_t)::dlsym(m_hLibrary, "SQLGetPosition");	SALibraryFuncionAssert(this->SQLGetPosition != NULL, _TSA("SQLGetPosition"));
	this->SQLGetSQLCA		= (SQLGetSQLCA_t)::dlsym(m_hLibrary, "SQLGetSQLCA");	SALibraryFuncionAssert(this->SQLGetSQLCA != NULL, _TSA("SQLGetSQLCA"));
	this->SQLGetStmtAttr		= (SQLGetStmtAttr_t)::dlsym(m_hLibrary, "SQLGetStmtAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetStmtAttr != NULL, _TSA("SQLGetStmtAttr"));
	this->SQLGetStmtOption	= (SQLGetStmtOption_t)::dlsym(m_hLibrary, "SQLGetStmtOption");	SALibraryFuncionAssert(this->SQLGetStmtOption != NULL, _TSA("SQLGetStmtOption"));
	this->SQLGetSubString	= (SQLGetSubString_t)::dlsym(m_hLibrary, "SQLGetSubString");	SALibraryFuncionAssert(this->SQLGetSubString != NULL, _TSA("SQLGetSubString"));
	this->SQLGetTypeInfo		= (SQLGetTypeInfo_t)::dlsym(m_hLibrary, "SQLGetTypeInfo");	SALibraryFuncionAssert(this->SQLGetTypeInfo != NULL, _TSA("SQLGetTypeInfo"));
	this->SQLMoreResults		= (SQLMoreResults_t)::dlsym(m_hLibrary, "SQLMoreResults");	SALibraryFuncionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSql		= (SQLNativeSql_t)::dlsym(m_hLibrary, "SQLNativeSql");	SALibraryFuncionAssert(this->SQLNativeSql != NULL, _TSA("SQLNativeSql"));
	this->SQLNumParams		= (SQLNumParams_t)::dlsym(m_hLibrary, "SQLNumParams");	SALibraryFuncionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols	= (SQLNumResultCols_t)::dlsym(m_hLibrary, "SQLNumResultCols");	SALibraryFuncionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData		= (SQLParamData_t)::dlsym(m_hLibrary, "SQLParamData");	SALibraryFuncionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions	= (SQLParamOptions_t)::dlsym(m_hLibrary, "SQLParamOptions");	SALibraryFuncionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepare			= (SQLPrepare_t)::dlsym(m_hLibrary, "SQLPrepare" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLPrepare != NULL, _TSA("SQLPrepare"));
	this->SQLPrimaryKeys		= (SQLPrimaryKeys_t)::dlsym(m_hLibrary, "SQLPrimaryKeys" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLPrimaryKeys != NULL, _TSA("SQLPrimaryKeys"));
	this->SQLProcedureColumns= (SQLProcedureColumns_t)::dlsym(m_hLibrary, "SQLProcedureColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLProcedureColumns != NULL, _TSA("SQLProcedureColumns"));
	this->SQLProcedures		= (SQLProcedures_t)::dlsym(m_hLibrary, "SQLProcedures" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLProcedures != NULL, _TSA("SQLProcedures"));
	this->SQLPutData			= (SQLPutData_t)::dlsym(m_hLibrary, "SQLPutData");	SALibraryFuncionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount		= (SQLRowCount_t)::dlsym(m_hLibrary, "SQLRowCount");	SALibraryFuncionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetColAttributes= (SQLSetColAttributes_t)::dlsym(m_hLibrary, "SQLSetColAttributes");	SALibraryFuncionAssert(this->SQLSetColAttributes != NULL, _TSA("SQLSetColAttributes"));
	this->SQLSetConnectAttr	= (SQLSetConnectAttr_t)::dlsym(m_hLibrary, "SQLSetConnectAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetConnectAttr != NULL, _TSA("SQLSetConnectAttr"));
	this->SQLSetConnection	= (SQLSetConnection_t)::dlsym(m_hLibrary, "SQLSetConnection");	SALibraryFuncionAssert(this->SQLSetConnection != NULL, _TSA("SQLSetConnection"));
	this->SQLSetConnectOption= (SQLSetConnectOption_t)::dlsym(m_hLibrary, "SQLSetConnectOption" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetConnectOption != NULL, _TSA("SQLSetConnectOption"));
	this->SQLSetCursorName	= (SQLSetCursorName_t)::dlsym(m_hLibrary, "SQLSetCursorName" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetCursorName != NULL, _TSA("SQLSetCursorName"));
	this->SQLSetDescField	= (SQLSetDescField_t)::dlsym(m_hLibrary, "SQLSetDescField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetDescField != NULL, _TSA("SQLSetDescField"));
	this->SQLSetDescRec		= (SQLSetDescRec_t)::dlsym(m_hLibrary, "SQLSetDescRec");	SALibraryFuncionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr		= (SQLSetEnvAttr_t)::dlsym(m_hLibrary, "SQLSetEnvAttr");	SALibraryFuncionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetParam		= (SQLSetParam_t)::dlsym(m_hLibrary, "SQLSetParam");	SALibraryFuncionAssert(this->SQLSetParam != NULL, _TSA("SQLSetParam"));
	this->SQLSetPos			= (SQLSetPos_t)::dlsym(m_hLibrary, "SQLSetPos");	SALibraryFuncionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetStmtAttr		= (SQLSetStmtAttr_t)::dlsym(m_hLibrary, "SQLSetStmtAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetStmtAttr != NULL, _TSA("SQLSetStmtAttr"));

	this->SQLSetStmtOption	= (SQLSetStmtOption_t)::dlsym(m_hLibrary, "SQLSetStmtOption");	SALibraryFuncionAssert(this->SQLSetStmtOption != NULL, _TSA("SQLSetStmtOption"));
	this->SQLSpecialColumns	= (SQLSpecialColumns_t)::dlsym(m_hLibrary, "SQLSpecialColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSpecialColumns != NULL, _TSA("SQLSpecialColumns"));
	this->SQLStatistics		= (SQLStatistics_t)::dlsym(m_hLibrary, "SQLStatistics" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLStatistics != NULL, _TSA("SQLStatistics"));
	this->SQLTablePrivileges	= (SQLTablePrivileges_t)::dlsym(m_hLibrary, "SQLTablePrivileges" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLTablePrivileges != NULL, _TSA("SQLTablePrivileges"));
	this->SQLTables			= (SQLTables_t)::dlsym(m_hLibrary, "SQLTables" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLTables != NULL, _TSA("SQLTables"));
	this->SQLTransact		= (SQLTransact_t)::dlsym(m_hLibrary, "SQLTransact");	SALibraryFuncionAssert(this->SQLTransact != NULL, _TSA("SQLTransact"));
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

			m_nDLLVersionLoaded = 0l;

			LoadAPI();
		}
	}

	if (!m_hevn)
		InitEnv();
}

/*virtual */
void db2API::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_hevn)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		// can hand app
		::dlclose(m_hLibrary);
		m_hLibrary = NULL;
	}
}



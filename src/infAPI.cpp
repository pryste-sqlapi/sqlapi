// infAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <infAPI.h>

static const SAChar *g_sInfDLLNames = _TSA("ICLIT09B.DLL;ICLIT09A.DLL");

#ifdef SA_UNICODE
#define API_FN_SUFFIX	"W"
#else
#define API_FN_SUFFIX	""
#endif

/*virtual */
void infAPI::LoadAPI()
{
	this->SQLAllocConnect = (SQLAllocConnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLAllocConnect"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLAllocConnect != NULL, _TSA("SQLAllocConnect"));
	this->SQLAllocEnv = (SQLAllocEnv_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLAllocEnv"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLAllocEnv != NULL, _TSA("SQLAllocEnv"));
	this->SQLAllocHandle = (SQLAllocHandle_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLAllocHandle");	SALibraryFuncionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLAllocStmt = (SQLAllocStmt_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLAllocStmt"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLAllocStmt != NULL, _TSA("SQLAllocStmt"));
	this->SQLBindCol = (SQLBindCol_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBindCol");	SALibraryFuncionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBindParameter");	SALibraryFuncionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnect = (SQLBrowseConnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBrowseConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLBrowseConnect != NULL, _TSA("SQLBrowseConnect"));
	this->SQLBulkOperations = (SQLBulkOperations_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBulkOperations");	SALibraryFuncionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel = (SQLCancel_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCancel");	SALibraryFuncionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCloseCursor");	SALibraryFuncionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttribute = (SQLColAttribute_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColAttribute" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColAttribute != NULL, _TSA("SQLColAttribute"));
	this->SQLColAttributes = (SQLColAttributes_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColAttributes" API_FN_SUFFIX); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLColAttributes != NULL, _TSA("SQLColAttributes"));
	this->SQLColumnPrivileges = (SQLColumnPrivileges_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColumnPrivileges" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColumnPrivileges != NULL, _TSA("SQLColumnPrivileges"));
	this->SQLColumns = (SQLColumns_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLColumns != NULL, _TSA("SQLColumns"));
	this->SQLConnect = (SQLConnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLConnect != NULL, _TSA("SQLConnect"));
	this->SQLCopyDesc = (SQLCopyDesc_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCopyDesc");	SALibraryFuncionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDataSources = (SQLDataSources_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDataSources" API_FN_SUFFIX); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLDataSources != NULL, _TSA("SQLDataSources"));
	this->SQLDescribeCol = (SQLDescribeCol_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDescribeCol" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLDescribeCol != NULL, _TSA("SQLDescribeCol"));
	this->SQLDescribeParam = (SQLDescribeParam_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDescribeParam");	SALibraryFuncionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect = (SQLDisconnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDisconnect");	SALibraryFuncionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnect = (SQLDriverConnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDriverConnect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLDriverConnect != NULL, _TSA("SQLDriverConnect"));
	this->SQLEndTran = (SQLEndTran_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLEndTran");	SALibraryFuncionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLError = (SQLError_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLError" API_FN_SUFFIX); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLError != NULL, _TSA("SQLError"));
	this->SQLExecDirect = (SQLExecDirect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExecDirect" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLExecDirect != NULL, _TSA("SQLExecDirect"));
	this->SQLExecute = (SQLExecute_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExecute");	SALibraryFuncionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExtendedFetch");	SALibraryFuncionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFetch");	SALibraryFuncionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFetchScroll");	SALibraryFuncionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeys = (SQLForeignKeys_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLForeignKeys" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLForeignKeys != NULL, _TSA("SQLForeignKeys"));
	this->SQLFreeConnect = (SQLFreeConnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeConnect"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLFreeConnect != NULL, _TSA("SQLFreeConnect"));
	this->SQLFreeEnv = (SQLFreeEnv_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeEnv"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLFreeEnv != NULL, _TSA("SQLFreeEnv"));
	this->SQLFreeHandle = (SQLFreeHandle_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeHandle");	SALibraryFuncionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeStmt");	SALibraryFuncionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttr = (SQLGetConnectAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetConnectAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetConnectAttr != NULL, _TSA("SQLGetConnectAttr"));
	this->SQLGetConnectOption = (SQLGetConnectOption_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetConnectOption" API_FN_SUFFIX); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLGetConnectOption != NULL, _TSA("SQLGetConnectOption"));
	this->SQLGetCursorName = (SQLGetCursorName_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetCursorName" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetCursorName != NULL, _TSA("SQLGetCursorName"));
	this->SQLGetData = (SQLGetData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetData");	SALibraryFuncionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescField = (SQLGetDescField_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDescField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDescField != NULL, _TSA("SQLGetDescField"));
	this->SQLGetDescRec = (SQLGetDescRec_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDescRec" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDescRec != NULL, _TSA("SQLGetDescRec"));
	this->SQLGetDiagField = (SQLGetDiagField_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDiagField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDiagField != NULL, _TSA("SQLGetDiagField"));
	this->SQLGetDiagRec = (SQLGetDiagRec_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDiagRec" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetDiagRec != NULL, _TSA("SQLGetDiagRec"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetEnvAttr");	SALibraryFuncionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetFunctions");	SALibraryFuncionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfo = (SQLGetInfo_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetInfo" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetInfo != NULL, _TSA("SQLGetInfo"));
	this->SQLGetStmtAttr = (SQLGetStmtAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetStmtAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLGetStmtAttr != NULL, _TSA("SQLGetStmtAttr"));
	this->SQLGetStmtOption = (SQLGetStmtOption_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetStmtOption"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLGetStmtOption != NULL, _TSA("SQLGetStmtOption"));
	this->SQLGetTypeInfo = (SQLGetTypeInfo_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetTypeInfo");	SALibraryFuncionAssert(this->SQLGetTypeInfo != NULL, _TSA("SQLGetTypeInfo"));
	this->SQLMoreResults = (SQLMoreResults_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLMoreResults");	SALibraryFuncionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSql = (SQLNativeSql_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNativeSql" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLNativeSql != NULL, _TSA("SQLNativeSql"));
	this->SQLNumParams = (SQLNumParams_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNumParams");	SALibraryFuncionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNumResultCols");	SALibraryFuncionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLParamData");	SALibraryFuncionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLParamOptions"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepare = (SQLPrepare_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPrepare" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLPrepare != NULL, _TSA("SQLPrepare"));
	this->SQLPrimaryKeys = (SQLPrimaryKeys_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPrimaryKeys" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLPrimaryKeys != NULL, _TSA("SQLPrimaryKeys"));
	this->SQLProcedureColumns = (SQLProcedureColumns_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLProcedureColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLProcedureColumns != NULL, _TSA("SQLProcedureColumns"));
	this->SQLProcedures = (SQLProcedures_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLProcedures" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLProcedures != NULL, _TSA("SQLProcedures"));
	this->SQLPutData = (SQLPutData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPutData");	SALibraryFuncionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLRowCount");	SALibraryFuncionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttr = (SQLSetConnectAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetConnectAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetConnectAttr != NULL, _TSA("SQLSetConnectAttr"));
	this->SQLSetConnectOption = (SQLSetConnectOption_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetConnectOption" API_FN_SUFFIX); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLSetConnectOption != NULL, _TSA("SQLSetConnectOption"));
	this->SQLSetCursorName = (SQLSetCursorName_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetCursorName" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetCursorName != NULL, _TSA("SQLSetCursorName"));
	this->SQLSetDescField = (SQLSetDescField_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetDescField" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetDescField != NULL, _TSA("SQLSetDescField"));
	this->SQLSetDescRec = (SQLSetDescRec_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetDescRec");	SALibraryFuncionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetEnvAttr");	SALibraryFuncionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetParam = (SQLSetParam_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetParam"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLSetParam != NULL, _TSA("SQLSetParam"));
	this->SQLSetPos = (SQLSetPos_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetPos");	SALibraryFuncionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetStmtAttr = (SQLSetStmtAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetStmtAttr" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSetStmtAttr != NULL, _TSA("SQLSetStmtAttr"));
	this->SQLSetStmtOption = (SQLSetStmtOption_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetStmtOption"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLSetStmtOption != NULL, _TSA("SQLSetStmtOption"));
	this->SQLSpecialColumns = (SQLSpecialColumns_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSpecialColumns" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLSpecialColumns != NULL, _TSA("SQLSpecialColumns"));
	this->SQLStatistics = (SQLStatistics_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLStatistics" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLStatistics != NULL, _TSA("SQLStatistics"));
	this->SQLTablePrivileges = (SQLTablePrivileges_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLTablePrivileges" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLTablePrivileges != NULL, _TSA("SQLTablePrivileges"));
	this->SQLTables = (SQLTables_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLTables" API_FN_SUFFIX);	SALibraryFuncionAssert(this->SQLTables != NULL, _TSA("SQLTables"));
	this->SQLTransact = (SQLTransact_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLTransact"); // 11.70 doesn't have it! SALibraryFuncionAssert(this->SQLTransact != NULL, _TSA("SQLTransact"));
}

/*virtual */
void infAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		// load Informix API library
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("INFCLI.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sInfDLLNames;

			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

			long nVersion;
			try
			{
				try
				{
					nVersion = SAGetFileVersionFromString(sLibName);
				}
				catch (SAException&)
				{
					// DO NOTHING!
				}

				if (HIWORD(nVersion) >= 2)
				{
					m_nDLLVersionLoaded = nVersion;
					LoadAPI();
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
		}
	}

	if (!m_hevn)
		InitEnv();
}

/*virtual */
void infAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_hevn)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		::FreeLibrary((HMODULE)m_hLibrary);
		m_hLibrary = NULL;
	}
}


// odbcAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"

#define _SQLNCLI_ODBC_ 1

#include <ssNcliAPI.h>

static const SAChar* g_sssNCliDLLNames = _TSA("msodbcsql17.dll;msodbcsql13.dll;msodbcsql11.dll;sqlncli11.dll;sqlncli10.dll;sqlncli.dll;sqlsrv32.dll");

/*virtual */
void ssNCliAPI::LoadAPI()
{
	this->SQLAllocHandle = (SQLAllocHandle_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLAllocHandle");				SALibraryFuncionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLBindCol = (SQLBindCol_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBindCol");						SALibraryFuncionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBindParameter");			SALibraryFuncionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnectW = (SQLBrowseConnectW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBrowseConnectW");			SALibraryFuncionAssert(this->SQLBrowseConnectW != NULL, _TSA("SQLBrowseConnectW"));
	this->SQLBulkOperations = (SQLBulkOperations_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLBulkOperations");		SALibraryFuncionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel = (SQLCancel_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCancel");						SALibraryFuncionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCloseCursor");				SALibraryFuncionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttributeW = (SQLColAttributeW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColAttributeW");				SALibraryFuncionAssert(this->SQLColAttributeW != NULL, _TSA("SQLColAttributeW"));
	this->SQLColumnPrivilegesW = (SQLColumnPrivilegesW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColumnPrivilegesW");				SALibraryFuncionAssert(this->SQLColumnPrivilegesW != NULL, _TSA("SQLColumnPrivilegesW"));
	this->SQLColumnsW = (SQLColumnsW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLColumnsW");				SALibraryFuncionAssert(this->SQLColumnsW != NULL, _TSA("SQLColumnsW"));
	this->SQLConnectW = (SQLConnectW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLConnectW");				SALibraryFuncionAssert(this->SQLConnectW != NULL, _TSA("SQLConnectW"));
	this->SQLCopyDesc = (SQLCopyDesc_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLCopyDesc");					SALibraryFuncionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDescribeColW = (SQLDescribeColW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDescribeColW");				SALibraryFuncionAssert(this->SQLDescribeColW != NULL, _TSA("SQLDescribeColW"));
	this->SQLDescribeParam = (SQLDescribeParam_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDescribeParam");			SALibraryFuncionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect = (SQLDisconnect_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDisconnect");				SALibraryFuncionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnectW = (SQLDriverConnectW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLDriverConnectW");			SALibraryFuncionAssert(this->SQLDriverConnectW != NULL, _TSA("SQLDriverConnectW"));
	this->SQLEndTran = (SQLEndTran_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLEndTran");						SALibraryFuncionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLExecDirectW = (SQLExecDirectW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExecDirectW");						SALibraryFuncionAssert(this->SQLExecDirectW != NULL, _TSA("SQLExecDirectW"));
	this->SQLExecute = (SQLExecute_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExecute");						SALibraryFuncionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLExtendedFetch");			SALibraryFuncionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFetch");							SALibraryFuncionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFetchScroll");				SALibraryFuncionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeysW = (SQLForeignKeysW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLForeignKeysW");				SALibraryFuncionAssert(this->SQLForeignKeysW != NULL, _TSA("SQLForeignKeysW"));
	this->SQLFreeHandle = (SQLFreeHandle_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeHandle");				SALibraryFuncionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLFreeStmt");					SALibraryFuncionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttrW = (SQLGetConnectAttrW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetConnectAttrW");		SALibraryFuncionAssert(this->SQLGetConnectAttrW != NULL, _TSA("SQLGetConnectAttrW"));
	this->SQLGetConnectOptionW = (SQLGetConnectOptionW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetConnectOptionW");		SALibraryFuncionAssert(this->SQLGetConnectOptionW != NULL, _TSA("SQLGetConnectOptionW"));
	this->SQLGetCursorNameW = (SQLGetCursorNameW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetCursorNameW");		SALibraryFuncionAssert(this->SQLGetCursorNameW != NULL, _TSA("SQLGetCursorNameW"));
	this->SQLGetData = (SQLGetData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetData");						SALibraryFuncionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescFieldW = (SQLGetDescFieldW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDescFieldW");						SALibraryFuncionAssert(this->SQLGetDescFieldW != NULL, _TSA("SQLGetDescFieldW"));
	this->SQLGetDescRecW = (SQLGetDescRecW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDescRecW");						SALibraryFuncionAssert(this->SQLGetDescRecW != NULL, _TSA("SQLGetDescRecW"));
	this->SQLGetDiagFieldW = (SQLGetDiagFieldW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDiagFieldW");						SALibraryFuncionAssert(this->SQLGetDiagFieldW != NULL, _TSA("SQLGetDiagFieldW"));
	this->SQLGetDiagRecW = (SQLGetDiagRecW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetDiagRecW");				SALibraryFuncionAssert(this->SQLGetDiagRecW != NULL, _TSA("SQLGetDiagRecW"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetEnvAttr");				SALibraryFuncionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetFunctions");			SALibraryFuncionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfoW = (SQLGetInfoW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetInfoW");						SALibraryFuncionAssert(this->SQLGetInfoW != NULL, _TSA("SQLGetInfoW"));
	this->SQLGetStmtAttrW = (SQLGetStmtAttrW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetStmtAttrW");				SALibraryFuncionAssert(this->SQLGetStmtAttrW != NULL, _TSA("SQLGetStmtAttrW"));
	this->SQLGetTypeInfoW = (SQLGetTypeInfoW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLGetTypeInfoW");				SALibraryFuncionAssert(this->SQLGetTypeInfoW != NULL, _TSA("SQLGetTypeInfoW"));
	this->SQLMoreResults = (SQLMoreResults_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLMoreResults");				SALibraryFuncionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSqlW = (SQLNativeSqlW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNativeSqlW");				SALibraryFuncionAssert(this->SQLNativeSqlW != NULL, _TSA("SQLNativeSqlW"));
	this->SQLNumParams = (SQLNumParams_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNumParams");					SALibraryFuncionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLNumResultCols");			SALibraryFuncionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLParamData");					SALibraryFuncionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLParamOptions");			SALibraryFuncionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepareW = (SQLPrepareW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPrepareW");						SALibraryFuncionAssert(this->SQLPrepareW != NULL, _TSA("SQLPrepareW"));
	this->SQLPrimaryKeysW = (SQLPrimaryKeysW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPrimaryKeysW");						SALibraryFuncionAssert(this->SQLPrimaryKeysW != NULL, _TSA("SQLPrimaryKeysW"));
	this->SQLProcedureColumnsW = (SQLProcedureColumnsW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLProcedureColumnsW");	SALibraryFuncionAssert(this->SQLProcedureColumnsW != NULL, _TSA("SQLProcedureColumnsW"));
	this->SQLProceduresW = (SQLProceduresW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLProceduresW");				SALibraryFuncionAssert(this->SQLProceduresW != NULL, _TSA("SQLProceduresW"));
	this->SQLPutData = (SQLPutData_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLPutData");						SALibraryFuncionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLRowCount");					SALibraryFuncionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttrW = (SQLSetConnectAttrW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetConnectAttrW");		SALibraryFuncionAssert(this->SQLSetConnectAttrW != NULL, _TSA("SQLSetConnectAttrW"));
	this->SQLSetConnectOptionW = (SQLSetConnectOptionW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetConnectOptionW");	SALibraryFuncionAssert(this->SQLSetConnectOptionW != NULL, _TSA("SQLSetConnectOptionW"));
	this->SQLSetCursorNameW = (SQLSetCursorNameW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetCursorNameW");			SALibraryFuncionAssert(this->SQLSetCursorNameW != NULL, _TSA("SQLSetCursorNameW"));
	this->SQLSetDescFieldW = (SQLSetDescFieldW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetDescFieldW");			SALibraryFuncionAssert(this->SQLSetDescFieldW != NULL, _TSA("SQLSetDescFieldW"));
	this->SQLSetDescRec = (SQLSetDescRec_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetDescRec");				SALibraryFuncionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetEnvAttr");				SALibraryFuncionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetPos = (SQLSetPos_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetPos");						SALibraryFuncionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetScrollOptions = (SQLSetScrollOptions_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetScrollOptions");	SALibraryFuncionAssert(this->SQLSetScrollOptions != NULL, _TSA("SQLSetScrollOptions"));
	this->SQLSetStmtAttrW = (SQLSetStmtAttrW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSetStmtAttrW");				SALibraryFuncionAssert(this->SQLSetStmtAttrW != NULL, _TSA("SQLSetStmtAttrW"));
	this->SQLSpecialColumnsW = (SQLSpecialColumnsW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLSpecialColumnsW");		SALibraryFuncionAssert(this->SQLSpecialColumnsW != NULL, _TSA("SQLSpecialColumnsW"));
	this->SQLStatisticsW = (SQLStatisticsW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLStatisticsW");				SALibraryFuncionAssert(this->SQLStatisticsW != NULL, _TSA("SQLStatisticsW"));
	this->SQLTablePrivilegesW = (SQLTablePrivilegesW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLTablePrivilegesW");		SALibraryFuncionAssert(this->SQLTablePrivilegesW != NULL, _TSA("SQLTablePrivilegesW"));
	this->SQLTablesW = (SQLTablesW_t)::GetProcAddress((HMODULE)m_hLibrary, "SQLTablesW");						SALibraryFuncionAssert(this->SQLTablesW != NULL, _TSA("SQLTablesW"));

	this->OpenSqlFilestream = (OpenSqlFilestream_t)::GetProcAddress((HMODULE)m_hLibrary, "OpenSqlFilestream");
}

/*virtual */
void ssNCliAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLNCLI.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sssNCliDLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, _TSA(""), (const SAChar*)sLibsList);

		try
		{
			m_nDLLVersionLoaded = ::SAGetFileVersionFromString(sLibName);
		}
		catch (SAException&)
		{
			// DO NOTHING
		}

		if (!sLibName.CompareNoCase(_TSA("sqlsrv32.dll")))
			osDriver = true;

		LoadAPI();
	}

	if (!m_hevn)
		InitEnv();
}

/*virtual */
void ssNCliAPI::UnInitializeClient(const SAPI* pSAPI)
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



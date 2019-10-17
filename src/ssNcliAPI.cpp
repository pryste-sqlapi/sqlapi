// odbcAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"

#define _SQLNCLI_ODBC_ 1

#include <ssNcliAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar* g_sssNCliDLLNames = _TSA("msodbcsql17.dll;msodbcsql13.dll;msodbcsql11.dll;sqlncli11.dll;sqlncli10.dll;sqlncli.dll;sqlsrv32.dll");
#else
static const SAChar* g_sssNCliDLLNames = _TSA("libmsodbcsql" SHARED_OBJ_EXT);
#endif

//////////////////////////////////////////////////////////////////////
// ssNCliAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void ssNCliAPI::LoadAPI()
{
	this->SQLAllocHandle = (SQLAllocHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocHandle");				SALibraryFuncionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLBindCol = (SQLBindCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindCol");						SALibraryFuncionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)SALoadLibraryFunction(m_hLibrary, "SQLBindParameter");			SALibraryFuncionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnectW = (SQLBrowseConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLBrowseConnectW");			SALibraryFuncionAssert(this->SQLBrowseConnectW != NULL, _TSA("SQLBrowseConnectW"));
	this->SQLBulkOperations = (SQLBulkOperations_t)SALoadLibraryFunction(m_hLibrary, "SQLBulkOperations");		SALibraryFuncionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel = (SQLCancel_t)SALoadLibraryFunction(m_hLibrary, "SQLCancel");						SALibraryFuncionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)SALoadLibraryFunction(m_hLibrary, "SQLCloseCursor");				SALibraryFuncionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttributeW = (SQLColAttributeW_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttributeW");				SALibraryFuncionAssert(this->SQLColAttributeW != NULL, _TSA("SQLColAttributeW"));
	this->SQLColumnPrivilegesW = (SQLColumnPrivilegesW_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnPrivilegesW");				SALibraryFuncionAssert(this->SQLColumnPrivilegesW != NULL, _TSA("SQLColumnPrivilegesW"));
	this->SQLColumnsW = (SQLColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnsW");				SALibraryFuncionAssert(this->SQLColumnsW != NULL, _TSA("SQLColumnsW"));
	this->SQLConnectW = (SQLConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLConnectW");				SALibraryFuncionAssert(this->SQLConnectW != NULL, _TSA("SQLConnectW"));
	this->SQLCopyDesc = (SQLCopyDesc_t)SALoadLibraryFunction(m_hLibrary, "SQLCopyDesc");					SALibraryFuncionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDescribeColW = (SQLDescribeColW_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeColW");				SALibraryFuncionAssert(this->SQLDescribeColW != NULL, _TSA("SQLDescribeColW"));
	this->SQLDescribeParam = (SQLDescribeParam_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeParam");			SALibraryFuncionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect = (SQLDisconnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDisconnect");				SALibraryFuncionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnectW = (SQLDriverConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLDriverConnectW");			SALibraryFuncionAssert(this->SQLDriverConnectW != NULL, _TSA("SQLDriverConnectW"));
	this->SQLEndTran = (SQLEndTran_t)SALoadLibraryFunction(m_hLibrary, "SQLEndTran");						SALibraryFuncionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLExecDirectW = (SQLExecDirectW_t)SALoadLibraryFunction(m_hLibrary, "SQLExecDirectW");						SALibraryFuncionAssert(this->SQLExecDirectW != NULL, _TSA("SQLExecDirectW"));
	this->SQLExecute = (SQLExecute_t)SALoadLibraryFunction(m_hLibrary, "SQLExecute");						SALibraryFuncionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedFetch");			SALibraryFuncionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLFetch");							SALibraryFuncionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)SALoadLibraryFunction(m_hLibrary, "SQLFetchScroll");				SALibraryFuncionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeysW = (SQLForeignKeysW_t)SALoadLibraryFunction(m_hLibrary, "SQLForeignKeysW");				SALibraryFuncionAssert(this->SQLForeignKeysW != NULL, _TSA("SQLForeignKeysW"));
	this->SQLFreeHandle = (SQLFreeHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeHandle");				SALibraryFuncionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeStmt");					SALibraryFuncionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttrW = (SQLGetConnectAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectAttrW");		SALibraryFuncionAssert(this->SQLGetConnectAttrW != NULL, _TSA("SQLGetConnectAttrW"));
	this->SQLGetConnectOptionW = (SQLGetConnectOptionW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectOptionW");		SALibraryFuncionAssert(this->SQLGetConnectOptionW != NULL, _TSA("SQLGetConnectOptionW"));
	this->SQLGetCursorNameW = (SQLGetCursorNameW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetCursorNameW");		SALibraryFuncionAssert(this->SQLGetCursorNameW != NULL, _TSA("SQLGetCursorNameW"));
	this->SQLGetData = (SQLGetData_t)SALoadLibraryFunction(m_hLibrary, "SQLGetData");						SALibraryFuncionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescFieldW = (SQLGetDescFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescFieldW");						SALibraryFuncionAssert(this->SQLGetDescFieldW != NULL, _TSA("SQLGetDescFieldW"));
	this->SQLGetDescRecW = (SQLGetDescRecW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescRecW");						SALibraryFuncionAssert(this->SQLGetDescRecW != NULL, _TSA("SQLGetDescRecW"));
	this->SQLGetDiagFieldW = (SQLGetDiagFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagFieldW");						SALibraryFuncionAssert(this->SQLGetDiagFieldW != NULL, _TSA("SQLGetDiagFieldW"));
	this->SQLGetDiagRecW = (SQLGetDiagRecW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagRecW");				SALibraryFuncionAssert(this->SQLGetDiagRecW != NULL, _TSA("SQLGetDiagRecW"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetEnvAttr");				SALibraryFuncionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)SALoadLibraryFunction(m_hLibrary, "SQLGetFunctions");			SALibraryFuncionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfoW = (SQLGetInfoW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetInfoW");						SALibraryFuncionAssert(this->SQLGetInfoW != NULL, _TSA("SQLGetInfoW"));
	this->SQLGetStmtAttrW = (SQLGetStmtAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtAttrW");				SALibraryFuncionAssert(this->SQLGetStmtAttrW != NULL, _TSA("SQLGetStmtAttrW"));
	this->SQLGetTypeInfoW = (SQLGetTypeInfoW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetTypeInfoW");				SALibraryFuncionAssert(this->SQLGetTypeInfoW != NULL, _TSA("SQLGetTypeInfoW"));
	this->SQLMoreResults = (SQLMoreResults_t)SALoadLibraryFunction(m_hLibrary, "SQLMoreResults");				SALibraryFuncionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSqlW = (SQLNativeSqlW_t)SALoadLibraryFunction(m_hLibrary, "SQLNativeSqlW");				SALibraryFuncionAssert(this->SQLNativeSqlW != NULL, _TSA("SQLNativeSqlW"));
	this->SQLNumParams = (SQLNumParams_t)SALoadLibraryFunction(m_hLibrary, "SQLNumParams");					SALibraryFuncionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)SALoadLibraryFunction(m_hLibrary, "SQLNumResultCols");			SALibraryFuncionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)SALoadLibraryFunction(m_hLibrary, "SQLParamData");					SALibraryFuncionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLParamOptions");			SALibraryFuncionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepareW = (SQLPrepareW_t)SALoadLibraryFunction(m_hLibrary, "SQLPrepareW");						SALibraryFuncionAssert(this->SQLPrepareW != NULL, _TSA("SQLPrepareW"));
	this->SQLPrimaryKeysW = (SQLPrimaryKeysW_t)SALoadLibraryFunction(m_hLibrary, "SQLPrimaryKeysW");						SALibraryFuncionAssert(this->SQLPrimaryKeysW != NULL, _TSA("SQLPrimaryKeysW"));
	this->SQLProcedureColumnsW = (SQLProcedureColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedureColumnsW");	SALibraryFuncionAssert(this->SQLProcedureColumnsW != NULL, _TSA("SQLProcedureColumnsW"));
	this->SQLProceduresW = (SQLProceduresW_t)SALoadLibraryFunction(m_hLibrary, "SQLProceduresW");				SALibraryFuncionAssert(this->SQLProceduresW != NULL, _TSA("SQLProceduresW"));
	this->SQLPutData = (SQLPutData_t)SALoadLibraryFunction(m_hLibrary, "SQLPutData");						SALibraryFuncionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)SALoadLibraryFunction(m_hLibrary, "SQLRowCount");					SALibraryFuncionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttrW = (SQLSetConnectAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectAttrW");		SALibraryFuncionAssert(this->SQLSetConnectAttrW != NULL, _TSA("SQLSetConnectAttrW"));
	this->SQLSetConnectOptionW = (SQLSetConnectOptionW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectOptionW");	SALibraryFuncionAssert(this->SQLSetConnectOptionW != NULL, _TSA("SQLSetConnectOptionW"));
	this->SQLSetCursorNameW = (SQLSetCursorNameW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetCursorNameW");			SALibraryFuncionAssert(this->SQLSetCursorNameW != NULL, _TSA("SQLSetCursorNameW"));
	this->SQLSetDescFieldW = (SQLSetDescFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescFieldW");			SALibraryFuncionAssert(this->SQLSetDescFieldW != NULL, _TSA("SQLSetDescFieldW"));
	this->SQLSetDescRec = (SQLSetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescRec");				SALibraryFuncionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetEnvAttr");				SALibraryFuncionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetPos = (SQLSetPos_t)SALoadLibraryFunction(m_hLibrary, "SQLSetPos");						SALibraryFuncionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetScrollOptions = (SQLSetScrollOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLSetScrollOptions");	SALibraryFuncionAssert(this->SQLSetScrollOptions != NULL, _TSA("SQLSetScrollOptions"));
	this->SQLSetStmtAttrW = (SQLSetStmtAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtAttrW");				SALibraryFuncionAssert(this->SQLSetStmtAttrW != NULL, _TSA("SQLSetStmtAttrW"));
	this->SQLSpecialColumnsW = (SQLSpecialColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLSpecialColumnsW");		SALibraryFuncionAssert(this->SQLSpecialColumnsW != NULL, _TSA("SQLSpecialColumnsW"));
	this->SQLStatisticsW = (SQLStatisticsW_t)SALoadLibraryFunction(m_hLibrary, "SQLStatisticsW");				SALibraryFuncionAssert(this->SQLStatisticsW != NULL, _TSA("SQLStatisticsW"));
	this->SQLTablePrivilegesW = (SQLTablePrivilegesW_t)SALoadLibraryFunction(m_hLibrary, "SQLTablePrivilegesW");		SALibraryFuncionAssert(this->SQLTablePrivilegesW != NULL, _TSA("SQLTablePrivilegesW"));
	this->SQLTablesW = (SQLTablesW_t)SALoadLibraryFunction(m_hLibrary, "SQLTablesW");						SALibraryFuncionAssert(this->SQLTablesW != NULL, _TSA("SQLTablesW"));

#ifdef SQLAPI_WINDOWS
	this->OpenSqlFilestream = (OpenSqlFilestream_t)SALoadLibraryFunction(m_hLibrary, "OpenSqlFilestream");
#endif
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

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, _TSA(""), (const SAChar*)sLibsList);

#ifdef SQLAPI_WINDOWS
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
#endif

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
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

ssNCliAPI::ssNCliAPI()
{
	m_hLibrary = NULL;
	m_hevn = SQL_NULL_HENV;

	ResetAPI();
}

/*virtual */
long ssNCliAPI::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

#define SA_MAX_MESSAGE_LENGTH	4096

void ssNCliAPI::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	Check(SAString(), return_code, HandleType, Handle);
}

void ssNCliAPI::Check(
	const SAString& sCommandText,
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	if (return_code == SQL_SUCCESS)
		return;

	if (return_code == SQL_SUCCESS_WITH_INFO)
		return;

	SQLWCHAR Sqlstate[5 + 1];
	SQLINTEGER NativeError = SQLINTEGER(0), NativeError2;
	SQLWCHAR szMsg[SA_MAX_MESSAGE_LENGTH + 1];
	SAString sMsg, s;
	SQLSMALLINT TextLength;

	SQLSMALLINT i = SQLSMALLINT(1);
	SQLRETURN rc;
	SAException* pNested = NULL;

	do
	{
		Sqlstate[0] = '\0';
		szMsg[0] = '\0';

		rc = this->SQLGetDiagRecW(HandleType, Handle,
			i++, Sqlstate, &NativeError2,
			szMsg, SA_MAX_MESSAGE_LENGTH, &TextLength);

		if (SQL_SUCCESS == rc || SQL_SUCCESS_WITH_INFO == rc)
		{
			if (sMsg.GetLength() > 0)
				pNested = new SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMsg);

			NativeError = NativeError2;

			sMsg = SQLWCHAR2String(s, Sqlstate);
			sMsg += _TSA(" ");
			sMsg += SQLWCHAR2String(s, szMsg);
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

void ssNCliAPI::ResetAPI()
{
	this->osDriver = false;

	m_nDLLVersionLoaded = 0l;

	this->SQLAllocHandle = NULL;
	this->SQLBindCol = NULL;
	this->SQLBindParameter = NULL;
	this->SQLBrowseConnectW = NULL;
	this->SQLBulkOperations = NULL;
	this->SQLCancel = NULL;
	this->SQLCloseCursor = NULL;
	this->SQLColAttributeW = NULL;
	this->SQLColumnPrivilegesW = NULL;
	this->SQLColumnsW = NULL;
	this->SQLConnectW = NULL;
	this->SQLCopyDesc = NULL;
	this->SQLDescribeColW = NULL;
	this->SQLDescribeParam = NULL;
	this->SQLDisconnect = NULL;
	this->SQLDriverConnectW = NULL;
	this->SQLEndTran = NULL;
	this->SQLExecDirectW = NULL;
	this->SQLExecute = NULL;
	this->SQLExtendedFetch = NULL;
	this->SQLFetch = NULL;
	this->SQLFetchScroll = NULL;
	this->SQLForeignKeysW = NULL;
	this->SQLFreeHandle = NULL;
	this->SQLFreeStmt = NULL;
	this->SQLGetConnectAttrW = NULL;
	this->SQLGetConnectOptionW = NULL;
	this->SQLGetCursorNameW = NULL;
	this->SQLGetData = NULL;
	this->SQLGetDescFieldW = NULL;
	this->SQLGetDescRecW = NULL;
	this->SQLGetDiagFieldW = NULL;
	this->SQLGetDiagRecW = NULL;
	this->SQLGetEnvAttr = NULL;
	this->SQLGetFunctions = NULL;
	this->SQLGetInfoW = NULL;
	this->SQLGetStmtAttrW = NULL;
	this->SQLGetTypeInfoW = NULL;
	this->SQLMoreResults = NULL;
	this->SQLNativeSqlW = NULL;
	this->SQLNumParams = NULL;
	this->SQLNumResultCols = NULL;
	this->SQLParamData = NULL;
	this->SQLParamOptions = NULL;
	this->SQLPrepareW = NULL;
	this->SQLPrimaryKeysW = NULL;
	this->SQLProcedureColumnsW = NULL;
	this->SQLProceduresW = NULL;
	this->SQLPutData = NULL;
	this->SQLRowCount = NULL;
	this->SQLSetConnectAttrW = NULL;
	this->SQLSetConnectOptionW = NULL;
	this->SQLSetCursorNameW = NULL;
	this->SQLSetDescFieldW = NULL;
	this->SQLSetDescRec = NULL;
	this->SQLSetEnvAttr = NULL;
	this->SQLSetPos = NULL;
	this->SQLSetScrollOptions = NULL;
	this->SQLSetStmtAttrW = NULL;
	this->SQLSpecialColumnsW = NULL;
	this->SQLStatisticsW = NULL;
	this->SQLTablePrivilegesW = NULL;
	this->SQLTablesW = NULL;

#ifdef SQLAPI_WINDOWS
	this->OpenSqlFilestream = NULL;
#endif
}

void ssNCliAPI::InitEnv()
{
	assert(!m_hevn);
	Check(this->SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hevn), SQL_HANDLE_ENV, m_hevn);
	assert(m_hevn);
}

void ssNCliAPI::UnInitEnv()
{
	assert(m_hevn);
	Check(this->SQLFreeHandle(SQL_HANDLE_ENV, m_hevn), SQL_HANDLE_ENV, m_hevn);
	m_hevn = SQL_NULL_HENV;
}

/*static */
SAString& ssNCliAPI::SQLWCHAR2String(SAString& dst, const SQLWCHAR* szSrc, size_t nSrcLen/* = SIZE_MAX*/)
{
#ifdef SQLAPI_WINDOWS
	dst = SAString(szSrc, SIZE_MAX == nSrcLen ? wcslen(szSrc) : nSrcLen);
#else // !SQLAPI_WINDOWS
	dst.SetUTF16Chars(szSrc, nSrcLen);
#endif
	return dst;
}

// odbcAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"

#define _SQLNCLI_ODBC_ 1

#include <ssNcliAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar* g_sssNCliDLLNames = _TSA("msodbcsql18.dll;msodbcsql17.dll;msodbcsql13.dll;msodbcsql11.dll;sqlncli11.dll;sqlncli10.dll;sqlncli.dll;sqlsrv32.dll");
#else
static const SAChar* g_sssNCliDLLNames =
#if defined(SQLAPI_OSX)
_TSA("libmsodbcsql.18" SHARED_OBJ_EXT ":libmsodbcsql.17" SHARED_OBJ_EXT
#else
	_TSA("libmsodbcsql-18" SHARED_OBJ_EXT ":libmsodbcsql-17" SHARED_OBJ_EXT
#endif
		":libmsodbcsql" SHARED_OBJ_EXT);
#endif

// For some old headers
#ifndef SQL_OV_ODBC3_80
#define SQL_OV_ODBC3_80                         380UL
#endif

//////////////////////////////////////////////////////////////////////
// ssNCliAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void ssNCliAPI::LoadAPI()
{
	this->SQLAllocHandle = (SQLAllocHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLAllocHandle");				SALibraryFunctionAssert(this->SQLAllocHandle != NULL, _TSA("SQLAllocHandle"));
	this->SQLBindCol = (SQLBindCol_t)SALoadLibraryFunction(m_hLibrary, "SQLBindCol");						SALibraryFunctionAssert(this->SQLBindCol != NULL, _TSA("SQLBindCol"));
	this->SQLBindParameter = (SQLBindParameter_t)SALoadLibraryFunction(m_hLibrary, "SQLBindParameter");			SALibraryFunctionAssert(this->SQLBindParameter != NULL, _TSA("SQLBindParameter"));
	this->SQLBrowseConnectW = (SQLBrowseConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLBrowseConnectW");
	this->SQLBulkOperations = (SQLBulkOperations_t)SALoadLibraryFunction(m_hLibrary, "SQLBulkOperations");		SALibraryFunctionAssert(this->SQLBulkOperations != NULL, _TSA("SQLBulkOperations"));
	this->SQLCancel = (SQLCancel_t)SALoadLibraryFunction(m_hLibrary, "SQLCancel");						SALibraryFunctionAssert(this->SQLCancel != NULL, _TSA("SQLCancel"));
	this->SQLCloseCursor = (SQLCloseCursor_t)SALoadLibraryFunction(m_hLibrary, "SQLCloseCursor");				SALibraryFunctionAssert(this->SQLCloseCursor != NULL, _TSA("SQLCloseCursor"));
	this->SQLColAttributeW = (SQLColAttributeW_t)SALoadLibraryFunction(m_hLibrary, "SQLColAttributeW");				SALibraryFunctionAssert(this->SQLColAttributeW != NULL, _TSA("SQLColAttributeW"));
	this->SQLColumnPrivilegesW = (SQLColumnPrivilegesW_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnPrivilegesW");				SALibraryFunctionAssert(this->SQLColumnPrivilegesW != NULL, _TSA("SQLColumnPrivilegesW"));
	this->SQLColumnsW = (SQLColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLColumnsW");				SALibraryFunctionAssert(this->SQLColumnsW != NULL, _TSA("SQLColumnsW"));
	this->SQLConnectW = (SQLConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLConnectW");				SALibraryFunctionAssert(this->SQLConnectW != NULL, _TSA("SQLConnectW"));
	this->SQLCopyDesc = (SQLCopyDesc_t)SALoadLibraryFunction(m_hLibrary, "SQLCopyDesc");					SALibraryFunctionAssert(this->SQLCopyDesc != NULL, _TSA("SQLCopyDesc"));
	this->SQLDescribeColW = (SQLDescribeColW_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeColW");				SALibraryFunctionAssert(this->SQLDescribeColW != NULL, _TSA("SQLDescribeColW"));
	this->SQLDescribeParam = (SQLDescribeParam_t)SALoadLibraryFunction(m_hLibrary, "SQLDescribeParam");			SALibraryFunctionAssert(this->SQLDescribeParam != NULL, _TSA("SQLDescribeParam"));
	this->SQLDisconnect = (SQLDisconnect_t)SALoadLibraryFunction(m_hLibrary, "SQLDisconnect");				SALibraryFunctionAssert(this->SQLDisconnect != NULL, _TSA("SQLDisconnect"));
	this->SQLDriverConnectW = (SQLDriverConnectW_t)SALoadLibraryFunction(m_hLibrary, "SQLDriverConnectW");			SALibraryFunctionAssert(this->SQLDriverConnectW != NULL, _TSA("SQLDriverConnectW"));
	this->SQLEndTran = (SQLEndTran_t)SALoadLibraryFunction(m_hLibrary, "SQLEndTran");						SALibraryFunctionAssert(this->SQLEndTran != NULL, _TSA("SQLEndTran"));
	this->SQLExecDirectW = (SQLExecDirectW_t)SALoadLibraryFunction(m_hLibrary, "SQLExecDirectW");						SALibraryFunctionAssert(this->SQLExecDirectW != NULL, _TSA("SQLExecDirectW"));
	this->SQLExecute = (SQLExecute_t)SALoadLibraryFunction(m_hLibrary, "SQLExecute");						SALibraryFunctionAssert(this->SQLExecute != NULL, _TSA("SQLExecute"));
	this->SQLExtendedFetch = (SQLExtendedFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLExtendedFetch");			SALibraryFunctionAssert(this->SQLExtendedFetch != NULL, _TSA("SQLExtendedFetch"));
	this->SQLFetch = (SQLFetch_t)SALoadLibraryFunction(m_hLibrary, "SQLFetch");							SALibraryFunctionAssert(this->SQLFetch != NULL, _TSA("SQLFetch"));
	this->SQLFetchScroll = (SQLFetchScroll_t)SALoadLibraryFunction(m_hLibrary, "SQLFetchScroll");				SALibraryFunctionAssert(this->SQLFetchScroll != NULL, _TSA("SQLFetchScroll"));
	this->SQLForeignKeysW = (SQLForeignKeysW_t)SALoadLibraryFunction(m_hLibrary, "SQLForeignKeysW");				SALibraryFunctionAssert(this->SQLForeignKeysW != NULL, _TSA("SQLForeignKeysW"));
	this->SQLFreeHandle = (SQLFreeHandle_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeHandle");				SALibraryFunctionAssert(this->SQLFreeHandle != NULL, _TSA("SQLFreeHandle"));
	this->SQLFreeStmt = (SQLFreeStmt_t)SALoadLibraryFunction(m_hLibrary, "SQLFreeStmt");					SALibraryFunctionAssert(this->SQLFreeStmt != NULL, _TSA("SQLFreeStmt"));
	this->SQLGetConnectAttrW = (SQLGetConnectAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectAttrW");		SALibraryFunctionAssert(this->SQLGetConnectAttrW != NULL, _TSA("SQLGetConnectAttrW"));
	this->SQLGetConnectOptionW = (SQLGetConnectOptionW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetConnectOptionW");		SALibraryFunctionAssert(this->SQLGetConnectOptionW != NULL, _TSA("SQLGetConnectOptionW"));
	this->SQLGetCursorNameW = (SQLGetCursorNameW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetCursorNameW");		SALibraryFunctionAssert(this->SQLGetCursorNameW != NULL, _TSA("SQLGetCursorNameW"));
	this->SQLGetData = (SQLGetData_t)SALoadLibraryFunction(m_hLibrary, "SQLGetData");						SALibraryFunctionAssert(this->SQLGetData != NULL, _TSA("SQLGetData"));
	this->SQLGetDescFieldW = (SQLGetDescFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescFieldW");						SALibraryFunctionAssert(this->SQLGetDescFieldW != NULL, _TSA("SQLGetDescFieldW"));
	this->SQLGetDescRecW = (SQLGetDescRecW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDescRecW");						SALibraryFunctionAssert(this->SQLGetDescRecW != NULL, _TSA("SQLGetDescRecW"));
	this->SQLGetDiagFieldW = (SQLGetDiagFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagFieldW");						SALibraryFunctionAssert(this->SQLGetDiagFieldW != NULL, _TSA("SQLGetDiagFieldW"));
	this->SQLGetDiagRecW = (SQLGetDiagRecW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetDiagRecW");				SALibraryFunctionAssert(this->SQLGetDiagRecW != NULL, _TSA("SQLGetDiagRecW"));
	this->SQLGetEnvAttr = (SQLGetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLGetEnvAttr");				SALibraryFunctionAssert(this->SQLGetEnvAttr != NULL, _TSA("SQLGetEnvAttr"));
	this->SQLGetFunctions = (SQLGetFunctions_t)SALoadLibraryFunction(m_hLibrary, "SQLGetFunctions");			SALibraryFunctionAssert(this->SQLGetFunctions != NULL, _TSA("SQLGetFunctions"));
	this->SQLGetInfoW = (SQLGetInfoW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetInfoW");						SALibraryFunctionAssert(this->SQLGetInfoW != NULL, _TSA("SQLGetInfoW"));
	this->SQLGetStmtAttrW = (SQLGetStmtAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetStmtAttrW");				SALibraryFunctionAssert(this->SQLGetStmtAttrW != NULL, _TSA("SQLGetStmtAttrW"));
	this->SQLGetTypeInfoW = (SQLGetTypeInfoW_t)SALoadLibraryFunction(m_hLibrary, "SQLGetTypeInfoW");				SALibraryFunctionAssert(this->SQLGetTypeInfoW != NULL, _TSA("SQLGetTypeInfoW"));
	this->SQLMoreResults = (SQLMoreResults_t)SALoadLibraryFunction(m_hLibrary, "SQLMoreResults");				SALibraryFunctionAssert(this->SQLMoreResults != NULL, _TSA("SQLMoreResults"));
	this->SQLNativeSqlW = (SQLNativeSqlW_t)SALoadLibraryFunction(m_hLibrary, "SQLNativeSqlW");				SALibraryFunctionAssert(this->SQLNativeSqlW != NULL, _TSA("SQLNativeSqlW"));
	this->SQLNumParams = (SQLNumParams_t)SALoadLibraryFunction(m_hLibrary, "SQLNumParams");					SALibraryFunctionAssert(this->SQLNumParams != NULL, _TSA("SQLNumParams"));
	this->SQLNumResultCols = (SQLNumResultCols_t)SALoadLibraryFunction(m_hLibrary, "SQLNumResultCols");			SALibraryFunctionAssert(this->SQLNumResultCols != NULL, _TSA("SQLNumResultCols"));
	this->SQLParamData = (SQLParamData_t)SALoadLibraryFunction(m_hLibrary, "SQLParamData");					SALibraryFunctionAssert(this->SQLParamData != NULL, _TSA("SQLParamData"));
	this->SQLParamOptions = (SQLParamOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLParamOptions");			SALibraryFunctionAssert(this->SQLParamOptions != NULL, _TSA("SQLParamOptions"));
	this->SQLPrepareW = (SQLPrepareW_t)SALoadLibraryFunction(m_hLibrary, "SQLPrepareW");						SALibraryFunctionAssert(this->SQLPrepareW != NULL, _TSA("SQLPrepareW"));
	this->SQLPrimaryKeysW = (SQLPrimaryKeysW_t)SALoadLibraryFunction(m_hLibrary, "SQLPrimaryKeysW");						SALibraryFunctionAssert(this->SQLPrimaryKeysW != NULL, _TSA("SQLPrimaryKeysW"));
	this->SQLProcedureColumnsW = (SQLProcedureColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLProcedureColumnsW");	SALibraryFunctionAssert(this->SQLProcedureColumnsW != NULL, _TSA("SQLProcedureColumnsW"));
	this->SQLProceduresW = (SQLProceduresW_t)SALoadLibraryFunction(m_hLibrary, "SQLProceduresW");				SALibraryFunctionAssert(this->SQLProceduresW != NULL, _TSA("SQLProceduresW"));
	this->SQLPutData = (SQLPutData_t)SALoadLibraryFunction(m_hLibrary, "SQLPutData");						SALibraryFunctionAssert(this->SQLPutData != NULL, _TSA("SQLPutData"));
	this->SQLRowCount = (SQLRowCount_t)SALoadLibraryFunction(m_hLibrary, "SQLRowCount");					SALibraryFunctionAssert(this->SQLRowCount != NULL, _TSA("SQLRowCount"));
	this->SQLSetConnectAttrW = (SQLSetConnectAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectAttrW");		SALibraryFunctionAssert(this->SQLSetConnectAttrW != NULL, _TSA("SQLSetConnectAttrW"));
	this->SQLSetConnectOptionW = (SQLSetConnectOptionW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetConnectOptionW");	SALibraryFunctionAssert(this->SQLSetConnectOptionW != NULL, _TSA("SQLSetConnectOptionW"));
	this->SQLSetCursorNameW = (SQLSetCursorNameW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetCursorNameW");			SALibraryFunctionAssert(this->SQLSetCursorNameW != NULL, _TSA("SQLSetCursorNameW"));
	this->SQLSetDescFieldW = (SQLSetDescFieldW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescFieldW");			SALibraryFunctionAssert(this->SQLSetDescFieldW != NULL, _TSA("SQLSetDescFieldW"));
	this->SQLSetDescRec = (SQLSetDescRec_t)SALoadLibraryFunction(m_hLibrary, "SQLSetDescRec");				SALibraryFunctionAssert(this->SQLSetDescRec != NULL, _TSA("SQLSetDescRec"));
	this->SQLSetEnvAttr = (SQLSetEnvAttr_t)SALoadLibraryFunction(m_hLibrary, "SQLSetEnvAttr");				SALibraryFunctionAssert(this->SQLSetEnvAttr != NULL, _TSA("SQLSetEnvAttr"));
	this->SQLSetPos = (SQLSetPos_t)SALoadLibraryFunction(m_hLibrary, "SQLSetPos");						SALibraryFunctionAssert(this->SQLSetPos != NULL, _TSA("SQLSetPos"));
	this->SQLSetScrollOptions = (SQLSetScrollOptions_t)SALoadLibraryFunction(m_hLibrary, "SQLSetScrollOptions");	SALibraryFunctionAssert(this->SQLSetScrollOptions != NULL, _TSA("SQLSetScrollOptions"));
	this->SQLSetStmtAttrW = (SQLSetStmtAttrW_t)SALoadLibraryFunction(m_hLibrary, "SQLSetStmtAttrW");				SALibraryFunctionAssert(this->SQLSetStmtAttrW != NULL, _TSA("SQLSetStmtAttrW"));
	this->SQLSpecialColumnsW = (SQLSpecialColumnsW_t)SALoadLibraryFunction(m_hLibrary, "SQLSpecialColumnsW");		SALibraryFunctionAssert(this->SQLSpecialColumnsW != NULL, _TSA("SQLSpecialColumnsW"));
	this->SQLStatisticsW = (SQLStatisticsW_t)SALoadLibraryFunction(m_hLibrary, "SQLStatisticsW");				SALibraryFunctionAssert(this->SQLStatisticsW != NULL, _TSA("SQLStatisticsW"));
	this->SQLTablePrivilegesW = (SQLTablePrivilegesW_t)SALoadLibraryFunction(m_hLibrary, "SQLTablePrivilegesW");		SALibraryFunctionAssert(this->SQLTablePrivilegesW != NULL, _TSA("SQLTablePrivilegesW"));
	this->SQLTablesW = (SQLTablesW_t)SALoadLibraryFunction(m_hLibrary, "SQLTablesW");						SALibraryFunctionAssert(this->SQLTablesW != NULL, _TSA("SQLTablesW"));

#ifdef SQLAPI_WINDOWS
	this->OpenSqlFilestream = (OpenSqlFilestream_t)SALoadLibraryFunction(m_hLibrary, "OpenSqlFilestream");
#endif
}

/*virtual */
void ssNCliAPI::InitializeClient(const SAOptions* pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLNCLI.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sssNCliDLLNames;

			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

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
	}

	if (!m_hevn)
		InitEnv(pOptions);
}

/*virtual */
void ssNCliAPI::UnInitializeClient(const SAPI* pSAPI, const SAOptions* /*pOptions*/)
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

ssNCliAPI::ssNCliAPI() : m_hevn(SQL_NULL_HENV), m_hLibrary(NULL)
{
	ResetAPI();
}

/*virtual */
int ssNCliAPI::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

#define SA_MAX_MESSAGE_LENGTH	4096

void ssNCliAPI::SetMessageCallback(ssMsgHandler_t fHandler, void* pAddInfo, SAConnection* pCon/* = NULL*/)
{
	SACriticalSectionScope cs(&m_loaderMutex);

	if (NULL == pCon)
	{
		this->msgCallbackData.fHandler = fHandler;
		this->msgCallbackData.pAddInfo = pAddInfo;
	}
	else if (pCon->isConnected() && SA_SQLServer_Client == pCon->Client())
	{
		ssNCliConnectionHandles* pHCon = (ssNCliConnectionHandles*)pCon->NativeHandles();
		pHCon->msgCallbackData.fHandler = fHandler;
		pHCon->msgCallbackData.pAddInfo = pAddInfo;
	}
}

void ssNCliAPI::Check(
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle)
{
	Check(SAString(), return_code, HandleType, Handle);
}

bool ssNCliAPI::ReadDiagRec(SQLSMALLINT HandleType, SQLHANDLE Handle, SQLSMALLINT i, SQLINTEGER& NativeError, SAString& sCode, SAString& sMsg)
{
	SQLRETURN rc;
	SQLWCHAR Sqlstate[5 + 1];
	SQLWCHAR szMsg[SA_MAX_MESSAGE_LENGTH + 1];
	SQLSMALLINT TextLength;

	rc = this->SQLGetDiagRecW(HandleType, Handle,
		i, Sqlstate, &NativeError,
		szMsg, SA_MAX_MESSAGE_LENGTH, &TextLength);

	sCode.Empty();
	sMsg.Empty();

	if (SQL_SUCCESS == rc || SQL_SUCCESS_WITH_INFO == rc)
	{
		SQLWCHAR2String(sCode, Sqlstate);
		SQLWCHAR2String(sMsg, szMsg);

		return true;
	}

	return false;
}

void ssNCliAPI::Check(
	const SAString& sCommandText,
	SQLRETURN return_code,
	SQLSMALLINT HandleType,
	SQLHANDLE Handle,
	ssMsgHandler_t fMsgHandler/* = NULL*/,
	void* pMsgAddInfo/* = NULL*/)
{
	if (return_code == SQL_SUCCESS)
		return;

	SQLINTEGER NativeError = SQLINTEGER(0), NativeError2;
	SAString sMsg, sCode, sMessage;
	SQLSMALLINT i = SQLSMALLINT(1);

	if (return_code == SQL_SUCCESS_WITH_INFO)
	{
		if (NULL != fMsgHandler)
		{
			while (ReadDiagRec(HandleType, Handle, i++, NativeError, sCode, sMsg))
			{
				fMsgHandler(sCode, sMsg, pMsgAddInfo);
			}
		}

		if (NULL != msgCallbackData.fHandler)
		{
			while (ReadDiagRec(HandleType, Handle, i++, NativeError, sCode, sMsg))
			{
				msgCallbackData.fHandler(sCode, sMsg, msgCallbackData.pAddInfo);
			}
		}

		return;
	}

	SAException* pNested = NULL;

	while (ReadDiagRec(HandleType, Handle, i++, NativeError2, sCode, sMsg))
	{
		if (sMessage.GetLength() > 0)
			pNested = new SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMessage);

		NativeError = NativeError2;
		sMessage = sCode + _TSA(" ") + sMsg;
	}

	if (sMessage.IsEmpty())
	{
		if (!NativeError)
			NativeError = return_code;
		sMessage += _TSA("rc != SQL_SUCCESS");
	}

	throw SAException(pNested, SA_DBMS_API_Error, NativeError, sCommandText, -1, sMessage);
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

void ssNCliAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_MSSQL
	this->SQLAllocHandle = ::SQLAllocHandle;
	this->SQLBindCol = ::SQLBindCol;
	this->SQLBindParameter = ::SQLBindParameter;
	this->SQLBrowseConnectW = ::SQLBrowseConnectW;
	this->SQLBulkOperations = ::SQLBulkOperations;
	this->SQLCancel = ::SQLCancel;
	this->SQLCloseCursor = ::SQLCloseCursor;
	this->SQLColAttributeW = ::SQLColAttributeW;
	this->SQLColumnPrivilegesW = ::SQLColumnPrivilegesW;
	this->SQLColumnsW = ::SQLColumnsW;
	this->SQLConnectW = ::SQLConnectW;
	this->SQLCopyDesc = ::SQLCopyDesc;
	this->SQLDescribeColW = ::SQLDescribeColW;
	this->SQLDescribeParam = ::SQLDescribeParam;
	this->SQLDisconnect = ::SQLDisconnect;
	this->SQLDriverConnectW = ::SQLDriverConnectW;
	this->SQLEndTran = ::SQLEndTran;
	this->SQLExecDirectW = ::SQLExecDirectW;
	this->SQLExecute = ::SQLExecute;
	this->SQLExtendedFetch = ::SQLExtendedFetch;
	this->SQLFetch = ::SQLFetch;
	this->SQLFetchScroll = ::SQLFetchScroll;
	this->SQLForeignKeysW = ::SQLForeignKeysW;
	this->SQLFreeHandle = ::SQLFreeHandle;
	this->SQLFreeStmt = ::SQLFreeStmt;
	this->SQLGetConnectAttrW = ::SQLGetConnectAttrW;
	this->SQLGetConnectOptionW = ::SQLGetConnectOptionW;
	this->SQLGetCursorNameW = ::SQLGetCursorNameW;
	this->SQLGetData = ::SQLGetData;
	this->SQLGetDescFieldW = ::SQLGetDescFieldW;
	this->SQLGetDescRecW = ::SQLGetDescRecW;
	this->SQLGetDiagFieldW = ::SQLGetDiagFieldW;
	this->SQLGetDiagRecW = ::SQLGetDiagRecW;
	this->SQLGetEnvAttr = ::SQLGetEnvAttr;
	this->SQLGetFunctions = ::SQLGetFunctions;
	this->SQLGetInfoW = ::SQLGetInfoW;
	this->SQLGetStmtAttrW = ::SQLGetStmtAttrW;
	this->SQLGetTypeInfoW = ::SQLGetTypeInfoW;
	this->SQLMoreResults = ::SQLMoreResults;
	this->SQLNativeSqlW = ::SQLNativeSqlW;
	this->SQLNumParams = ::SQLNumParams;
	this->SQLNumResultCols = ::SQLNumResultCols;
	this->SQLParamData = ::SQLParamData;
	this->SQLParamOptions = ::SQLParamOptions;
	this->SQLPrepareW = ::SQLPrepareW;
	this->SQLPrimaryKeysW = ::SQLPrimaryKeysW;
	this->SQLProcedureColumnsW = ::SQLProcedureColumnsW;
	this->SQLProceduresW = ::SQLProceduresW;
	this->SQLPutData = ::SQLPutData;
	this->SQLRowCount = ::SQLRowCount;
	this->SQLSetConnectAttrW = ::SQLSetConnectAttrW;
	this->SQLSetConnectOptionW = ::SQLSetConnectOptionW;
	this->SQLSetCursorNameW = ::SQLSetCursorNameW;
	this->SQLSetDescFieldW = ::SQLSetDescFieldW;
	this->SQLSetDescRec = ::SQLSetDescRec;
	this->SQLSetEnvAttr = ::SQLSetEnvAttr;
	this->SQLSetPos = ::SQLSetPos;
	this->SQLSetScrollOptions = ::SQLSetScrollOptions;
	this->SQLSetStmtAttrW = ::SQLSetStmtAttrW;
	this->SQLSpecialColumnsW = ::SQLSpecialColumnsW;
	this->SQLStatisticsW = ::SQLStatisticsW;
	this->SQLTablePrivilegesW = ::SQLTablePrivilegesW;
	this->SQLTablesW = ::SQLTablesW;

#ifdef SQLAPI_WINDOWS
	this->OpenSqlFilestream = ::OpenSqlFilestream;
#endif	
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif
}

void ssNCliAPI::InitEnv(const SAOptions* pOptions)
{
	assert(!m_hevn);
	Check(this->SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &m_hevn), SQL_HANDLE_ENV, m_hevn);
	assert(m_hevn);

	SAString sVersion = pOptions->Option(_TSA("SQL_ATTR_ODBC_VERSION"));
	if (!sVersion.IsEmpty())
	{
		this->SQLSetEnvAttr(m_hevn, SQL_ATTR_ODBC_VERSION,
			0 == sVersion.CompareNoCase(_TSA("SQL_OV_ODBC3")) ? SQLPOINTER(SQL_OV_ODBC3) :
			0 == sVersion.CompareNoCase(_TSA("SQL_OV_ODBC2")) ? SQLPOINTER(SQL_OV_ODBC2) :
			(SQLPOINTER(SQL_OV_ODBC3_80)), 0);
	}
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

void ssNCliAPI::AllocConnectionHandle(SQLHDBC* hdbc)
{
	assert(m_hevn);
	SACriticalSectionScope cs(&m_loaderMutex);
	Check(this->SQLAllocHandle(SQL_HANDLE_DBC, m_hevn, hdbc), SQL_HANDLE_ENV, m_hevn);
}

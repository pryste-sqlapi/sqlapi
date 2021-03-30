// asaAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <asaAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sASADLLNames = _TSA("dbcapi.dll");
#else
#ifndef SHARED_OBJ_SUFFUX
#	if defined(_REENTRANT) || defined(SA_USE_PTHREAD)
#		define SHARED_OBJ_SUFFUX "_r"
#	else
#		define SHARED_OBJ_SUFFUX ""
#	endif
#endif
static const char* g_sASADLLNames = "libdbcapi" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif


//////////////////////////////////////////////////////////////////////
// asaConnectionHandles Class
//////////////////////////////////////////////////////////////////////

asaConnectionHandles::asaConnectionHandles()
{
	pDb = NULL;
}

//////////////////////////////////////////////////////////////////////
// asaCommandHandles Class
//////////////////////////////////////////////////////////////////////

asaCommandHandles::asaCommandHandles()
{
	pStmt = NULL;
}

//////////////////////////////////////////////////////////////////////
// asaAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void asaAPI::LoadAPI()
{
	this->sqlany_init = (sqlany_init_t)SALoadLibraryFunction(m_hLibrary, "sqlany_init"); SALibraryFunctionAssert(this->sqlany_init != NULL, _TSA("sqlany_init"));
	this->sqlany_fini = (sqlany_fini_t)SALoadLibraryFunction(m_hLibrary, "sqlany_fini"); SALibraryFunctionAssert(this->sqlany_fini != NULL, _TSA("sqlany_fini"));
	this->sqlany_new_connection = (sqlany_new_connection_t)SALoadLibraryFunction(m_hLibrary, "sqlany_new_connection"); SALibraryFunctionAssert(this->sqlany_new_connection != NULL, _TSA("sqlany_new_connection"));
	this->sqlany_free_connection = (sqlany_free_connection_t)SALoadLibraryFunction(m_hLibrary, "sqlany_free_connection"); SALibraryFunctionAssert(this->sqlany_free_connection != NULL, _TSA("sqlany_free_connection"));
	this->sqlany_make_connection = (sqlany_make_connection_t)SALoadLibraryFunction(m_hLibrary, "sqlany_make_connection"); SALibraryFunctionAssert(this->sqlany_make_connection != NULL, _TSA("sqlany_make_connection"));
	this->sqlany_connect = (sqlany_connect_t)SALoadLibraryFunction(m_hLibrary, "sqlany_connect"); SALibraryFunctionAssert(this->sqlany_connect != NULL, _TSA("sqlany_connect"));
	this->sqlany_disconnect = (sqlany_disconnect_t)SALoadLibraryFunction(m_hLibrary, "sqlany_disconnect"); SALibraryFunctionAssert(this->sqlany_disconnect != NULL, _TSA("sqlany_disconnect"));
	this->sqlany_execute_immediate = (sqlany_execute_immediate_t)SALoadLibraryFunction(m_hLibrary, "sqlany_execute_immediate"); SALibraryFunctionAssert(this->sqlany_execute_immediate != NULL, _TSA("sqlany_execute_immediate"));
	this->sqlany_prepare = (sqlany_prepare_t)SALoadLibraryFunction(m_hLibrary, "sqlany_prepare"); SALibraryFunctionAssert(this->sqlany_prepare != NULL, _TSA("sqlany_prepare"));
	this->sqlany_free_stmt = (sqlany_free_stmt_t)SALoadLibraryFunction(m_hLibrary, "sqlany_free_stmt"); SALibraryFunctionAssert(this->sqlany_free_stmt != NULL, _TSA("sqlany_free_stmt"));
	this->sqlany_num_params = (sqlany_num_params_t)SALoadLibraryFunction(m_hLibrary, "sqlany_num_params"); SALibraryFunctionAssert(this->sqlany_num_params != NULL, _TSA("sqlany_num_params"));
	this->sqlany_describe_bind_param = (sqlany_describe_bind_param_t)SALoadLibraryFunction(m_hLibrary, "sqlany_describe_bind_param"); SALibraryFunctionAssert(this->sqlany_describe_bind_param != NULL, _TSA("sqlany_describe_bind_param"));
	this->sqlany_bind_param = (sqlany_bind_param_t)SALoadLibraryFunction(m_hLibrary, "sqlany_bind_param"); SALibraryFunctionAssert(this->sqlany_bind_param != NULL, _TSA("sqlany_bind_param"));
	this->sqlany_send_param_data = (sqlany_send_param_data_t)SALoadLibraryFunction(m_hLibrary, "sqlany_send_param_data"); SALibraryFunctionAssert(this->sqlany_send_param_data != NULL, _TSA("sqlany_send_param_data"));
	this->sqlany_reset = (sqlany_reset_t)SALoadLibraryFunction(m_hLibrary, "sqlany_reset"); SALibraryFunctionAssert(this->sqlany_reset != NULL, _TSA("sqlany_reset"));
	this->sqlany_get_bind_param_info = (sqlany_get_bind_param_info_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_bind_param_info"); SALibraryFunctionAssert(this->sqlany_get_bind_param_info != NULL, _TSA("sqlany_get_bind_param_info"));
	this->sqlany_execute = (sqlany_execute_t)SALoadLibraryFunction(m_hLibrary, "sqlany_execute"); SALibraryFunctionAssert(this->sqlany_execute != NULL, _TSA("sqlany_execute"));
	this->sqlany_execute_direct = (sqlany_execute_direct_t)SALoadLibraryFunction(m_hLibrary, "sqlany_execute_direct"); SALibraryFunctionAssert(this->sqlany_execute_direct != NULL, _TSA("sqlany_execute_direct"));
	this->sqlany_fetch_absolute = (sqlany_fetch_absolute_t)SALoadLibraryFunction(m_hLibrary, "sqlany_fetch_absolute"); SALibraryFunctionAssert(this->sqlany_fetch_absolute != NULL, _TSA("sqlany_fetch_absolute"));
	this->sqlany_fetch_next = (sqlany_fetch_next_t)SALoadLibraryFunction(m_hLibrary, "sqlany_fetch_next"); SALibraryFunctionAssert(this->sqlany_fetch_next != NULL, _TSA("sqlany_fetch_next"));
	this->sqlany_get_next_result = (sqlany_get_next_result_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_next_result"); SALibraryFunctionAssert(this->sqlany_get_next_result != NULL, _TSA("sqlany_get_next_result"));
	this->sqlany_affected_rows = (sqlany_affected_rows_t)SALoadLibraryFunction(m_hLibrary, "sqlany_affected_rows"); SALibraryFunctionAssert(this->sqlany_affected_rows != NULL, _TSA("sqlany_affected_rows"));
	this->sqlany_num_cols = (sqlany_num_cols_t)SALoadLibraryFunction(m_hLibrary, "sqlany_num_cols"); SALibraryFunctionAssert(this->sqlany_num_cols != NULL, _TSA("sqlany_num_cols"));
	this->sqlany_num_rows = (sqlany_num_rows_t)SALoadLibraryFunction(m_hLibrary, "sqlany_num_rows"); SALibraryFunctionAssert(this->sqlany_num_rows != NULL, _TSA("sqlany_num_rows"));
	this->sqlany_get_column = (sqlany_get_column_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_column"); SALibraryFunctionAssert(this->sqlany_get_column != NULL, _TSA("sqlany_get_column"));
	this->sqlany_get_data = (sqlany_get_data_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_data"); SALibraryFunctionAssert(this->sqlany_get_data != NULL, _TSA("sqlany_get_data"));
	this->sqlany_get_data_info = (sqlany_get_data_info_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_data_info"); SALibraryFunctionAssert(this->sqlany_get_data_info != NULL, _TSA("sqlany_get_data_info"));
	this->sqlany_get_column_info = (sqlany_get_column_info_t)SALoadLibraryFunction(m_hLibrary, "sqlany_get_column_info"); SALibraryFunctionAssert(this->sqlany_get_column_info != NULL, _TSA("sqlany_get_column_info"));
	this->sqlany_commit = (sqlany_commit_t)SALoadLibraryFunction(m_hLibrary, "sqlany_commit"); SALibraryFunctionAssert(this->sqlany_commit != NULL, _TSA("sqlany_commit"));
	this->sqlany_rollback = (sqlany_rollback_t)SALoadLibraryFunction(m_hLibrary, "sqlany_rollback"); SALibraryFunctionAssert(this->sqlany_rollback != NULL, _TSA("sqlany_rollback"));
	this->sqlany_client_version = (sqlany_client_version_t)SALoadLibraryFunction(m_hLibrary, "sqlany_client_version"); SALibraryFunctionAssert(this->sqlany_client_version != NULL, _TSA("sqlany_client_version"));
	this->sqlany_error = (sqlany_error_t)SALoadLibraryFunction(m_hLibrary, "sqlany_error"); SALibraryFunctionAssert(this->sqlany_error != NULL, _TSA("sqlany_error"));
	this->sqlany_sqlstate = (sqlany_sqlstate_t)SALoadLibraryFunction(m_hLibrary, "sqlany_sqlstate"); SALibraryFunctionAssert(this->sqlany_sqlstate != NULL, _TSA("sqlany_sqlstate"));
	this->sqlany_clear_error = (sqlany_clear_error_t)SALoadLibraryFunction(m_hLibrary, "sqlany_clear_error"); SALibraryFunctionAssert(this->sqlany_clear_error != NULL, _TSA("sqlany_clear_error"));
	// newer API
	this->sqlany_init_ex = (sqlany_init_ex_t)SALoadLibraryFunction(m_hLibrary, "sqlany_init_ex");
	this->sqlany_fini_ex = (sqlany_fini_ex_t)SALoadLibraryFunction(m_hLibrary, "sqlany_fini_ex");
	this->sqlany_new_connection_ex = (sqlany_new_connection_ex_t)SALoadLibraryFunction(m_hLibrary, "sqlany_new_connection_ex");
	this->sqlany_make_connection_ex = (sqlany_make_connection_ex_t)SALoadLibraryFunction(m_hLibrary, "sqlany_make_connection_ex");
	this->sqlany_client_version_ex = (sqlany_client_version_ex_t)SALoadLibraryFunction(m_hLibrary, "sqlany_client_version_ex");
	this->sqlany_cancel = (sqlany_cancel_t)SALoadLibraryFunction(m_hLibrary, "sqlany_cancel");
}

/*virtual */
void asaAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLANY.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sASADLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

		LoadAPI();
	}

	if (!m_api_version)
		InitEnv();
}

/*virtual */
void asaAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions*/* pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_api_version)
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

asaAPI::asaAPI()
{
	m_hLibrary = NULL;
	m_api_version = 0;

	ResetAPI();
}

void asaAPI::ResetAPI()
{
	this->sqlany_init = NULL;
	this->sqlany_fini = NULL;
	this->sqlany_new_connection = NULL;
	this->sqlany_free_connection = NULL;
	this->sqlany_make_connection = NULL;
	this->sqlany_connect = NULL;
	this->sqlany_disconnect = NULL;
	this->sqlany_execute_immediate = NULL;
	this->sqlany_prepare = NULL;
	this->sqlany_free_stmt = NULL;
	this->sqlany_num_params = NULL;
	this->sqlany_describe_bind_param = NULL;
	this->sqlany_bind_param = NULL;
	this->sqlany_send_param_data = NULL;
	this->sqlany_reset = NULL;
	this->sqlany_get_bind_param_info = NULL;
	this->sqlany_execute = NULL;
	this->sqlany_execute_direct = NULL;
	this->sqlany_fetch_absolute = NULL;
	this->sqlany_fetch_next = NULL;
	this->sqlany_get_next_result = NULL;
	this->sqlany_affected_rows = NULL;
	this->sqlany_num_cols = NULL;
	this->sqlany_num_rows = NULL;
	this->sqlany_get_column = NULL;
	this->sqlany_get_data = NULL;
	this->sqlany_get_data_info = NULL;
	this->sqlany_get_column_info = NULL;
	this->sqlany_commit = NULL;
	this->sqlany_rollback = NULL;
	this->sqlany_client_version = NULL;
	this->sqlany_error = NULL;
	this->sqlany_sqlstate = NULL;
	this->sqlany_clear_error = NULL;
	// newer API
	this->sqlany_init_ex = NULL;
	this->sqlany_fini_ex = NULL;
	this->sqlany_new_connection_ex = NULL;
	this->sqlany_make_connection_ex = NULL;
	this->sqlany_client_version_ex = NULL;
	this->sqlany_cancel = NULL;
}

/*virtual */
long asaAPI::GetClientVersion() const
{
	long lVersion = 0l;
	char szVersion[64];
	if (NULL != this->sqlany_client_version && this->sqlany_client_version(szVersion, 64))
	{
		SAString sVer(szVersion);
		size_t nPos = sVer.Find(_TSA('.'));
		lVersion = (sa_tstoi((const SAChar*)(nPos != SIZE_MAX ? sVer.Left(nPos) : sVer)) & 0xFFFF) << 16;
		if (nPos != SIZE_MAX)
			lVersion |= (sa_tstoi(sVer.Mid(nPos + 1)) & 0xFFFF);
	}

	return lVersion;
}

void asaAPI::InitEnv()
{
	assert(!m_api_version);

	if (!this->sqlany_fini || (
		!this->sqlany_init("SQLAPI", SQLANY_API_VERSION_2, &m_api_version) &&
		!this->sqlany_init("SQLAPI", SQLANY_API_VERSION_1, &m_api_version)))
		throw SAException(SA_Library_Error, 0, -1,
			_TSA("Failed to initialize the interface! Supported version=%d"), m_api_version);
}

void asaAPI::UnInitEnv()
{
	if (this->sqlany_fini)
		this->sqlany_fini();

	m_api_version = 0;
}

// asaAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <asaAPI.h>

static const SAChar *g_sASADLLNames = _TSA("dbcapi.dll");

/*virtual */
void asaAPI::LoadAPI()
{
	this->sqlany_init = (sqlany_init_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_init"); SALibraryFuncionAssert(this->sqlany_init != NULL, _TSA("sqlany_init"));
	this->sqlany_fini = (sqlany_fini_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_fini"); SALibraryFuncionAssert(this->sqlany_fini != NULL, _TSA("sqlany_fini"));
	this->sqlany_new_connection = (sqlany_new_connection_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_new_connection"); SALibraryFuncionAssert(this->sqlany_new_connection != NULL, _TSA("sqlany_new_connection"));
	this->sqlany_free_connection = (sqlany_free_connection_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_free_connection"); SALibraryFuncionAssert(this->sqlany_free_connection != NULL, _TSA("sqlany_free_connection"));
	this->sqlany_make_connection = (sqlany_make_connection_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_make_connection"); SALibraryFuncionAssert(this->sqlany_make_connection != NULL, _TSA("sqlany_make_connection"));
	this->sqlany_connect = (sqlany_connect_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_connect"); SALibraryFuncionAssert(this->sqlany_connect != NULL, _TSA("sqlany_connect"));
	this->sqlany_disconnect = (sqlany_disconnect_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_disconnect"); SALibraryFuncionAssert(this->sqlany_disconnect != NULL, _TSA("sqlany_disconnect"));
	this->sqlany_execute_immediate = (sqlany_execute_immediate_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_execute_immediate"); SALibraryFuncionAssert(this->sqlany_execute_immediate != NULL, _TSA("sqlany_execute_immediate"));
	this->sqlany_prepare = (sqlany_prepare_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_prepare"); SALibraryFuncionAssert(this->sqlany_prepare != NULL, _TSA("sqlany_prepare"));
	this->sqlany_free_stmt = (sqlany_free_stmt_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_free_stmt"); SALibraryFuncionAssert(this->sqlany_free_stmt != NULL, _TSA("sqlany_free_stmt"));
	this->sqlany_num_params = (sqlany_num_params_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_num_params"); SALibraryFuncionAssert(this->sqlany_num_params != NULL, _TSA("sqlany_num_params"));
	this->sqlany_describe_bind_param = (sqlany_describe_bind_param_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_describe_bind_param"); SALibraryFuncionAssert(this->sqlany_describe_bind_param != NULL, _TSA("sqlany_describe_bind_param"));
	this->sqlany_bind_param = (sqlany_bind_param_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_bind_param"); SALibraryFuncionAssert(this->sqlany_bind_param != NULL, _TSA("sqlany_bind_param"));
	this->sqlany_send_param_data = (sqlany_send_param_data_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_send_param_data"); SALibraryFuncionAssert(this->sqlany_send_param_data != NULL, _TSA("sqlany_send_param_data"));
	this->sqlany_reset = (sqlany_reset_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_reset"); SALibraryFuncionAssert(this->sqlany_reset != NULL, _TSA("sqlany_reset"));
	this->sqlany_get_bind_param_info = (sqlany_get_bind_param_info_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_bind_param_info"); SALibraryFuncionAssert(this->sqlany_get_bind_param_info != NULL, _TSA("sqlany_get_bind_param_info"));
	this->sqlany_execute = (sqlany_execute_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_execute"); SALibraryFuncionAssert(this->sqlany_execute != NULL, _TSA("sqlany_execute"));
	this->sqlany_execute_direct = (sqlany_execute_direct_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_execute_direct"); SALibraryFuncionAssert(this->sqlany_execute_direct != NULL, _TSA("sqlany_execute_direct"));
	this->sqlany_fetch_absolute = (sqlany_fetch_absolute_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_fetch_absolute"); SALibraryFuncionAssert(this->sqlany_fetch_absolute != NULL, _TSA("sqlany_fetch_absolute"));
	this->sqlany_fetch_next = (sqlany_fetch_next_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_fetch_next"); SALibraryFuncionAssert(this->sqlany_fetch_next != NULL, _TSA("sqlany_fetch_next"));
	this->sqlany_get_next_result = (sqlany_get_next_result_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_next_result"); SALibraryFuncionAssert(this->sqlany_get_next_result != NULL, _TSA("sqlany_get_next_result"));
	this->sqlany_affected_rows = (sqlany_affected_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_affected_rows"); SALibraryFuncionAssert(this->sqlany_affected_rows != NULL, _TSA("sqlany_affected_rows"));
	this->sqlany_num_cols = (sqlany_num_cols_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_num_cols"); SALibraryFuncionAssert(this->sqlany_num_cols != NULL, _TSA("sqlany_num_cols"));
	this->sqlany_num_rows = (sqlany_num_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_num_rows"); SALibraryFuncionAssert(this->sqlany_num_rows != NULL, _TSA("sqlany_num_rows"));
	this->sqlany_get_column = (sqlany_get_column_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_column"); SALibraryFuncionAssert(this->sqlany_get_column != NULL, _TSA("sqlany_get_column"));
	this->sqlany_get_data = (sqlany_get_data_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_data"); SALibraryFuncionAssert(this->sqlany_get_data != NULL, _TSA("sqlany_get_data"));
	this->sqlany_get_data_info = (sqlany_get_data_info_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_data_info"); SALibraryFuncionAssert(this->sqlany_get_data_info != NULL, _TSA("sqlany_get_data_info"));
	this->sqlany_get_column_info = (sqlany_get_column_info_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_get_column_info"); SALibraryFuncionAssert(this->sqlany_get_column_info != NULL, _TSA("sqlany_get_column_info"));
	this->sqlany_commit = (sqlany_commit_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_commit"); SALibraryFuncionAssert(this->sqlany_commit != NULL, _TSA("sqlany_commit"));
	this->sqlany_rollback = (sqlany_rollback_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_rollback"); SALibraryFuncionAssert(this->sqlany_rollback != NULL, _TSA("sqlany_rollback"));
	this->sqlany_client_version = (sqlany_client_version_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_client_version"); SALibraryFuncionAssert(this->sqlany_client_version != NULL, _TSA("sqlany_client_version"));
	this->sqlany_error = (sqlany_error_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_error"); SALibraryFuncionAssert(this->sqlany_error != NULL, _TSA("sqlany_error"));
	this->sqlany_sqlstate = (sqlany_sqlstate_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_sqlstate"); SALibraryFuncionAssert(this->sqlany_sqlstate != NULL, _TSA("sqlany_sqlstate"));
	this->sqlany_clear_error = (sqlany_clear_error_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_clear_error"); SALibraryFuncionAssert(this->sqlany_clear_error != NULL, _TSA("sqlany_clear_error"));
	// newer API
	this->sqlany_init_ex = (sqlany_init_ex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_init_ex");
	this->sqlany_fini_ex = (sqlany_fini_ex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_fini_ex");
	this->sqlany_new_connection_ex = (sqlany_new_connection_ex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_new_connection_ex");
	this->sqlany_make_connection_ex = (sqlany_make_connection_ex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_make_connection_ex");
	this->sqlany_client_version_ex = (sqlany_client_version_ex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_client_version_ex");
	this->sqlany_cancel = (sqlany_cancel_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlany_cancel");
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

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

		LoadAPI();
	}

	if (!m_api_version)
		InitEnv();
}

/*virtual */
void asaAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_api_version)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary)
	{
		::FreeLibrary((HMODULE)m_hLibrary);
		m_hLibrary = NULL;
	}
}



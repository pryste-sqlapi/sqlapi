// myAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <myAPI.h>

static const SAChar *g_sMySQLDLLNames = _TSA("libmySQL.dll;libmariadb.dll");

/*virtual */
void myAPI::LoadAPI()
{
	this->mysql_num_rows = (mysql_num_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_num_rows"); assert(this->mysql_num_rows != NULL);
	this->mysql_num_fields = (mysql_num_fields_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_num_fields"); assert(this->mysql_num_fields != NULL);
	this->mysql_eof = (mysql_eof_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_eof"); assert(this->mysql_eof != NULL);
	this->mysql_fetch_field_direct = (mysql_fetch_field_direct_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_fetch_field_direct"); assert(this->mysql_fetch_field_direct != NULL);
	this->mysql_fetch_fields = (mysql_fetch_fields_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_fetch_fields"); assert(this->mysql_fetch_fields != NULL);
	this->mysql_row_tell = (mysql_row_tell_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_row_tell"); assert(this->mysql_row_tell != NULL);
	this->mysql_field_tell = (mysql_field_tell_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_field_tell"); assert(this->mysql_field_tell != NULL);
	this->mysql_field_count = (mysql_field_count_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_field_count"); assert(this->mysql_field_count != NULL);
	this->mysql_affected_rows = (mysql_affected_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_affected_rows"); assert(this->mysql_affected_rows != NULL);
	this->mysql_insert_id = (mysql_insert_id_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_insert_id"); assert(this->mysql_insert_id != NULL);
	this->mysql_errno = (mysql_errno_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_errno"); assert(this->mysql_errno != NULL);
	this->mysql_error = (mysql_error_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_error"); assert(this->mysql_error != NULL);
	this->mysql_info = (mysql_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_info"); assert(this->mysql_info != NULL);
	this->mysql_thread_id = (mysql_thread_id_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_thread_id"); assert(this->mysql_thread_id != NULL);
	this->mysql_character_set_name = (mysql_character_set_name_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_character_set_name"); //assert(this->mysql_character_set_name != NULL);
	this->mysql_init = (mysql_init_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_init"); assert(this->mysql_init != NULL);
	this->mysql_ssl_set = (mysql_ssl_set_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_ssl_set"); //assert(this->mysql_ssl_set != NULL);
	this->mysql_connect = (mysql_connect_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_connect"); //assert(this->mysql_connect != NULL);
	this->mysql_change_user = (mysql_change_user_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_change_user"); //assert(this->mysql_change_user != NULL);

	this->mysql_get_server_info = (mysql_get_server_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_get_server_info"); assert(this->mysql_get_server_info != NULL);
	this->mysql_get_client_info = (mysql_get_client_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_get_client_info"); assert(this->mysql_get_client_info != NULL);
	this->mysql_get_host_info = (mysql_get_host_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_get_host_info"); assert(this->mysql_get_host_info != NULL);
	this->mysql_get_proto_info = (mysql_get_proto_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_get_proto_info"); assert(this->mysql_get_proto_info != NULL);

	long version = SAExtractVersionFromString(this->mysql_get_client_info());

	if (version < 0x00030016) // < 3.22
	{
		this->mysql_real_connect1 = (mysql_real_connect1_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_real_connect"); assert(this->mysql_real_connect1 != NULL);
		this->mysql_real_connect2 = NULL;
	}
	else
	{
		this->mysql_real_connect1 = NULL;
		this->mysql_real_connect2 = (mysql_real_connect2_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_real_connect"); assert(this->mysql_real_connect2 != NULL);
	}

	this->mysql_close = (mysql_close_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_close"); assert(this->mysql_close != NULL);
	this->mysql_next_result = (mysql_next_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_next_result"); //assert(this->mysql_next_result != NULL);
	this->mysql_select_db = (mysql_select_db_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_select_db"); assert(this->mysql_select_db != NULL);
	this->mysql_query = (mysql_query_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_query"); assert(this->mysql_query != NULL);
	this->mysql_send_query = (mysql_send_query_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_send_query"); //assert(this->mysql_send_query != NULL);
	this->mysql_read_query_result = (mysql_read_query_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_read_query_result"); //assert(this->mysql_read_query_result != NULL);
	this->mysql_real_query = (mysql_real_query_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_real_query"); assert(this->mysql_real_query != NULL);
	this->mysql_create_db = (mysql_create_db_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_create_db"); // assert(this->mysql_create_db != NULL); // deprecated
	this->mysql_drop_db = (mysql_drop_db_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_drop_db"); // assert(this->mysql_drop_db != NULL);
	this->mysql_shutdown = (mysql_shutdown_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_shutdown"); assert(this->mysql_shutdown != NULL);
	this->mysql_dump_debug_info = (mysql_dump_debug_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_dump_debug_info"); assert(this->mysql_dump_debug_info != NULL);
	this->mysql_refresh = (mysql_refresh_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_refresh"); assert(this->mysql_refresh != NULL);
	this->mysql_kill = (mysql_kill_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_kill"); assert(this->mysql_kill != NULL);
	this->mysql_ping = (mysql_ping_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_ping"); assert(this->mysql_ping != NULL);
	this->mysql_stat = (mysql_stat_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stat"); assert(this->mysql_stat != NULL);

	this->mysql_list_dbs = (mysql_list_dbs_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_list_dbs"); assert(this->mysql_list_dbs != NULL);
	this->mysql_list_tables = (mysql_list_tables_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_list_tables"); assert(this->mysql_list_tables != NULL);
	this->mysql_list_fields = (mysql_list_fields_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_list_fields"); assert(this->mysql_list_fields != NULL);
	this->mysql_list_processes = (mysql_list_processes_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_list_processes"); assert(this->mysql_list_processes != NULL);
	this->mysql_store_result = (mysql_store_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_store_result"); assert(this->mysql_store_result != NULL);
	this->mysql_use_result = (mysql_use_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_use_result"); assert(this->mysql_use_result != NULL);
	this->mysql_options = (mysql_options_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_options"); assert(this->mysql_options != NULL);
	this->mysql_free_result = (mysql_free_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_free_result"); assert(this->mysql_free_result != NULL);
	this->mysql_data_seek = (mysql_data_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_data_seek"); assert(this->mysql_data_seek != NULL);
	this->mysql_row_seek = (mysql_row_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_row_seek"); assert(this->mysql_row_seek != NULL);
	this->mysql_field_seek = (mysql_field_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_field_seek"); assert(this->mysql_field_seek != NULL);
	this->mysql_fetch_row = (mysql_fetch_row_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_fetch_row"); assert(this->mysql_fetch_row != NULL);
	this->mysql_fetch_lengths = (mysql_fetch_lengths_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_fetch_lengths"); assert(this->mysql_fetch_lengths != NULL);
	this->mysql_fetch_field = (mysql_fetch_field_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_fetch_field"); assert(this->mysql_fetch_field != NULL);
	this->mysql_escape_string = (mysql_escape_string_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_escape_string"); assert(this->mysql_escape_string != NULL);
	this->mysql_real_escape_string = (mysql_real_escape_string_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_real_escape_string"); //assert(this->mysql_real_escape_string != NULL);
	this->mysql_debug = (mysql_debug_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_debug"); assert(this->mysql_debug != NULL);
	this->mysql_odbc_escape_string = (mysql_odbc_escape_string_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_odbc_escape_string"); //assert(this->mysql_odbc_escape_string != NULL);
	this->myodbc_remove_escape = (myodbc_remove_escape_t)::GetProcAddress((HMODULE)m_hLibrary, "myodbc_remove_escape"); // assert(this->myodbc_remove_escape != NULL);

	this->mysql_thread_init = (mysql_thread_init_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_thread_init");
	this->mysql_thread_end = (mysql_thread_end_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_thread_end");
	this->mysql_thread_safe = (mysql_thread_safe_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_thread_safe"); assert(this->mysql_thread_safe != NULL);

	this->mysql_server_init = (mysql_server_init_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_server_init");
	this->mysql_server_end = (mysql_server_end_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_server_end");
	this->mysql_set_character_set = (mysql_set_character_set_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_set_character_set");

	// MySQL statement API functions
	this->mysql_stmt_init = (mysql_stmt_init_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_init");
	this->mysql_stmt_prepare = (mysql_stmt_prepare_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_prepare");
	this->mysql_stmt_execute = (mysql_stmt_execute_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_execute");
	this->mysql_stmt_fetch = (mysql_stmt_fetch_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_fetch");
	this->mysql_stmt_fetch_column = (mysql_stmt_fetch_column_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_fetch_column");
	this->mysql_stmt_store_result = (mysql_stmt_store_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_store_result");
	this->mysql_stmt_param_count = (mysql_stmt_param_count_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_param_count");
	this->mysql_stmt_attr_set = (mysql_stmt_attr_set_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_attr_set");
	this->mysql_stmt_attr_get = (mysql_stmt_attr_get_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_attr_get");
	this->mysql_stmt_bind_param = (mysql_stmt_bind_param_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_bind_param");
	this->mysql_stmt_bind_result = (mysql_stmt_bind_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_bind_result");
	this->mysql_stmt_close = (mysql_stmt_close_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_close");
	this->mysql_stmt_reset = (mysql_stmt_reset_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_reset");
	this->mysql_stmt_free_result = (mysql_stmt_free_result_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_free_result");
	this->mysql_stmt_send_long_data = (mysql_stmt_send_long_data_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_send_long_data");
	this->mysql_stmt_result_metadata = (mysql_stmt_result_metadata_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_result_metadata");
	this->mysql_stmt_param_metadata = (mysql_stmt_param_metadata_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_param_metadata");
	this->mysql_stmt_errno = (mysql_stmt_errno_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_errno");
	this->mysql_stmt_error = (mysql_stmt_error_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_error");
	this->mysql_stmt_sqlstate = (mysql_stmt_sqlstate_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_sqlstate");
	this->mysql_stmt_row_seek = (mysql_stmt_row_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_row_seek");
	this->mysql_stmt_row_tell = (mysql_stmt_row_tell_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_row_tell");
	this->mysql_stmt_data_seek = (mysql_stmt_data_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_data_seek");
	this->mysql_stmt_num_rows = (mysql_stmt_num_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_num_rows");
	this->mysql_stmt_affected_rows = (mysql_stmt_affected_rows_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_affected_rows");
	this->mysql_stmt_insert_id = (mysql_stmt_insert_id_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_insert_id");
	this->mysql_stmt_field_count = (mysql_stmt_field_count_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_stmt_field_count");

	this->mysql_get_character_set_info = (mysql_get_character_set_info_t)::GetProcAddress((HMODULE)m_hLibrary, "mysql_get_character_set_info");
}

/*virtual */
void myAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("MYSQL.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sMySQLDLLNames;

			// load libmysqlclinet library
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

			try
			{
				m_nDLLVersionLoaded = SAGetFileVersionFromString(sLibName);
			}
			catch (SAException&)
			{
				// DO NOTHING!
			}

			LoadAPI();
		}
	}

	if (!m_bEnvInitialized)
		InitEnv(pOptions);
}

/*virtual */
void myAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_bEnvInitialized)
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

// myAPI_linux.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <myAPI.h>

#ifndef SHARED_OBJ_SUFFUX
#	if defined(_REENTRANT) || defined(SA_USE_PTHREAD)
#		define SHARED_OBJ_SUFFUX "_r"
#	else
#		define SHARED_OBJ_SUFFUX ""
#	endif
#endif

static const char *g_sMySQLDLLNames =
#if defined(SQLAPI_OSX)
"libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".15" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".16" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".18" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_EXT ":libmariadb" SHARED_OBJ_EXT;
#elif defined(SQLAPI_AIX)
"libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".15:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".16:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".18:libmysqlclient" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".so:libmysqlclient.so";
#else
"libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".15:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".16:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".18:libmysqlclient" SHARED_OBJ_EXT ":libmariadb" SHARED_OBJ_EXT;
#endif

/*virtual */
void myAPI::LoadAPI()
{
	this->mysql_num_rows = (mysql_num_rows_t)::dlsym(m_hLibrary, "mysql_num_rows"); SALibraryFuncionAssert(this->mysql_num_rows != NULL, _TSA("mysql_num_rows"));
	this->mysql_num_fields = (mysql_num_fields_t)::dlsym(m_hLibrary, "mysql_num_fields"); SALibraryFuncionAssert(this->mysql_num_fields != NULL, _TSA("mysql_num_fields"));
	this->mysql_eof = (mysql_eof_t)::dlsym(m_hLibrary, "mysql_eof"); SALibraryFuncionAssert(this->mysql_eof != NULL, _TSA("mysql_eof"));
	this->mysql_fetch_field_direct = (mysql_fetch_field_direct_t)::dlsym(m_hLibrary, "mysql_fetch_field_direct"); SALibraryFuncionAssert(this->mysql_fetch_field_direct != NULL, _TSA("mysql_fetch_field_direct"));
	this->mysql_fetch_fields = (mysql_fetch_fields_t)::dlsym(m_hLibrary, "mysql_fetch_fields"); SALibraryFuncionAssert(this->mysql_fetch_fields != NULL, _TSA("mysql_fetch_fields"));
	this->mysql_row_tell = (mysql_row_tell_t)::dlsym(m_hLibrary, "mysql_row_tell"); SALibraryFuncionAssert(this->mysql_row_tell != NULL, _TSA("mysql_row_tell"));
	this->mysql_field_tell = (mysql_field_tell_t)::dlsym(m_hLibrary, "mysql_field_tell"); SALibraryFuncionAssert(this->mysql_field_tell != NULL, _TSA("mysql_field_tell"));
	this->mysql_field_count = (mysql_field_count_t)::dlsym(m_hLibrary, "mysql_field_count"); SALibraryFuncionAssert(this->mysql_field_count != NULL, _TSA("mysql_field_count"));
	this->mysql_affected_rows = (mysql_affected_rows_t)::dlsym(m_hLibrary, "mysql_affected_rows"); SALibraryFuncionAssert(this->mysql_affected_rows != NULL, _TSA("mysql_affected_rows"));
	this->mysql_insert_id = (mysql_insert_id_t)::dlsym(m_hLibrary, "mysql_insert_id"); SALibraryFuncionAssert(this->mysql_insert_id != NULL, _TSA("mysql_insert_id"));
	this->mysql_errno = (mysql_errno_t)::dlsym(m_hLibrary, "mysql_errno"); SALibraryFuncionAssert(this->mysql_errno != NULL, _TSA("mysql_errno"));
	this->mysql_error = (mysql_error_t)::dlsym(m_hLibrary, "mysql_error"); SALibraryFuncionAssert(this->mysql_error != NULL, _TSA("mysql_error"));
	this->mysql_info = (mysql_info_t)::dlsym(m_hLibrary, "mysql_info"); SALibraryFuncionAssert(this->mysql_info != NULL, _TSA("mysql_info"));
	this->mysql_thread_id = (mysql_thread_id_t)::dlsym(m_hLibrary, "mysql_thread_id"); SALibraryFuncionAssert(this->mysql_thread_id != NULL, _TSA("mysql_thread_id"));
	this->mysql_character_set_name = (mysql_character_set_name_t)::dlsym(m_hLibrary, "mysql_character_set_name"); //SALibraryFuncionAssert(this->mysql_character_set_name != NULL, _TSA("mysql_character_set_name"));
	this->mysql_init = (mysql_init_t)::dlsym(m_hLibrary, "mysql_init"); SALibraryFuncionAssert(this->mysql_init != NULL, _TSA("mysql_init"));
	this->mysql_ssl_set = (mysql_ssl_set_t)::dlsym(m_hLibrary, "mysql_ssl_set"); //SALibraryFuncionAssert(this->mysql_ssl_set != NULL, _TSA("mysql_ssl_set"));
	this->mysql_connect = (mysql_connect_t)::dlsym(m_hLibrary, "mysql_connect"); //SALibraryFuncionAssert(this->mysql_connect != NULL, _TSA("mysql_connect"));
	this->mysql_change_user = (mysql_change_user_t)::dlsym(m_hLibrary, "mysql_change_user"); //SALibraryFuncionAssert(this->mysql_change_user != NULL, _TSA("mysql_change_user"));

	this->mysql_get_server_info = (mysql_get_server_info_t)::dlsym(m_hLibrary, "mysql_get_server_info"); SALibraryFuncionAssert(this->mysql_get_server_info != NULL, _TSA("mysql_get_server_info"));
	this->mysql_get_client_info = (mysql_get_client_info_t)::dlsym(m_hLibrary, "mysql_get_client_info"); SALibraryFuncionAssert(this->mysql_get_client_info != NULL, _TSA("mysql_get_client_info"));
	this->mysql_get_host_info = (mysql_get_host_info_t)::dlsym(m_hLibrary, "mysql_get_host_info"); SALibraryFuncionAssert(this->mysql_get_host_info != NULL, _TSA("mysql_get_host_info"));
	this->mysql_get_proto_info = (mysql_get_proto_info_t)::dlsym(m_hLibrary, "mysql_get_proto_info"); SALibraryFuncionAssert(this->mysql_get_proto_info != NULL, _TSA("mysql_get_proto_info"));

	long version = SAExtractVersionFromString(this->mysql_get_client_info());

	if( version < 0x00030016 ) // < 3.22
	{
		this->mysql_real_connect1 = (mysql_real_connect1_t)::dlsym(m_hLibrary, "mysql_real_connect"); SALibraryFuncionAssert(this->mysql_real_connect1 != NULL, _TSA("mysql_real_connect1"));
		this->mysql_real_connect2 = NULL;
	}
	else
	{
		this->mysql_real_connect1 = NULL;
		this->mysql_real_connect2 = (mysql_real_connect2_t)::dlsym(m_hLibrary, "mysql_real_connect"); SALibraryFuncionAssert(this->mysql_real_connect2 != NULL, _TSA("mysql_real_connect2"));
	}

	this->mysql_close = (mysql_close_t)::dlsym(m_hLibrary, "mysql_close"); SALibraryFuncionAssert(this->mysql_close != NULL, _TSA("mysql_close"));
	this->mysql_next_result = (mysql_next_result_t)::dlsym(m_hLibrary, "mysql_next_result"); //SALibraryFuncionAssert(this->mysql_next_result != NULL, _TSA("mysql_next_result"));
	this->mysql_select_db = (mysql_select_db_t)::dlsym(m_hLibrary, "mysql_select_db"); SALibraryFuncionAssert(this->mysql_select_db != NULL, _TSA("mysql_select_db"));
	this->mysql_query = (mysql_query_t)::dlsym(m_hLibrary, "mysql_query"); SALibraryFuncionAssert(this->mysql_query != NULL, _TSA("mysql_query"));
	this->mysql_send_query = (mysql_send_query_t)::dlsym(m_hLibrary, "mysql_send_query"); //SALibraryFuncionAssert(this->mysql_send_query != NULL, _TSA("mysql_send_query"));
	this->mysql_read_query_result = (mysql_read_query_result_t)::dlsym(m_hLibrary, "mysql_read_query_result"); //SALibraryFuncionAssert(this->mysql_read_query_result != NULL, _TSA("mysql_read_query_result"));
	this->mysql_real_query = (mysql_real_query_t)::dlsym(m_hLibrary, "mysql_real_query"); SALibraryFuncionAssert(this->mysql_real_query != NULL, _TSA("mysql_real_query"));
	this->mysql_create_db = (mysql_create_db_t)::dlsym(m_hLibrary, "mysql_create_db"); // SALibraryFuncionAssert(this->mysql_create_db != NULL, _TSA("mysql_create_db")); // deprecated
	this->mysql_drop_db = (mysql_drop_db_t)::dlsym(m_hLibrary, "mysql_drop_db"); // SALibraryFuncionAssert(this->mysql_drop_db != NULL, _TSA("mysql_drop_db"));
	this->mysql_shutdown = (mysql_shutdown_t)::dlsym(m_hLibrary, "mysql_shutdown"); SALibraryFuncionAssert(this->mysql_shutdown != NULL, _TSA("mysql_shutdown"));
	this->mysql_dump_debug_info = (mysql_dump_debug_info_t)::dlsym(m_hLibrary, "mysql_dump_debug_info"); SALibraryFuncionAssert(this->mysql_dump_debug_info != NULL, _TSA("mysql_dump_debug_info"));
	this->mysql_refresh = (mysql_refresh_t)::dlsym(m_hLibrary, "mysql_refresh"); SALibraryFuncionAssert(this->mysql_refresh != NULL, _TSA("mysql_refresh"));
	this->mysql_kill = (mysql_kill_t)::dlsym(m_hLibrary, "mysql_kill"); SALibraryFuncionAssert(this->mysql_kill != NULL, _TSA("mysql_kill"));
	this->mysql_ping = (mysql_ping_t)::dlsym(m_hLibrary, "mysql_ping"); SALibraryFuncionAssert(this->mysql_ping != NULL, _TSA("mysql_ping"));
	this->mysql_stat = (mysql_stat_t)::dlsym(m_hLibrary, "mysql_stat"); SALibraryFuncionAssert(this->mysql_stat != NULL, _TSA("mysql_stat"));

	this->mysql_list_dbs = (mysql_list_dbs_t)::dlsym(m_hLibrary, "mysql_list_dbs"); SALibraryFuncionAssert(this->mysql_list_dbs != NULL, _TSA("mysql_list_dbs"));
	this->mysql_list_tables = (mysql_list_tables_t)::dlsym(m_hLibrary, "mysql_list_tables"); SALibraryFuncionAssert(this->mysql_list_tables != NULL, _TSA("mysql_list_tables"));
	this->mysql_list_fields = (mysql_list_fields_t)::dlsym(m_hLibrary, "mysql_list_fields"); SALibraryFuncionAssert(this->mysql_list_fields != NULL, _TSA("mysql_list_fields"));
	this->mysql_list_processes = (mysql_list_processes_t)::dlsym(m_hLibrary, "mysql_list_processes"); SALibraryFuncionAssert(this->mysql_list_processes != NULL, _TSA("mysql_list_processes"));
	this->mysql_store_result = (mysql_store_result_t)::dlsym(m_hLibrary, "mysql_store_result"); SALibraryFuncionAssert(this->mysql_store_result != NULL, _TSA("mysql_store_result"));
	this->mysql_use_result = (mysql_use_result_t)::dlsym(m_hLibrary, "mysql_use_result"); SALibraryFuncionAssert(this->mysql_use_result != NULL, _TSA("mysql_use_result"));
	this->mysql_options = (mysql_options_t)::dlsym(m_hLibrary, "mysql_options"); SALibraryFuncionAssert(this->mysql_options != NULL, _TSA("mysql_options"));
	this->mysql_free_result = (mysql_free_result_t)::dlsym(m_hLibrary, "mysql_free_result"); SALibraryFuncionAssert(this->mysql_free_result != NULL, _TSA("mysql_free_result"));
	this->mysql_data_seek = (mysql_data_seek_t)::dlsym(m_hLibrary, "mysql_data_seek"); SALibraryFuncionAssert(this->mysql_data_seek != NULL, _TSA("mysql_data_seek"));
	this->mysql_row_seek = (mysql_row_seek_t)::dlsym(m_hLibrary, "mysql_row_seek"); SALibraryFuncionAssert(this->mysql_row_seek != NULL, _TSA("mysql_row_seek"));
	this->mysql_field_seek = (mysql_field_seek_t)::dlsym(m_hLibrary, "mysql_field_seek"); SALibraryFuncionAssert(this->mysql_field_seek != NULL, _TSA("mysql_field_seek"));
	this->mysql_fetch_row = (mysql_fetch_row_t)::dlsym(m_hLibrary, "mysql_fetch_row"); SALibraryFuncionAssert(this->mysql_fetch_row != NULL, _TSA("mysql_fetch_row"));
	this->mysql_fetch_lengths = (mysql_fetch_lengths_t)::dlsym(m_hLibrary, "mysql_fetch_lengths"); SALibraryFuncionAssert(this->mysql_fetch_lengths != NULL, _TSA("mysql_fetch_lengths"));
	this->mysql_fetch_field = (mysql_fetch_field_t)::dlsym(m_hLibrary, "mysql_fetch_field"); SALibraryFuncionAssert(this->mysql_fetch_field != NULL, _TSA("mysql_fetch_field"));
	this->mysql_escape_string = (mysql_escape_string_t)::dlsym(m_hLibrary, "mysql_escape_string"); SALibraryFuncionAssert(this->mysql_escape_string != NULL, _TSA("mysql_escape_string"));
	this->mysql_real_escape_string = (mysql_real_escape_string_t)::dlsym(m_hLibrary, "mysql_real_escape_string"); //SALibraryFuncionAssert(this->mysql_real_escape_string != NULL, _TSA("mysql_real_escape_string"));
	this->mysql_debug = (mysql_debug_t)::dlsym(m_hLibrary, "mysql_debug"); SALibraryFuncionAssert(this->mysql_debug != NULL, _TSA("mysql_debug"));
	this->mysql_odbc_escape_string = (mysql_odbc_escape_string_t)::dlsym(m_hLibrary, "mysql_odbc_escape_string"); //SALibraryFuncionAssert(this->mysql_odbc_escape_string != NULL, _TSA("mysql_odbc_escape_string"));
	this->myodbc_remove_escape = (myodbc_remove_escape_t)::dlsym(m_hLibrary, "myodbc_remove_escape"); //SALibraryFuncionAssert(this->myodbc_remove_escape != NULL, _TSA("myodbc_remove_escape"));

	this->mysql_thread_init = (mysql_thread_init_t)::dlsym(m_hLibrary, "mysql_thread_init");
	this->mysql_thread_end = (mysql_thread_end_t)::dlsym(m_hLibrary, "mysql_thread_end");
	this->mysql_thread_safe = (mysql_thread_safe_t)::dlsym(m_hLibrary, "mysql_thread_safe"); SALibraryFuncionAssert(this->mysql_thread_safe != NULL, _TSA("mysql_thread_safe"));

	this->mysql_server_init = (mysql_server_init_t)::dlsym(m_hLibrary, "mysql_server_init");
	this->mysql_server_end = (mysql_server_end_t)::dlsym(m_hLibrary, "mysql_server_end");

	this->mysql_set_character_set = (mysql_set_character_set_t)::dlsym(m_hLibrary, "mysql_set_character_set");

	// MySQL statement API functions
	this->mysql_stmt_init = (mysql_stmt_init_t)::dlsym(m_hLibrary, "mysql_stmt_init");
	this->mysql_stmt_prepare = (mysql_stmt_prepare_t)::dlsym(m_hLibrary, "mysql_stmt_prepare");
	this->mysql_stmt_execute = (mysql_stmt_execute_t)::dlsym(m_hLibrary, "mysql_stmt_execute");
	this->mysql_stmt_fetch = (mysql_stmt_fetch_t)::dlsym(m_hLibrary, "mysql_stmt_fetch");
	this->mysql_stmt_fetch_column = (mysql_stmt_fetch_column_t)::dlsym(m_hLibrary, "mysql_stmt_fetch_column");
	this->mysql_stmt_store_result = (mysql_stmt_store_result_t)::dlsym(m_hLibrary, "mysql_stmt_store_result");
	this->mysql_stmt_param_count = (mysql_stmt_param_count_t)::dlsym(m_hLibrary, "mysql_stmt_param_count");
	this->mysql_stmt_attr_set = (mysql_stmt_attr_set_t)::dlsym(m_hLibrary, "mysql_stmt_attr_set");
	this->mysql_stmt_attr_get = (mysql_stmt_attr_get_t)::dlsym(m_hLibrary, "mysql_stmt_attr_get");
	this->mysql_stmt_bind_param = (mysql_stmt_bind_param_t)::dlsym(m_hLibrary, "mysql_stmt_bind_param");
	this->mysql_stmt_bind_result = (mysql_stmt_bind_result_t)::dlsym(m_hLibrary, "mysql_stmt_bind_result");
	this->mysql_stmt_close = (mysql_stmt_close_t)::dlsym(m_hLibrary, "mysql_stmt_close");
	this->mysql_stmt_reset = (mysql_stmt_reset_t)::dlsym(m_hLibrary, "mysql_stmt_reset");
	this->mysql_stmt_free_result = (mysql_stmt_free_result_t)::dlsym(m_hLibrary, "mysql_stmt_free_result");
	this->mysql_stmt_send_long_data = (mysql_stmt_send_long_data_t)::dlsym(m_hLibrary, "mysql_stmt_send_long_data");
	this->mysql_stmt_result_metadata = (mysql_stmt_result_metadata_t)::dlsym(m_hLibrary, "mysql_stmt_result_metadata");
	this->mysql_stmt_param_metadata = (mysql_stmt_param_metadata_t)::dlsym(m_hLibrary, "mysql_stmt_param_metadata");
	this->mysql_stmt_errno = (mysql_stmt_errno_t)::dlsym(m_hLibrary, "mysql_stmt_errno");
	this->mysql_stmt_error = (mysql_stmt_error_t)::dlsym(m_hLibrary, "mysql_stmt_error");
	this->mysql_stmt_sqlstate = (mysql_stmt_sqlstate_t)::dlsym(m_hLibrary, "mysql_stmt_sqlstate");
	this->mysql_stmt_row_seek = (mysql_stmt_row_seek_t)::dlsym(m_hLibrary, "mysql_stmt_row_seek");
	this->mysql_stmt_row_tell = (mysql_stmt_row_tell_t)::dlsym(m_hLibrary, "mysql_stmt_row_tell");
	this->mysql_stmt_data_seek = (mysql_stmt_data_seek_t)::dlsym(m_hLibrary, "mysql_stmt_data_seek");
	this->mysql_stmt_num_rows = (mysql_stmt_num_rows_t)::dlsym(m_hLibrary, "mysql_stmt_num_rows");
	this->mysql_stmt_affected_rows = (mysql_stmt_affected_rows_t)::dlsym(m_hLibrary, "mysql_stmt_affected_rows");
	this->mysql_stmt_insert_id = (mysql_stmt_insert_id_t)::dlsym(m_hLibrary, "mysql_stmt_insert_id");
	this->mysql_stmt_field_count = (mysql_stmt_field_count_t)::dlsym(m_hLibrary, "mysql_stmt_field_count");

	this->mysql_get_character_set_info = (mysql_get_character_set_info_t)::dlsym(m_hLibrary, "mysql_get_character_set_info");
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
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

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
		::dlclose(m_hLibrary);
		m_hLibrary = NULL;
	}
}

// myAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <myAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sMySQLDLLNames = _TSA("libmySQL.dll;libmariadb.dll");
#else
#ifndef SHARED_OBJ_SUFFUX
#	if defined(_REENTRANT) || defined(SA_USE_PTHREAD)
#		define SHARED_OBJ_SUFFUX "_r"
#	else
#		define SHARED_OBJ_SUFFUX ""
#	endif
#endif

static const char* g_sMySQLDLLNames =
#if defined(SQLAPI_OSX)
"libmysqlclient" SHARED_OBJ_EXT ".21:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".18" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".16" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".15" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_EXT ":libmariadb" SHARED_OBJ_EXT ".3:libmariadb" SHARED_OBJ_EXT ".2:libmariadb" SHARED_OBJ_EXT;
#elif defined(SQLAPI_AIX)
"libmysqlclient" SHARED_OBJ_EXT ".21:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".18:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".16:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".15:libmysqlclient" SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX ".so:libmysqlclient.so";
#else
"libmysqlclient" SHARED_OBJ_EXT ".21:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".18:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".16:libmysqlclient" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ".15:libmysqlclient" SHARED_OBJ_EXT ":libmariadb" SHARED_OBJ_EXT ".3:libmariadb" SHARED_OBJ_EXT ".2:libmariadb" SHARED_OBJ_EXT;
#endif
#endif

//////////////////////////////////////////////////////////////////////
// myConnectionHandles Class
//////////////////////////////////////////////////////////////////////
myConnectionHandles::myConnectionHandles()
{
	mysql = NULL;
	mysqlKill = NULL;
}

//////////////////////////////////////////////////////////////////////
// myCommandHandles Class
//////////////////////////////////////////////////////////////////////
myCommandHandles::myCommandHandles()
{
	result = NULL;
	stmt = NULL;
}

//////////////////////////////////////////////////////////////////////
// myAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void myAPI::LoadAPI()
{
	this->mysql_num_rows = (mysql_num_rows_t)SALoadLibraryFunction(m_hLibrary, "mysql_num_rows"); SALibraryFunctionAssert(this->mysql_num_rows != NULL, _TSA("mysql_num_rows"));
	this->mysql_num_fields = (mysql_num_fields_t)SALoadLibraryFunction(m_hLibrary, "mysql_num_fields"); SALibraryFunctionAssert(this->mysql_num_fields != NULL, _TSA("mysql_num_fields"));
	this->mysql_eof = (mysql_eof_t)SALoadLibraryFunction(m_hLibrary, "mysql_eof"); SALibraryFunctionAssert(this->mysql_eof != NULL, _TSA("mysql_eof"));
	this->mysql_fetch_field_direct = (mysql_fetch_field_direct_t)SALoadLibraryFunction(m_hLibrary, "mysql_fetch_field_direct"); SALibraryFunctionAssert(this->mysql_fetch_field_direct != NULL, _TSA("mysql_fetch_field_direct"));
	this->mysql_fetch_fields = (mysql_fetch_fields_t)SALoadLibraryFunction(m_hLibrary, "mysql_fetch_fields"); SALibraryFunctionAssert(this->mysql_fetch_fields != NULL, _TSA("mysql_fetch_fields"));
	this->mysql_row_tell = (mysql_row_tell_t)SALoadLibraryFunction(m_hLibrary, "mysql_row_tell"); SALibraryFunctionAssert(this->mysql_row_tell != NULL, _TSA("mysql_row_tell"));
	this->mysql_field_tell = (mysql_field_tell_t)SALoadLibraryFunction(m_hLibrary, "mysql_field_tell"); SALibraryFunctionAssert(this->mysql_field_tell != NULL, _TSA("mysql_field_tell"));
	this->mysql_field_count = (mysql_field_count_t)SALoadLibraryFunction(m_hLibrary, "mysql_field_count"); SALibraryFunctionAssert(this->mysql_field_count != NULL, _TSA("mysql_field_count"));
	this->mysql_affected_rows = (mysql_affected_rows_t)SALoadLibraryFunction(m_hLibrary, "mysql_affected_rows"); SALibraryFunctionAssert(this->mysql_affected_rows != NULL, _TSA("mysql_affected_rows"));
	this->mysql_insert_id = (mysql_insert_id_t)SALoadLibraryFunction(m_hLibrary, "mysql_insert_id"); SALibraryFunctionAssert(this->mysql_insert_id != NULL, _TSA("mysql_insert_id"));
	this->mysql_errno = (mysql_errno_t)SALoadLibraryFunction(m_hLibrary, "mysql_errno"); SALibraryFunctionAssert(this->mysql_errno != NULL, _TSA("mysql_errno"));
	this->mysql_error = (mysql_error_t)SALoadLibraryFunction(m_hLibrary, "mysql_error"); SALibraryFunctionAssert(this->mysql_error != NULL, _TSA("mysql_error"));
	this->mysql_info = (mysql_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_info"); SALibraryFunctionAssert(this->mysql_info != NULL, _TSA("mysql_info"));
	this->mysql_thread_id = (mysql_thread_id_t)SALoadLibraryFunction(m_hLibrary, "mysql_thread_id"); SALibraryFunctionAssert(this->mysql_thread_id != NULL, _TSA("mysql_thread_id"));
	this->mysql_character_set_name = (mysql_character_set_name_t)SALoadLibraryFunction(m_hLibrary, "mysql_character_set_name"); //SALibraryFunctionAssert(this->mysql_character_set_name != NULL, _TSA("mysql_character_set_name"));
	this->mysql_init = (mysql_init_t)SALoadLibraryFunction(m_hLibrary, "mysql_init"); SALibraryFunctionAssert(this->mysql_init != NULL, _TSA("mysql_init"));
	this->mysql_ssl_set = (mysql_ssl_set_t)SALoadLibraryFunction(m_hLibrary, "mysql_ssl_set"); //SALibraryFunctionAssert(this->mysql_ssl_set != NULL, _TSA("mysql_ssl_set"));
	this->mysql_connect = (mysql_connect_t)SALoadLibraryFunction(m_hLibrary, "mysql_connect"); //SALibraryFunctionAssert(this->mysql_connect != NULL, _TSA("mysql_connect"));
	this->mysql_change_user = (mysql_change_user_t)SALoadLibraryFunction(m_hLibrary, "mysql_change_user"); //SALibraryFunctionAssert(this->mysql_change_user != NULL, _TSA("mysql_change_user"));

	this->mysql_get_server_info = (mysql_get_server_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_get_server_info"); SALibraryFunctionAssert(this->mysql_get_server_info != NULL, _TSA("mysql_get_server_info"));
	this->mysql_get_client_info = (mysql_get_client_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_get_client_info"); SALibraryFunctionAssert(this->mysql_get_client_info != NULL, _TSA("mysql_get_client_info"));
	this->mysql_get_host_info = (mysql_get_host_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_get_host_info"); SALibraryFunctionAssert(this->mysql_get_host_info != NULL, _TSA("mysql_get_host_info"));
	this->mysql_get_proto_info = (mysql_get_proto_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_get_proto_info"); SALibraryFunctionAssert(this->mysql_get_proto_info != NULL, _TSA("mysql_get_proto_info"));

	long version = SAExtractVersionFromString(this->mysql_get_client_info());

	if (version < 0x00030016) // < 3.22
	{
		this->mysql_real_connect1 = (mysql_real_connect1_t)SALoadLibraryFunction(m_hLibrary, "mysql_real_connect"); SALibraryFunctionAssert(this->mysql_real_connect1 != NULL, _TSA("mysql_real_connect1"));
		this->mysql_real_connect2 = NULL;
	}
	else
	{
		this->mysql_real_connect1 = NULL;
		this->mysql_real_connect2 = (mysql_real_connect2_t)SALoadLibraryFunction(m_hLibrary, "mysql_real_connect"); SALibraryFunctionAssert(this->mysql_real_connect2 != NULL, _TSA("mysql_real_connect2"));
	}

	this->mysql_close = (mysql_close_t)SALoadLibraryFunction(m_hLibrary, "mysql_close"); SALibraryFunctionAssert(this->mysql_close != NULL, _TSA("mysql_close"));
	this->mysql_next_result = (mysql_next_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_next_result"); //SALibraryFunctionAssert(this->mysql_next_result != NULL, _TSA("mysql_next_result"));
	this->mysql_select_db = (mysql_select_db_t)SALoadLibraryFunction(m_hLibrary, "mysql_select_db"); SALibraryFunctionAssert(this->mysql_select_db != NULL, _TSA("mysql_select_db"));
	this->mysql_query = (mysql_query_t)SALoadLibraryFunction(m_hLibrary, "mysql_query"); SALibraryFunctionAssert(this->mysql_query != NULL, _TSA("mysql_query"));
	this->mysql_send_query = (mysql_send_query_t)SALoadLibraryFunction(m_hLibrary, "mysql_send_query"); //SALibraryFunctionAssert(this->mysql_send_query != NULL, _TSA("mysql_send_query"));
	this->mysql_read_query_result = (mysql_read_query_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_read_query_result"); //SALibraryFunctionAssert(this->mysql_read_query_result != NULL, _TSA("mysql_read_query_result"));
	this->mysql_real_query = (mysql_real_query_t)SALoadLibraryFunction(m_hLibrary, "mysql_real_query"); SALibraryFunctionAssert(this->mysql_real_query != NULL, _TSA("mysql_real_query"));
	this->mysql_create_db = (mysql_create_db_t)SALoadLibraryFunction(m_hLibrary, "mysql_create_db"); // SALibraryFunctionAssert(this->mysql_create_db != NULL, _TSA("mysql_create_db")); // deprecated
	this->mysql_drop_db = (mysql_drop_db_t)SALoadLibraryFunction(m_hLibrary, "mysql_drop_db"); // SALibraryFunctionAssert(this->mysql_drop_db != NULL, _TSA("mysql_drop_db"));
	this->mysql_shutdown = (mysql_shutdown_t)SALoadLibraryFunction(m_hLibrary, "mysql_shutdown"); SALibraryFunctionAssert(this->mysql_shutdown != NULL, _TSA("mysql_shutdown"));
	this->mysql_dump_debug_info = (mysql_dump_debug_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_dump_debug_info"); SALibraryFunctionAssert(this->mysql_dump_debug_info != NULL, _TSA("mysql_dump_debug_info"));
	this->mysql_refresh = (mysql_refresh_t)SALoadLibraryFunction(m_hLibrary, "mysql_refresh"); SALibraryFunctionAssert(this->mysql_refresh != NULL, _TSA("mysql_refresh"));
	this->mysql_kill = (mysql_kill_t)SALoadLibraryFunction(m_hLibrary, "mysql_kill"); SALibraryFunctionAssert(this->mysql_kill != NULL, _TSA("mysql_kill"));
	this->mysql_ping = (mysql_ping_t)SALoadLibraryFunction(m_hLibrary, "mysql_ping"); SALibraryFunctionAssert(this->mysql_ping != NULL, _TSA("mysql_ping"));
	this->mysql_stat = (mysql_stat_t)SALoadLibraryFunction(m_hLibrary, "mysql_stat"); SALibraryFunctionAssert(this->mysql_stat != NULL, _TSA("mysql_stat"));

	this->mysql_list_dbs = (mysql_list_dbs_t)SALoadLibraryFunction(m_hLibrary, "mysql_list_dbs"); SALibraryFunctionAssert(this->mysql_list_dbs != NULL, _TSA("mysql_list_dbs"));
	this->mysql_list_tables = (mysql_list_tables_t)SALoadLibraryFunction(m_hLibrary, "mysql_list_tables"); SALibraryFunctionAssert(this->mysql_list_tables != NULL, _TSA("mysql_list_tables"));
	this->mysql_list_fields = (mysql_list_fields_t)SALoadLibraryFunction(m_hLibrary, "mysql_list_fields"); SALibraryFunctionAssert(this->mysql_list_fields != NULL, _TSA("mysql_list_fields"));
	this->mysql_list_processes = (mysql_list_processes_t)SALoadLibraryFunction(m_hLibrary, "mysql_list_processes"); SALibraryFunctionAssert(this->mysql_list_processes != NULL, _TSA("mysql_list_processes"));
	this->mysql_store_result = (mysql_store_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_store_result"); SALibraryFunctionAssert(this->mysql_store_result != NULL, _TSA("mysql_store_result"));
	this->mysql_use_result = (mysql_use_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_use_result"); SALibraryFunctionAssert(this->mysql_use_result != NULL, _TSA("mysql_use_result"));
	this->mysql_options = (mysql_options_t)SALoadLibraryFunction(m_hLibrary, "mysql_options"); SALibraryFunctionAssert(this->mysql_options != NULL, _TSA("mysql_options"));
	this->mysql_free_result = (mysql_free_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_free_result"); SALibraryFunctionAssert(this->mysql_free_result != NULL, _TSA("mysql_free_result"));
	this->mysql_data_seek = (mysql_data_seek_t)SALoadLibraryFunction(m_hLibrary, "mysql_data_seek"); SALibraryFunctionAssert(this->mysql_data_seek != NULL, _TSA("mysql_data_seek"));
	this->mysql_row_seek = (mysql_row_seek_t)SALoadLibraryFunction(m_hLibrary, "mysql_row_seek"); SALibraryFunctionAssert(this->mysql_row_seek != NULL, _TSA("mysql_row_seek"));
	this->mysql_field_seek = (mysql_field_seek_t)SALoadLibraryFunction(m_hLibrary, "mysql_field_seek"); SALibraryFunctionAssert(this->mysql_field_seek != NULL, _TSA("mysql_field_seek"));
	this->mysql_fetch_row = (mysql_fetch_row_t)SALoadLibraryFunction(m_hLibrary, "mysql_fetch_row"); SALibraryFunctionAssert(this->mysql_fetch_row != NULL, _TSA("mysql_fetch_row"));
	this->mysql_fetch_lengths = (mysql_fetch_lengths_t)SALoadLibraryFunction(m_hLibrary, "mysql_fetch_lengths"); SALibraryFunctionAssert(this->mysql_fetch_lengths != NULL, _TSA("mysql_fetch_lengths"));
	this->mysql_fetch_field = (mysql_fetch_field_t)SALoadLibraryFunction(m_hLibrary, "mysql_fetch_field"); SALibraryFunctionAssert(this->mysql_fetch_field != NULL, _TSA("mysql_fetch_field"));
	this->mysql_escape_string = (mysql_escape_string_t)SALoadLibraryFunction(m_hLibrary, "mysql_escape_string"); SALibraryFunctionAssert(this->mysql_escape_string != NULL, _TSA("mysql_escape_string"));
	this->mysql_real_escape_string = (mysql_real_escape_string_t)SALoadLibraryFunction(m_hLibrary, "mysql_real_escape_string"); //SALibraryFunctionAssert(this->mysql_real_escape_string != NULL, _TSA("mysql_real_escape_string"));
	this->mysql_debug = (mysql_debug_t)SALoadLibraryFunction(m_hLibrary, "mysql_debug"); SALibraryFunctionAssert(this->mysql_debug != NULL, _TSA("mysql_debug"));
	this->mysql_odbc_escape_string = (mysql_odbc_escape_string_t)SALoadLibraryFunction(m_hLibrary, "mysql_odbc_escape_string"); //SALibraryFunctionAssert(this->mysql_odbc_escape_string != NULL, _TSA("mysql_odbc_escape_string"));
	this->myodbc_remove_escape = (myodbc_remove_escape_t)SALoadLibraryFunction(m_hLibrary, "myodbc_remove_escape"); // SALibraryFunctionAssert(this->myodbc_remove_escape != NULL, _TSA("myodbc_remove_escape"));

	this->mysql_thread_init = (mysql_thread_init_t)SALoadLibraryFunction(m_hLibrary, "mysql_thread_init");
	this->mysql_thread_end = (mysql_thread_end_t)SALoadLibraryFunction(m_hLibrary, "mysql_thread_end");
	this->mysql_thread_safe = (mysql_thread_safe_t)SALoadLibraryFunction(m_hLibrary, "mysql_thread_safe"); SALibraryFunctionAssert(this->mysql_thread_safe != NULL, _TSA("mysql_thread_safe"));

	this->mysql_server_init = (mysql_server_init_t)SALoadLibraryFunction(m_hLibrary, "mysql_server_init");
	this->mysql_server_end = (mysql_server_end_t)SALoadLibraryFunction(m_hLibrary, "mysql_server_end");
	this->mysql_set_character_set = (mysql_set_character_set_t)SALoadLibraryFunction(m_hLibrary, "mysql_set_character_set");

	// MySQL statement API functions
	this->mysql_stmt_init = (mysql_stmt_init_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_init");
	this->mysql_stmt_prepare = (mysql_stmt_prepare_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_prepare");
	this->mysql_stmt_execute = (mysql_stmt_execute_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_execute");
	this->mysql_stmt_fetch = (mysql_stmt_fetch_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_fetch");
	this->mysql_stmt_fetch_column = (mysql_stmt_fetch_column_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_fetch_column");
	this->mysql_stmt_store_result = (mysql_stmt_store_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_store_result");
	this->mysql_stmt_param_count = (mysql_stmt_param_count_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_param_count");
	this->mysql_stmt_attr_set = (mysql_stmt_attr_set_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_attr_set");
	this->mysql_stmt_attr_get = (mysql_stmt_attr_get_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_attr_get");
	this->mysql_stmt_bind_param = (mysql_stmt_bind_param_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_bind_param");
	this->mysql_stmt_bind_result = (mysql_stmt_bind_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_bind_result");
	this->mysql_stmt_close = (mysql_stmt_close_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_close");
	this->mysql_stmt_reset = (mysql_stmt_reset_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_reset");
	this->mysql_stmt_free_result = (mysql_stmt_free_result_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_free_result");
	this->mysql_stmt_send_long_data = (mysql_stmt_send_long_data_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_send_long_data");
	this->mysql_stmt_result_metadata = (mysql_stmt_result_metadata_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_result_metadata");
	this->mysql_stmt_param_metadata = (mysql_stmt_param_metadata_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_param_metadata");
	this->mysql_stmt_errno = (mysql_stmt_errno_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_errno");
	this->mysql_stmt_error = (mysql_stmt_error_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_error");
	this->mysql_stmt_sqlstate = (mysql_stmt_sqlstate_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_sqlstate");
	this->mysql_stmt_row_seek = (mysql_stmt_row_seek_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_row_seek");
	this->mysql_stmt_row_tell = (mysql_stmt_row_tell_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_row_tell");
	this->mysql_stmt_data_seek = (mysql_stmt_data_seek_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_data_seek");
	this->mysql_stmt_num_rows = (mysql_stmt_num_rows_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_num_rows");
	this->mysql_stmt_affected_rows = (mysql_stmt_affected_rows_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_affected_rows");
	this->mysql_stmt_insert_id = (mysql_stmt_insert_id_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_insert_id");
	this->mysql_stmt_field_count = (mysql_stmt_field_count_t)SALoadLibraryFunction(m_hLibrary, "mysql_stmt_field_count");

	this->mysql_get_character_set_info = (mysql_get_character_set_info_t)SALoadLibraryFunction(m_hLibrary, "mysql_get_character_set_info");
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

#ifdef SQLAPI_WINDOWS
			try
			{
				m_nDLLVersionLoaded = SAGetFileVersionFromString(sLibName);
			}
			catch (SAException&)
			{
				// DO NOTHING!
			}
#endif

			LoadAPI();
		}
	}

	if (!m_bEnvInitialized)
		InitEnv(pOptions);
}

/*virtual */
void myAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_bEnvInitialized)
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

myAPI::myAPI()
{
	m_hLibrary = NULL;
	m_bEnvInitialized = false;

	ResetAPI();
}

/*virtual */
long myAPI::GetClientVersion() const
{
	if (this->mysql_get_client_info)
	{
		const char* sClientVer = this->mysql_get_client_info();
		char* sPoint;
		short nMajor = (short)strtol(sClientVer, &sPoint, 10);
		assert(*sPoint == '.');
		sPoint++;
		short nMinor = (short)strtol(sPoint, &sPoint, 10);
		return nMinor + (nMajor << 16);
	}

	return m_nDLLVersionLoaded;
}

void myAPI::InitEnv(const SAOptions* pOptions)
{
	SAString sValue = pOptions->Option(_TSA("SkipServerInit"));
	if (NULL != this->mysql_server_init &&
		0 != sValue.CompareNoCase(_TSA("TRUE")) && 0 != sValue.CompareNoCase(_TSA("1")))
		this->mysql_server_init(0, NULL, NULL);


	m_bEnvInitialized = true;
}

void myAPI::UnInitEnv()
{
	if (NULL != this->mysql_server_end)
		this->mysql_server_end();

	m_bEnvInitialized = false;
}

void myAPI::ResetAPI()
{
	m_nDLLVersionLoaded = 0l;

	this->mysql_num_rows = NULL;
	this->mysql_num_fields = NULL;
	this->mysql_eof = NULL;
	this->mysql_fetch_field_direct = NULL;
	this->mysql_fetch_fields = NULL;
	this->mysql_row_tell = NULL;
	this->mysql_field_tell = NULL;
	this->mysql_field_count = NULL;
	this->mysql_affected_rows = NULL;
	this->mysql_insert_id = NULL;
	this->mysql_errno = NULL;
	this->mysql_error = NULL;
	this->mysql_info = NULL;
	this->mysql_thread_id = NULL;
	this->mysql_character_set_name = NULL;
	this->mysql_init = NULL;
	this->mysql_ssl_set = NULL;
	this->mysql_connect = NULL;
	this->mysql_change_user = NULL;
	this->mysql_real_connect1 = NULL;
	this->mysql_real_connect2 = NULL;
	this->mysql_close = NULL;
	this->mysql_next_result = NULL;
	this->mysql_select_db = NULL;
	this->mysql_query = NULL;
	this->mysql_send_query = NULL;
	this->mysql_read_query_result = NULL;
	this->mysql_real_query = NULL;
	this->mysql_create_db = NULL;
	this->mysql_drop_db = NULL;
	this->mysql_shutdown = NULL;
	this->mysql_dump_debug_info = NULL;
	this->mysql_refresh = NULL;
	this->mysql_kill = NULL;
	this->mysql_ping = NULL;
	this->mysql_stat = NULL;
	this->mysql_get_server_info = NULL;
	this->mysql_get_client_info = NULL;
	this->mysql_get_host_info = NULL;
	this->mysql_get_proto_info = NULL;
	this->mysql_list_dbs = NULL;
	this->mysql_list_tables = NULL;
	this->mysql_list_fields = NULL;
	this->mysql_list_processes = NULL;
	this->mysql_store_result = NULL;
	this->mysql_use_result = NULL;
	this->mysql_options = NULL;
	this->mysql_free_result = NULL;
	this->mysql_data_seek = NULL;
	this->mysql_row_seek = NULL;
	this->mysql_field_seek = NULL;
	this->mysql_fetch_row = NULL;
	this->mysql_fetch_lengths = NULL;
	this->mysql_fetch_field = NULL;
	this->mysql_escape_string = NULL;
	this->mysql_real_escape_string = NULL;
	this->mysql_debug = NULL;
	this->mysql_odbc_escape_string = NULL;
	this->myodbc_remove_escape = NULL;
	this->mysql_thread_init = NULL;
	this->mysql_thread_end = NULL;
	this->mysql_thread_safe = NULL;
	this->mysql_server_init = NULL;
	this->mysql_server_end = NULL;
	this->mysql_set_character_set = NULL;
	// MySQL statement API functions
	this->mysql_stmt_init = NULL;
	this->mysql_stmt_prepare = NULL;
	this->mysql_stmt_execute = NULL;
	this->mysql_stmt_fetch = NULL;
	this->mysql_stmt_fetch_column = NULL;
	this->mysql_stmt_store_result = NULL;
	this->mysql_stmt_param_count = NULL;
	this->mysql_stmt_attr_set = NULL;
	this->mysql_stmt_attr_get = NULL;
	this->mysql_stmt_bind_param = NULL;
	this->mysql_stmt_bind_result = NULL;
	this->mysql_stmt_close = NULL;
	this->mysql_stmt_reset = NULL;
	this->mysql_stmt_free_result = NULL;
	this->mysql_stmt_send_long_data = NULL;
	this->mysql_stmt_result_metadata = NULL;
	this->mysql_stmt_param_metadata = NULL;
	this->mysql_stmt_errno = NULL;
	this->mysql_stmt_error = NULL;
	this->mysql_stmt_sqlstate = NULL;
	this->mysql_stmt_row_seek = NULL;
	this->mysql_stmt_row_tell = NULL;
	this->mysql_stmt_data_seek = NULL;
	this->mysql_stmt_num_rows = NULL;
	this->mysql_stmt_affected_rows = NULL;
	this->mysql_stmt_insert_id = NULL;
	this->mysql_stmt_field_count = NULL;

	this->mysql_get_character_set_info = NULL;
}

void myAPI::Check(MYSQL* mysql)
{
	Check(SAString(), mysql);
}

void myAPI::Check(const SAString& sCommandText, MYSQL* mysql)
{
	assert(mysql);

	unsigned int nErr = this->mysql_errno(mysql);
	if (nErr)
	{
		SAString sMsg;
#ifdef SA_UNICODE_WITH_UTF8
		sMsg.SetUTF8Chars(this->mysql_error(mysql));
#else
		sMsg = SAString(this->mysql_error(mysql));
#endif
		throw SAException(SA_DBMS_API_Error, nErr, sCommandText, -1, sMsg);
	}
}

void  myAPI::Check(MYSQL_STMT* stmt)
{
	Check(SAString(), stmt);
}

void  myAPI::Check(const SAString& sCommandText, MYSQL_STMT* stmt)
{
	assert(stmt);

	unsigned int nErr = this->mysql_stmt_errno(stmt);
	if (nErr)
	{
		SAString sMsg;
#ifdef SA_UNICODE_WITH_UTF8
		sMsg.SetUTF8Chars(this->mysql_stmt_error(stmt));
#else
		sMsg = SAString(this->mysql_stmt_error(stmt));
#endif
		throw SAException(SA_DBMS_API_Error, nErr, sCommandText, -1, sMsg);
	}
}

void myAPI::CancelCommand(const SACommand* pCmd, MYSQL* mysql)
{
	assert(NULL != pCmd);

	SAConnection* pCon = pCmd->Connection();
	assert(NULL != pCon && pCon->Client() == SA_MySQL_Client);

	myConnectionHandles* pConH = (myConnectionHandles*)pCon->NativeHandles();
	assert(NULL != pConH->mysql);

	// restore working connection (may sleep)
	this->mysql_ping(mysql);

	if (this->GetClientVersion() >= 0x00050000)
	{
		// send KILL QUERY command
		SAString sKillCmd;
		sKillCmd.Format(_TSA("KILL QUERY %lu"), this->mysql_thread_id(pConH->mysql));

		if (this->mysql_query(mysql, sKillCmd.GetMultiByteChars()))
			Check(mysql);
	}
	else
	{
		// kill connection
		if (this->mysql_kill(mysql, this->mysql_thread_id(pConH->mysql)))
			Check(mysql);
	}

	// try to restore connection
	this->mysql_ping(pConH->mysql);
}

void myAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_MYSQL
	this->mysql_num_rows = ::mysql_num_rows;
	this->mysql_num_fields = ::mysql_num_fields;
	this->mysql_eof = ::mysql_eof;
	this->mysql_fetch_field_direct = ::mysql_fetch_field_direct;
	this->mysql_fetch_fields = ::mysql_fetch_fields;
	this->mysql_row_tell = ::mysql_row_tell;
	this->mysql_field_tell = ::mysql_field_tell;
	this->mysql_field_count = ::mysql_field_count;
	this->mysql_affected_rows = ::mysql_affected_rows;
	this->mysql_insert_id = ::mysql_insert_id;
	this->mysql_errno = ::mysql_errno;
	this->mysql_error = ::mysql_error;
	this->mysql_info = ::mysql_info;
	this->mysql_thread_id = ::mysql_thread_id;
	this->mysql_character_set_name = ::mysql_character_set_name;
	this->mysql_init = ::mysql_init;

	this->mysql_ssl_set = ::mysql_ssl_set;

	/*
	this->mysql_connect = ::mysql_connect;
	this->mysql_change_user = ::mysql_change_user;
	*/

	this->mysql_get_server_info = ::mysql_get_server_info;
	this->mysql_get_client_info = ::mysql_get_client_info;
	this->mysql_get_host_info = ::mysql_get_host_info;
	this->mysql_get_proto_info = ::mysql_get_proto_info;

	/*
	long version = SAExtractVersionFromString(this->mysql_get_client_info());

	if( version < 0x00030016 ) // < 3.22
	{
	this->mysql_real_connect1 = (mysql_real_connect1_t)::GetProcAddress(g_hMySQLDLL, "mysql_real_connect"); assert(this->mysql_real_connect1 != NULL);
	this->mysql_real_connect2 = NULL;
	}
	else
	{
	this->mysql_real_connect1 = NULL;
	this->mysql_real_connect2 = (mysql_real_connect2_t)::GetProcAddress(g_hMySQLDLL, "mysql_real_connect"); assert(this->mysql_real_connect2 != NULL);
	}
	*/
	this->mysql_real_connect1 = NULL;
	this->mysql_real_connect2 = ::mysql_real_connect;

	this->mysql_close = ::mysql_close;
	this->mysql_next_result = ::mysql_next_result;
	this->mysql_select_db = ::mysql_select_db;
	this->mysql_query = ::mysql_query;
	this->mysql_send_query = ::mysql_send_query;
	this->mysql_read_query_result = ::mysql_read_query_result;
	this->mysql_real_query = ::mysql_real_query;
	this->mysql_create_db = NULL; // mysql_create_db; // deprecated
	this->mysql_drop_db = NULL; // mysql_drop_db
	this->mysql_shutdown = ::mysql_shutdown;
	this->mysql_dump_debug_info = ::mysql_dump_debug_info;
	this->mysql_refresh = ::mysql_refresh;
	this->mysql_kill = ::mysql_kill;
	this->mysql_ping = ::mysql_ping;
	this->mysql_stat = ::mysql_stat;

	this->mysql_list_dbs = ::mysql_list_dbs;
	this->mysql_list_tables = ::mysql_list_tables;
	this->mysql_list_fields = ::mysql_list_fields;
	this->mysql_list_processes = ::mysql_list_processes;
	this->mysql_store_result = ::mysql_store_result;
	this->mysql_use_result = ::mysql_use_result;
	this->mysql_options = ::mysql_options;
	this->mysql_free_result = ::mysql_free_result;
	this->mysql_data_seek = ::mysql_data_seek;
	this->mysql_row_seek = ::mysql_row_seek;
	this->mysql_field_seek = ::mysql_field_seek;
	this->mysql_fetch_row = ::mysql_fetch_row;
	this->mysql_fetch_lengths = ::mysql_fetch_lengths;
	this->mysql_fetch_field = ::mysql_fetch_field;
	this->mysql_escape_string = ::mysql_escape_string;
	this->mysql_real_escape_string = ::mysql_real_escape_string; // ???
	this->mysql_debug = ::mysql_debug;
	//this->mysql_odbc_escape_string = ::mysql_odbc_escape_string;
	//this->myodbc_remove_escape = ::myodbc_remove_escape;

	this->mysql_thread_init = ::mysql_thread_init;
	this->mysql_thread_end = ::mysql_thread_end;
	this->mysql_thread_safe = ::mysql_thread_safe;

	this->mysql_server_init = ::mysql_server_init;
	this->mysql_server_end = ::mysql_server_end;

	this->mysql_set_character_set = ::mysql_set_character_set;

	// MySQL statement API functions
	this->mysql_stmt_init = ::mysql_stmt_init;
	this->mysql_stmt_prepare = ::mysql_stmt_prepare;
	this->mysql_stmt_execute = ::mysql_stmt_execute;
	this->mysql_stmt_fetch = ::mysql_stmt_fetch;
	this->mysql_stmt_fetch_column = ::mysql_stmt_fetch_column;
	this->mysql_stmt_store_result = ::mysql_stmt_store_result;
	this->mysql_stmt_param_count = ::mysql_stmt_param_count;
	this->mysql_stmt_attr_set = ::mysql_stmt_attr_set;
	this->mysql_stmt_attr_get = ::mysql_stmt_attr_get;
	this->mysql_stmt_bind_param = ::mysql_stmt_bind_param;
	this->mysql_stmt_bind_result = ::mysql_stmt_bind_result;
	this->mysql_stmt_close = ::mysql_stmt_close;
	this->mysql_stmt_reset = ::mysql_stmt_reset;
	this->mysql_stmt_free_result = ::mysql_stmt_free_result;
	this->mysql_stmt_send_long_data = ::mysql_stmt_send_long_data;
	this->mysql_stmt_result_metadata = ::mysql_stmt_result_metadata;
	this->mysql_stmt_param_metadata = ::mysql_stmt_param_metadata;
	this->mysql_stmt_errno = ::mysql_stmt_errno;
	this->mysql_stmt_error = ::mysql_stmt_error;
	this->mysql_stmt_sqlstate = ::mysql_stmt_sqlstate;
	this->mysql_stmt_row_seek = ::mysql_stmt_row_seek;
	this->mysql_stmt_row_tell = ::mysql_stmt_row_tell;
	this->mysql_stmt_data_seek = ::mysql_stmt_data_seek;
	this->mysql_stmt_num_rows = ::mysql_stmt_num_rows;
	this->mysql_stmt_affected_rows = ::mysql_stmt_affected_rows;
	this->mysql_stmt_insert_id = ::mysql_stmt_insert_id;
	this->mysql_stmt_field_count = ::mysql_stmt_field_count;

	this->mysql_get_character_set_info = ::mysql_get_character_set_info;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_MYSQL
}

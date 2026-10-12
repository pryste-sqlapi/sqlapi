// slAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <sl3API.h>

#ifdef SQLAPI_WINDOWS
static const SAChar* g_sSQLiteDLLNames = _TSA("sqlite3.dll");
#else
static const char* g_sSQLiteDLLNames =
#if defined(SQLAPI_LINUX)
"libsqlite3" SHARED_OBJ_EXT ".0:libsqlite3" SHARED_OBJ_EXT;
#else
"libsqlite3" SHARED_OBJ_EXT;
#endif
#endif


//////////////////////////////////////////////////////////////////////
// sl3ConnectionHandles Class
//////////////////////////////////////////////////////////////////////
sl3ConnectionHandles::sl3ConnectionHandles()
{
	pDb = NULL;
}

//////////////////////////////////////////////////////////////////////
// sl3CommandHandles Class
//////////////////////////////////////////////////////////////////////
sl3CommandHandles::sl3CommandHandles()
{
	pStmt = NULL;
}

//////////////////////////////////////////////////////////////////////
// sl3API Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void sl3API::LoadAPI()
{
	this->sqlite3_open = (sqlite3_open_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_open16");
#else
		"sqlite3_open");
#endif
	SALibraryFunctionAssert(this->sqlite3_open != NULL, _TSA("sqlite3_open"));
	this->sqlite3_open_v2 = (sqlite3_open_v2_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_open_v2");
	this->sqlite3_libversion = (sqlite3_libversion_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_libversion"); SALibraryFunctionAssert(this->sqlite3_libversion != NULL, _TSA("sqlite3_libversion"));
	this->sqlite3_libversion_number = (sqlite3_libversion_number_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_libversion_number"); SALibraryFunctionAssert(this->sqlite3_libversion_number != NULL, _TSA("sqlite3_libversion_number"));
	this->sqlite3_errcode = (sqlite3_errcode_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_errcode"); SALibraryFunctionAssert(this->sqlite3_errcode != NULL, _TSA("sqlite3_errcode"));
	this->sqlite3_errmsg = (sqlite3_errmsg_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_errmsg16");
#else
		"sqlite3_errmsg");
#endif
	SALibraryFunctionAssert(this->sqlite3_errmsg != NULL, _TSA("sqlite3_errmsg"));
	this->sqlite3_close = (sqlite3_close_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_close"); SALibraryFunctionAssert(this->sqlite3_close != NULL, _TSA("sqlite3_close"));
	this->sqlite3_exec = (sqlite3_exec_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_exec"); SALibraryFunctionAssert(this->sqlite3_exec != NULL, _TSA("sqlite3_exec"));
	this->sqlite3_prepare = (sqlite3_prepare_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_prepare16_v2");
#else
		"sqlite3_prepare_v2");
#endif
	if (NULL == this->sqlite3_prepare)
		this->sqlite3_prepare = (sqlite3_prepare_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
			"sqlite3_prepare16");
#else
		"sqlite3_prepare");
#endif
	this->sqlite3_prepare_v3 = (sqlite3_prepare_v3_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_prepare16_v3");
#else
		"sqlite3_prepare_v3");
#endif
	SALibraryFunctionAssert(this->sqlite3_prepare != NULL || this->sqlite3_prepare_v3 != NULL, _TSA("sqlite3_prepare"));
	this->sqlite3_bind_parameter_index = (sqlite3_bind_parameter_index_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_parameter_index"); SALibraryFunctionAssert(this->sqlite3_bind_parameter_index != NULL, _TSA("sqlite3_bind_parameter_index"));
	this->sqlite3_column_count = (sqlite3_column_count_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_count"); SALibraryFunctionAssert(this->sqlite3_column_count != NULL, _TSA("sqlite3_column_count"));
	this->sqlite3_column_name = (sqlite3_column_name_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_column_name16");
#else
		"sqlite3_column_name");
#endif
	SALibraryFunctionAssert(this->sqlite3_column_name != NULL, _TSA("sqlite3_column_name"));
	this->sqlite3_column_type = (sqlite3_column_type_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_type"); SALibraryFunctionAssert(this->sqlite3_column_type != NULL, _TSA("sqlite3_column_type"));
	this->sqlite3_column_bytes = (sqlite3_column_bytes_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_column_bytes16");
#else
		"sqlite3_column_bytes");
#endif
	SALibraryFunctionAssert(this->sqlite3_column_bytes != NULL, _TSA("sqlite3_column_bytes"));
	this->sqlite3_step = (sqlite3_step_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_step"); SALibraryFunctionAssert(this->sqlite3_step != NULL, _TSA("sqlite3_step"));
	this->sqlite3_db_handle = (sqlite3_db_handle_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_db_handle"); SALibraryFunctionAssert(this->sqlite3_db_handle != NULL, _TSA("sqlite3_db_handle"));
	this->sqlite3_reset = (sqlite3_reset_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_reset"); SALibraryFunctionAssert(this->sqlite3_reset != NULL, _TSA("sqlite3_reset"));
	this->sqlite3_clear_bindings = (sqlite3_clear_bindings_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_clear_bindings"); SALibraryFunctionAssert(this->sqlite3_clear_bindings != NULL, _TSA("sqlite3_clear_bindings"));
	this->sqlite3_finalize = (sqlite3_finalize_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_finalize"); SALibraryFunctionAssert(this->sqlite3_finalize != NULL, _TSA("sqlite3_finalize"));
	this->sqlite3_interrupt = (sqlite3_interrupt_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_interrupt"); SALibraryFunctionAssert(this->sqlite3_interrupt != NULL, _TSA("sqlite3_interrupt"));
	this->sqlite3_changes = (sqlite3_changes_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_changes"); SALibraryFunctionAssert(this->sqlite3_changes != NULL, _TSA("sqlite3_changes"));
	this->sqlite3_changes64 = (sqlite3_changes64_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_changes64");
	this->sqlite3_bind_parameter_count = (sqlite3_bind_parameter_count_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_parameter_count"); SALibraryFunctionAssert(this->sqlite3_bind_parameter_count != NULL, _TSA("sqlite3_bind_parameter_count"));
	this->sqlite3_bind_parameter_name = (sqlite3_bind_parameter_name_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_parameter_name"); SALibraryFunctionAssert(this->sqlite3_bind_parameter_name != NULL, _TSA("sqlite3_bind_parameter_name"));
	this->sqlite3_get_autocommit = (sqlite3_get_autocommit_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_get_autocommit"); SALibraryFunctionAssert(this->sqlite3_get_autocommit != NULL, _TSA("sqlite3_get_autocommit"));
	this->sqlite3_column_int64 = (sqlite3_column_int64_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_int64"); SALibraryFunctionAssert(this->sqlite3_column_int64 != NULL, _TSA("sqlite3_column_int64"));
	this->sqlite3_column_double = (sqlite3_column_double_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_double"); SALibraryFunctionAssert(this->sqlite3_column_double != NULL, _TSA("sqlite3_column_double"));
	this->sqlite3_column_blob = (sqlite3_column_blob_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_blob"); SALibraryFunctionAssert(this->sqlite3_column_blob != NULL, _TSA("sqlite3_column_blob"));
	this->sqlite3_column_text = (sqlite3_column_text_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_column_text16");
#else
		"sqlite3_column_text");
#endif
	SALibraryFunctionAssert(this->sqlite3_column_text != NULL, _TSA("sqlite3_column_text"));
	this->sqlite3_bind_blob = (sqlite3_bind_blob_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_blob"); SALibraryFunctionAssert(this->sqlite3_bind_blob != NULL, _TSA("sqlite3_bind_blob"));
	this->sqlite3_bind_double = (sqlite3_bind_double_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_double"); SALibraryFunctionAssert(this->sqlite3_bind_double != NULL, _TSA("sqlite3_bind_double"));
	this->sqlite3_bind_int = (sqlite3_bind_int_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_int"); SALibraryFunctionAssert(this->sqlite3_bind_int != NULL, _TSA("sqlite3_bind_int"));
	this->sqlite3_bind_int64 = (sqlite3_bind_int64_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_int64"); SALibraryFunctionAssert(this->sqlite3_bind_int64 != NULL, _TSA("sqlite3_bind_int64"));
	this->sqlite3_bind_null = (sqlite3_bind_null_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_bind_null"); SALibraryFunctionAssert(this->sqlite3_bind_null != NULL, _TSA("sqlite3_bind_null"));
	this->sqlite3_bind_text = (sqlite3_bind_text_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_bind_text16");
#else
		"sqlite3_bind_text");
#endif
	SALibraryFunctionAssert(this->sqlite3_bind_text != NULL, _TSA("sqlite3_bind_text"));

	this->sqlite3_busy_handler = (sqlite3_busy_handler_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_busy_handler"); SALibraryFunctionAssert(this->sqlite3_busy_handler != NULL, _TSA("sqlite3_busy_handler"));
	this->sqlite3_busy_timeout = (sqlite3_busy_timeout_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_busy_timeout"); SALibraryFunctionAssert(this->sqlite3_busy_timeout != NULL, _TSA("sqlite3_busy_timeout"));
	this->sqlite3_threadsafe = (sqlite3_threadsafe_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_threadsafe"); SALibraryFunctionAssert(this->sqlite3_threadsafe != NULL, _TSA("sqlite3_threadsafe"));
	this->sqlite3_last_insert_rowid = (sqlite3_last_insert_rowid_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_last_insert_rowid"); SALibraryFunctionAssert(this->sqlite3_last_insert_rowid != NULL, _TSA("sqlite3_last_insert_rowid"));

	this->sqlite3_column_decltype = (sqlite3_column_decltype_t)SALoadLibraryFunction(m_hLibrary,
#ifdef SA_UNICODE
		"sqlite3_column_decltype16");
#else
		"sqlite3_column_decltype");
#endif
	SALibraryFunctionAssert(this->sqlite3_column_decltype != NULL, _TSA("sqlite3_column_decltype"));

	this->sqlite3_backup_init = (sqlite3_backup_init_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_backup_init");
	this->sqlite3_backup_step = (sqlite3_backup_step_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_backup_step");
	this->sqlite3_backup_finish = (sqlite3_backup_finish_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_backup_finish");
	this->sqlite3_backup_remaining = (sqlite3_backup_remaining_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_backup_remaining");
	this->sqlite3_backup_pagecount = (sqlite3_backup_pagecount_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_backup_pagecount");

	this->sqlite3_table_column_metadata = (sqlite3_table_column_metadata_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_table_column_metadata");
	this->sqlite3_column_database_name = (sqlite3_column_database_name_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_database_name");
	this->sqlite3_column_table_name = (sqlite3_column_table_name_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_table_name");
	this->sqlite3_column_origin_name = (sqlite3_column_origin_name_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_origin_name");

	this->sqlite3_column_value = (sqlite3_column_value_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_column_value");
	this->sqlite3_value_type = (sqlite3_value_type_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_value_type");

	this->sqlite3_update_hook = (sqlite3_update_hook_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_update_hook");

	this->sqlite3_load_extension = (sqlite3_load_extension_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_load_extension");
	this->sqlite3_enable_load_extension = (sqlite3_enable_load_extension_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_enable_load_extension");

	this->sqlite3_key = (sqlite3_key_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_key");
	this->sqlite3_rekey = (sqlite3_rekey_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_rekey");

	this->sqlite3_free = (sqlite3_free_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_free");

	this->sqlite3_memory_used = (sqlite3_memory_used_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_memory_used");
	this->sqlite3_memory_highwater = (sqlite3_memory_highwater_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_memory_highwater");

	this->sqlite3_config = (sqlite3_config_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_config");
	this->sqlite3_initialize = (sqlite3_initialize_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_initialize");
	this->sqlite3_shutdown = (sqlite3_shutdown_t)SALoadLibraryFunction(m_hLibrary, "sqlite3_shutdown");
}

/*virtual */
void sl3API::InitializeClient(const SAOptions* pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLITE.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sSQLiteDLLNames;

			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

			LoadAPI();
		}

		m_bSkipInitialization = pOptions->getOptionValue(SACON_OPTION_SQLITE_SKIP_INIT, false);
		if (NULL != this->sqlite3_initialize && !m_bSkipInitialization)
		{
			this->sqlite3_initialize();
		}
		
	}
}

/*virtual */
void sl3API::UnInitializeClient(const SAPI* pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (NULL != this->sqlite3_shutdown && !m_bSkipInitialization)
	{
		this->sqlite3_shutdown();
	}

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

sl3API::sl3API() : m_hLibrary(NULL), m_bSkipInitialization(false)
{
	ResetAPI();
}

void sl3API::ResetAPI()
{
	this->sqlite3_open = NULL;
	this->sqlite3_libversion = NULL;
	this->sqlite3_libversion_number = NULL;
	this->sqlite3_errcode = NULL;
	this->sqlite3_errmsg = NULL;
	this->sqlite3_close = NULL;
	this->sqlite3_exec = NULL;
	this->sqlite3_prepare = NULL;
	this->sqlite3_prepare_v3 = NULL;
	this->sqlite3_bind_parameter_index = NULL;
	this->sqlite3_column_count = NULL;
	this->sqlite3_column_name = NULL;
	this->sqlite3_column_type = NULL;
	this->sqlite3_column_bytes = NULL;
	this->sqlite3_step = NULL;
	this->sqlite3_db_handle = NULL;
	this->sqlite3_reset = NULL;
	this->sqlite3_clear_bindings = NULL;
	this->sqlite3_finalize = NULL;
	this->sqlite3_interrupt = NULL;
	this->sqlite3_changes = NULL;
	this->sqlite3_column_int64 = NULL;
	this->sqlite3_column_double = NULL;
	this->sqlite3_column_blob = NULL;
	this->sqlite3_column_text = NULL;
	this->sqlite3_bind_blob = NULL;
	this->sqlite3_bind_double = NULL;
	this->sqlite3_bind_int = NULL;
	this->sqlite3_bind_int64 = NULL;
	this->sqlite3_bind_null = NULL;
	this->sqlite3_bind_text = NULL;

	this->sqlite3_busy_handler = NULL;
	this->sqlite3_busy_timeout = NULL;
	this->sqlite3_threadsafe = NULL;
	this->sqlite3_last_insert_rowid = NULL;

	this->sqlite3_column_decltype = NULL;

	this->sqlite3_open_v2 = NULL;

	this->sqlite3_backup_init = NULL;
	this->sqlite3_backup_step = NULL;
	this->sqlite3_backup_finish = NULL;
	this->sqlite3_backup_remaining = NULL;
	this->sqlite3_backup_pagecount = NULL;

	this->sqlite3_table_column_metadata = NULL;
	this->sqlite3_column_database_name = NULL;
	this->sqlite3_column_table_name = NULL;
	this->sqlite3_column_origin_name = NULL;

	this->sqlite3_column_value = NULL;
	this->sqlite3_value_type = NULL;

	this->sqlite3_update_hook = NULL;

	this->sqlite3_load_extension = NULL;
	this->sqlite3_enable_load_extension = NULL;

	this->sqlite3_key = NULL;
	this->sqlite3_rekey = NULL;

	this->sqlite3_free = NULL;

	this->sqlite3_memory_used = NULL;
	this->sqlite3_memory_highwater = NULL;

	this->sqlite3_config = NULL;
	this->sqlite3_initialize = NULL;
	this->sqlite3_shutdown = NULL;

	this->sqlite3_changes64 = NULL;
	this->sqlite3_bind_parameter_count = NULL;
	this->sqlite3_bind_parameter_name = NULL;
	this->sqlite3_get_autocommit = NULL;
}

/*virtual */
int sl3API::GetClientVersion() const
{
	if (NULL != this->sqlite3_libversion_number)
	{
		// SQLite number version = (X*1000000 + Y*1000 + Z)
		int v = this->sqlite3_libversion_number();
		return SA_MAKELONG((v % 100000 / 1000), ((v / 1000000) & 0xFFFF));
	}

	return 0l;
}

void sl3API::LoadStaticAPI()
{
#ifdef SA_STATIC_SQLITE
	this->sqlite3_open = (sqlite3_open_t)
#ifdef SA_UNICODE
		::sqlite3_open16;
#else
		::sqlite3_open;
#endif
	this->sqlite3_open_v2 = (sqlite3_open_v2_t)::sqlite3_open_v2;
	this->sqlite3_libversion = ::sqlite3_libversion;
	this->sqlite3_libversion_number = ::sqlite3_libversion_number;
	this->sqlite3_errcode = ::sqlite3_errcode;
	this->sqlite3_errmsg = (sqlite3_errmsg_t)
#ifdef SA_UNICODE
		::sqlite3_errmsg16;
#else
		::sqlite3_errmsg;
#endif
	this->sqlite3_close = ::sqlite3_close;
	this->sqlite3_exec = ::sqlite3_exec;
	this->sqlite3_prepare_v3 = (sqlite3_prepare_v3_t)
#ifdef SA_UNICODE
		::sqlite3_prepare16_v3;
#else
		::sqlite3_prepare_v3;
#endif
	this->sqlite3_prepare = (sqlite3_prepare_t)
#ifdef SA_UNICODE
		::sqlite3_prepare16_v2;
#else
		::sqlite3_prepare_v2;
#endif
	this->sqlite3_bind_parameter_index = ::sqlite3_bind_parameter_index;
	this->sqlite3_column_count = ::sqlite3_column_count;
	this->sqlite3_column_name = (sqlite3_column_name_t)
#ifdef SA_UNICODE
		::sqlite3_column_name16;
#else
		::sqlite3_column_name;
#endif
	this->sqlite3_column_type = ::sqlite3_column_type;
	this->sqlite3_column_bytes =
#ifdef SA_UNICODE
		::sqlite3_column_bytes16;
#else
		::sqlite3_column_bytes;
#endif
	this->sqlite3_step = ::sqlite3_step;
	this->sqlite3_db_handle = ::sqlite3_db_handle;
	this->sqlite3_reset = ::sqlite3_reset;
	this->sqlite3_clear_bindings = ::sqlite3_clear_bindings;
	this->sqlite3_finalize = ::sqlite3_finalize;
	this->sqlite3_interrupt = ::sqlite3_interrupt;
	this->sqlite3_changes = ::sqlite3_changes;
	this->sqlite3_changes64 = ::sqlite3_changes64;
	this->sqlite3_bind_parameter_count = ::sqlite3_bind_parameter_count;
	this->sqlite3_bind_parameter_name = ::sqlite3_bind_parameter_name;
	this->sqlite3_get_autocommit = ::sqlite3_get_autocommit;
	this->sqlite3_column_int64 = ::sqlite3_column_int64;
	this->sqlite3_column_double = ::sqlite3_column_double;
	this->sqlite3_column_blob = ::sqlite3_column_blob;
	this->sqlite3_column_text = (sqlite3_column_text_t)
#ifdef SA_UNICODE
		::sqlite3_column_text16;
#else
		::sqlite3_column_text;
#endif
	this->sqlite3_bind_blob = ::sqlite3_bind_blob;
	this->sqlite3_bind_double = ::sqlite3_bind_double;
	this->sqlite3_bind_int = ::sqlite3_bind_int;
	this->sqlite3_bind_int64 = ::sqlite3_bind_int64;
	this->sqlite3_bind_null = ::sqlite3_bind_null;
	this->sqlite3_bind_text = (sqlite3_bind_text_t)
#ifdef SA_UNICODE
		::sqlite3_bind_text16;
#else
		::sqlite3_bind_text;
#endif

	this->sqlite3_busy_handler = ::sqlite3_busy_handler;
	this->sqlite3_busy_timeout = ::sqlite3_busy_timeout;
	this->sqlite3_threadsafe = ::sqlite3_threadsafe;
	this->sqlite3_last_insert_rowid = ::sqlite3_last_insert_rowid;

	this->sqlite3_column_decltype = (sqlite3_column_decltype_t)
#ifdef SA_UNICODE
		::sqlite3_column_decltype16;
#else
		::sqlite3_column_decltype;
#endif

	this->sqlite3_open_v2 = ::sqlite3_open_v2;

	this->sqlite3_backup_init = ::sqlite3_backup_init;
	this->sqlite3_backup_step = ::sqlite3_backup_step;
	this->sqlite3_backup_finish = ::sqlite3_backup_finish;
	this->sqlite3_backup_remaining = ::sqlite3_backup_remaining;
	this->sqlite3_backup_pagecount = ::sqlite3_backup_pagecount;

#ifdef SQLITE_ENABLE_COLUMN_METADATA
	this->sqlite3_column_database_name = ::sqlite3_column_database_name;
	this->sqlite3_column_table_name = ::sqlite3_column_table_name;
	this->sqlite3_column_origin_name = ::sqlite3_column_origin_name;
#endif
	this->sqlite3_table_column_metadata = ::sqlite3_table_column_metadata;

	this->sqlite3_column_value = ::sqlite3_column_value;
	this->sqlite3_value_type = ::sqlite3_value_type;

	this->sqlite3_update_hook = ::sqlite3_update_hook;

	this->sqlite3_load_extension = ::sqlite3_load_extension;
	this->sqlite3_enable_load_extension = ::sqlite3_enable_load_extension;

#if SQLITE_HAS_CODEC
	this->sqlite3_key = ::sqlite3_key;
	this->sqlite3_rekey = ::sqlite3_rekey;
#endif

	this->sqlite3_free = ::sqlite3_free;

	this->sqlite3_memory_used = ::sqlite3_memory_used;
	this->sqlite3_memory_highwater = ::sqlite3_memory_highwater;

	this->sqlite3_config = ::sqlite3_config;
	this->sqlite3_initialize = ::sqlite3_initialize;
	this->sqlite3_shutdown = ::sqlite3_shutdown;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_SQLITE
}


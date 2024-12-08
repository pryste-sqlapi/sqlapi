// duckdbAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <duckdbAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sDuckdbDLLNames = _TSA("duckdb.dll");
#else
static const char* g_sDuckdbDLLNames = "libduckdb" SHARED_OBJ_EXT;
#endif


//////////////////////////////////////////////////////////////////////
// duckdbConnectionHandles Class
//////////////////////////////////////////////////////////////////////

duckdbConnectionHandles::duckdbConnectionHandles() : db(NULL), conn(NULL)
{
}

//////////////////////////////////////////////////////////////////////
// asaCommandHandles Class
//////////////////////////////////////////////////////////////////////

duckdbCommandHandles::duckdbCommandHandles()
{
	reset();
}

void duckdbCommandHandles::reset()
{
	stmt = NULL;
	memset(&result, 0, sizeof(result));
}


//////////////////////////////////////////////////////////////////////
// duckdbAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void duckdbAPI::LoadAPI()
{
	this->duckdb_open = (duckdb_open_t)SALoadLibraryFunction(m_hLibrary, "duckdb_open"); SALibraryFunctionAssert(this->duckdb_open != NULL, _TSA("duckdb_open"));
	this->duckdb_close = (duckdb_close_t)SALoadLibraryFunction(m_hLibrary, "duckdb_close"); SALibraryFunctionAssert(this->duckdb_close != NULL, _TSA("duckdb_close"));
	this->duckdb_connect = (duckdb_connect_t)SALoadLibraryFunction(m_hLibrary, "duckdb_connect"); SALibraryFunctionAssert(this->duckdb_connect != NULL, _TSA("duckdb_connect"));
	this->duckdb_disconnect = (duckdb_disconnect_t)SALoadLibraryFunction(m_hLibrary, "duckdb_disconnect"); SALibraryFunctionAssert(this->duckdb_disconnect != NULL, _TSA("duckdb_disconnect"));
	this->duckdb_query = (duckdb_query_t)SALoadLibraryFunction(m_hLibrary, "duckdb_query"); SALibraryFunctionAssert(this->duckdb_query!= NULL, _TSA("duckdb_query"));
	this->duckdb_destroy_result = (duckdb_destroy_result_t)SALoadLibraryFunction(m_hLibrary, "duckdb_destroy_result"); SALibraryFunctionAssert(this->duckdb_destroy_result!= NULL, _TSA("duckdb_destroy_result"));
	this->duckdb_column_name = (duckdb_column_name_t)SALoadLibraryFunction(m_hLibrary, "duckdb_column_name"); SALibraryFunctionAssert(this->duckdb_column_name!= NULL, _TSA("duckdb_column_name"));
	this->duckdb_value_boolean = (duckdb_value_boolean_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_boolean"); SALibraryFunctionAssert(this->duckdb_value_boolean!= NULL, _TSA("duckdb_value_boolean"));
	this->duckdb_value_int8 = (duckdb_value_int8_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_int8"); SALibraryFunctionAssert(this->duckdb_value_int8!= NULL, _TSA("duckdb_value_int8"));
	this->duckdb_value_int16 = (duckdb_value_int16_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_int16"); SALibraryFunctionAssert(this->duckdb_value_int16!= NULL, _TSA("duckdb_value_int16"));
	this->duckdb_value_int32 = (duckdb_value_int32_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_int32"); SALibraryFunctionAssert(this->duckdb_value_int32!= NULL, _TSA("duckdb_value_int32"));
	this->duckdb_value_int64 = (duckdb_value_int64_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_int64"); SALibraryFunctionAssert(this->duckdb_value_int64!= NULL, _TSA("duckdb_value_int64"));
	this->duckdb_value_uint8 = (duckdb_value_uint8_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_uint8"); SALibraryFunctionAssert(this->duckdb_value_uint8 != NULL, _TSA("duckdb_value_uint8"));
	this->duckdb_value_uint16 = (duckdb_value_uint16_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_uint16"); SALibraryFunctionAssert(this->duckdb_value_uint16 != NULL, _TSA("duckdb_value_uint16"));
	this->duckdb_value_uint32 = (duckdb_value_uint32_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_uint32"); SALibraryFunctionAssert(this->duckdb_value_uint32 != NULL, _TSA("duckdb_value_uint32"));
	this->duckdb_value_uint64 = (duckdb_value_uint64_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_uint64"); SALibraryFunctionAssert(this->duckdb_value_uint64 != NULL, _TSA("duckdb_value_uint64"));
	this->duckdb_value_float = (duckdb_value_float_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_float"); SALibraryFunctionAssert(this->duckdb_value_float!= NULL, _TSA("duckdb_value_float"));
	this->duckdb_value_double = (duckdb_value_double_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_double"); SALibraryFunctionAssert(this->duckdb_value_double!= NULL, _TSA("duckdb_value_double"));
	this->duckdb_value_blob = (duckdb_value_blob_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_blob"); SALibraryFunctionAssert(this->duckdb_value_blob != NULL, _TSA("duckdb_value_blob"));
	this->duckdb_prepare = (duckdb_prepare_t)SALoadLibraryFunction(m_hLibrary, "duckdb_prepare"); SALibraryFunctionAssert(this->duckdb_prepare!= NULL, _TSA("duckdb_prepare"));
	this->duckdb_nparams = (duckdb_nparams_t)SALoadLibraryFunction(m_hLibrary, "duckdb_nparams"); SALibraryFunctionAssert(this->duckdb_nparams!= NULL, _TSA("duckdb_nparams"));
	this->duckdb_bind_boolean = (duckdb_bind_boolean_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_boolean"); SALibraryFunctionAssert(this->duckdb_bind_boolean!= NULL, _TSA("duckdb_bind_boolean"));
	this->duckdb_bind_int8 = (duckdb_bind_int8_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_int8"); SALibraryFunctionAssert(this->duckdb_bind_int8!= NULL, _TSA("duckdb_bind_int8"));
	this->duckdb_bind_int16 = (duckdb_bind_int16_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_int16"); SALibraryFunctionAssert(this->duckdb_bind_int16!= NULL, _TSA("duckdb_bind_int16"));
	this->duckdb_bind_int32 = (duckdb_bind_int32_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_int32"); SALibraryFunctionAssert(this->duckdb_bind_int32!= NULL, _TSA("duckdb_bind_int32"));
	this->duckdb_bind_int64 = (duckdb_bind_int64_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_int64"); SALibraryFunctionAssert(this->duckdb_bind_int64!= NULL, _TSA("duckdb_bind_int64"));
	this->duckdb_bind_float = (duckdb_bind_float_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_float"); SALibraryFunctionAssert(this->duckdb_bind_float!= NULL, _TSA("duckdb_bind_float"));
	this->duckdb_bind_double = (duckdb_bind_double_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_double"); SALibraryFunctionAssert(this->duckdb_bind_double!= NULL, _TSA("duckdb_bind_double"));
	this->duckdb_bind_varchar = (duckdb_bind_varchar_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_varchar"); SALibraryFunctionAssert(this->duckdb_bind_varchar!= NULL, _TSA("duckdb_bind_varchar"));
	this->duckdb_bind_null = (duckdb_bind_null_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_null"); SALibraryFunctionAssert(this->duckdb_bind_null!= NULL, _TSA("duckdb_bind_null"));
	this->duckdb_bind_blob = (duckdb_bind_blob_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_blob"); SALibraryFunctionAssert(this->duckdb_bind_blob != NULL, _TSA("duckdb_bind_blob"));
	this->duckdb_execute_prepared = (duckdb_execute_prepared_t)SALoadLibraryFunction(m_hLibrary, "duckdb_execute_prepared"); SALibraryFunctionAssert(this->duckdb_execute_prepared!= NULL, _TSA("duckdb_execute_prepared"));
	this->duckdb_destroy_prepare = (duckdb_destroy_prepare_t)SALoadLibraryFunction(m_hLibrary, "duckdb_destroy_prepare"); SALibraryFunctionAssert(this->duckdb_destroy_prepare!= NULL, _TSA("duckdb_destroy_prepare"));
	this->duckdb_prepare_error = (duckdb_prepare_error_t)SALoadLibraryFunction(m_hLibrary, "duckdb_prepare_error");

	this->duckdb_column_count = (duckdb_column_count_t)SALoadLibraryFunction(m_hLibrary, "duckdb_column_count"); SALibraryFunctionAssert(this->duckdb_column_count != NULL, _TSA("duckdb_column_count"));
	this->duckdb_column_type = (duckdb_column_type_t)SALoadLibraryFunction(m_hLibrary, "duckdb_column_type"); SALibraryFunctionAssert(this->duckdb_column_type != NULL, _TSA("duckdb_column_type"));
	this->duckdb_row_count = (duckdb_row_count_t)SALoadLibraryFunction(m_hLibrary, "duckdb_row_count"); // SALibraryFunctionAssert(this->duckdb_row_count != NULL, _TSA("duckdb_row_count"));
	this->duckdb_rows_changed = (duckdb_rows_changed_t)SALoadLibraryFunction(m_hLibrary, "duckdb_rows_changed"); SALibraryFunctionAssert(this->duckdb_rows_changed != NULL, _TSA("duckdb_rows_changed"));
	this->duckdb_library_version = (duckdb_library_version_t)SALoadLibraryFunction(m_hLibrary, "duckdb_library_version"); SALibraryFunctionAssert(this->duckdb_library_version != NULL, _TSA("duckdb_library_version"));
	this->duckdb_value_is_null = (duckdb_value_is_null_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_is_null"); SALibraryFunctionAssert(this->duckdb_value_is_null != NULL, _TSA("duckdb_value_is_null"));
	this->duckdb_free = (duckdb_free_t)SALoadLibraryFunction(m_hLibrary, "duckdb_free"); SALibraryFunctionAssert(this->duckdb_free != NULL, _TSA("duckdb_free"));
	this->duckdb_value_string = (duckdb_value_string_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_string"); SALibraryFunctionAssert(this->duckdb_value_string != NULL, _TSA("duckdb_value_string"));
	this->duckdb_value_interval = (duckdb_value_interval_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_interval"); SALibraryFunctionAssert(this->duckdb_value_interval != NULL, _TSA("duckdb_value_interval"));
	this->duckdb_value_date = (duckdb_value_date_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_date"); SALibraryFunctionAssert(this->duckdb_value_date != NULL, _TSA("duckdb_value_date"));
	this->duckdb_value_time = (duckdb_value_time_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_time"); SALibraryFunctionAssert(this->duckdb_value_time != NULL, _TSA("duckdb_value_time"));
	this->duckdb_value_timestamp = (duckdb_value_timestamp_t)SALoadLibraryFunction(m_hLibrary, "duckdb_value_timestamp"); SALibraryFunctionAssert(this->duckdb_value_timestamp != NULL, _TSA("duckdb_value_timestamp"));
	this->duckdb_from_date = (duckdb_from_date_t)SALoadLibraryFunction(m_hLibrary, "duckdb_from_date"); SALibraryFunctionAssert(this->duckdb_from_date != NULL, _TSA("duckdb_from_date"));
	this->duckdb_to_date = (duckdb_to_date_t)SALoadLibraryFunction(m_hLibrary, "duckdb_to_date"); SALibraryFunctionAssert(this->duckdb_to_date != NULL, _TSA("duckdb_to_date"));
	this->duckdb_from_time = (duckdb_from_time_t)SALoadLibraryFunction(m_hLibrary, "duckdb_from_time"); SALibraryFunctionAssert(this->duckdb_from_time != NULL, _TSA("duckdb_from_time"));
	this->duckdb_to_time = (duckdb_to_time_t)SALoadLibraryFunction(m_hLibrary, "duckdb_to_time"); SALibraryFunctionAssert(this->duckdb_to_time != NULL, _TSA("duckdb_to_time"));
	this->duckdb_from_timestamp = (duckdb_from_timestamp_t)SALoadLibraryFunction(m_hLibrary, "duckdb_from_timestamp"); SALibraryFunctionAssert(this->duckdb_from_timestamp != NULL, _TSA("duckdb_from_timestamp"));
	this->duckdb_to_timestamp = (duckdb_to_timestamp_t)SALoadLibraryFunction(m_hLibrary, "duckdb_to_timestamp"); SALibraryFunctionAssert(this->duckdb_to_timestamp != NULL, _TSA("duckdb_to_timestamp"));
	this->duckdb_result_error = (duckdb_result_error_t)SALoadLibraryFunction(m_hLibrary, "duckdb_result_error"); SALibraryFunctionAssert(this->duckdb_result_error != NULL, _TSA("duckdb_result_error"));
	this->duckdb_bind_uint16 = (duckdb_bind_uint16_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_uint16"); SALibraryFunctionAssert(this->duckdb_bind_uint16 != NULL, _TSA("duckdb_bind_uint16"));
	this->duckdb_bind_uint32 = (duckdb_bind_uint32_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_uint32"); SALibraryFunctionAssert(this->duckdb_bind_uint32 != NULL, _TSA("duckdb_bind_uint32"));
	this->duckdb_bind_uint64 = (duckdb_bind_uint64_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_uint64"); SALibraryFunctionAssert(this->duckdb_bind_uint64 != NULL, _TSA("duckdb_bind_uint64"));
	this->duckdb_bind_date = (duckdb_bind_date_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_date"); SALibraryFunctionAssert(this->duckdb_bind_date != NULL, _TSA("duckdb_bind_date"));
	this->duckdb_bind_time = (duckdb_bind_time_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_time"); SALibraryFunctionAssert(this->duckdb_bind_time != NULL, _TSA("duckdb_bind_time"));
	this->duckdb_bind_timestamp = (duckdb_bind_timestamp_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_timestamp"); SALibraryFunctionAssert(this->duckdb_bind_timestamp != NULL, _TSA("duckdb_bind_timestamp"));
	this->duckdb_bind_interval = (duckdb_bind_interval_t)SALoadLibraryFunction(m_hLibrary, "duckdb_bind_interval"); SALibraryFunctionAssert(this->duckdb_bind_interval != NULL, _TSA("duckdb_bind_interval"));

	this->duckdb_interrupt = (duckdb_interrupt_t)SALoadLibraryFunction(m_hLibrary, "duckdb_interrupt"); // SALibraryFunctionAssert(this->duckdb_interrupt != NULL, _TSA("duckdb_interrupt"));
}

/*virtual */
void duckdbAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("DUCKDB.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sDuckdbDLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

		LoadAPI();
	}
}

/*virtual */
void duckdbAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

duckdbAPI::duckdbAPI()
{
	m_hLibrary = NULL;

	ResetAPI();
}

void duckdbAPI::ResetAPI()
{
	this->duckdb_open = NULL;
	this->duckdb_close = NULL;
	this->duckdb_connect = NULL;
	this->duckdb_disconnect = NULL;
	this->duckdb_query = NULL;
	this->duckdb_destroy_result = NULL;
	this->duckdb_column_name = NULL;
	this->duckdb_value_boolean = NULL;
	this->duckdb_value_int8 = NULL;
	this->duckdb_value_int16 = NULL;
	this->duckdb_value_int32 = NULL;
	this->duckdb_value_int64 = NULL;
	this->duckdb_value_uint8 = NULL;
	this->duckdb_value_uint16 = NULL;
	this->duckdb_value_uint32 = NULL;
	this->duckdb_value_uint64 = NULL;
	this->duckdb_value_float = NULL;
	this->duckdb_value_double = NULL;
	this->duckdb_value_blob = NULL;
	this->duckdb_prepare = NULL;
	this->duckdb_nparams = NULL;
	this->duckdb_bind_boolean = NULL;
	this->duckdb_bind_int8 = NULL;
	this->duckdb_bind_int16 = NULL;
	this->duckdb_bind_int32 = NULL;
	this->duckdb_bind_int64 = NULL;
	this->duckdb_bind_float = NULL;
	this->duckdb_bind_double = NULL;
	this->duckdb_bind_varchar = NULL;
	this->duckdb_bind_null = NULL;
	this->duckdb_bind_blob = NULL;
	this->duckdb_execute_prepared = NULL;
	this->duckdb_destroy_prepare = NULL;
	this->duckdb_prepare_error = NULL;

	this->duckdb_column_count = NULL;
	this->duckdb_column_type = NULL;
	this->duckdb_row_count = NULL;
	this->duckdb_rows_changed = NULL;
	this->duckdb_library_version = NULL;
	this->duckdb_value_is_null = NULL;
	this->duckdb_free = NULL;
	this->duckdb_value_string = NULL;
	this->duckdb_value_interval = NULL;
	this->duckdb_value_date = NULL;
	this->duckdb_value_time = NULL;
	this->duckdb_value_timestamp = NULL;
	this->duckdb_from_date = NULL;
	this->duckdb_to_date = NULL;
	this->duckdb_from_time = NULL;
	this->duckdb_to_time = NULL;
	this->duckdb_from_timestamp = NULL;
	this->duckdb_to_timestamp = NULL;
	this->duckdb_result_error = NULL;
	this->duckdb_bind_uint16 = NULL;
	this->duckdb_bind_uint32 = NULL;
	this->duckdb_bind_uint64 = NULL;
	this->duckdb_bind_date = NULL;
	this->duckdb_bind_time = NULL;
	this->duckdb_bind_timestamp = NULL;
	this->duckdb_bind_interval = NULL;

	this->duckdb_interrupt = NULL;
}

/*virtual */
int duckdbAPI::GetClientVersion() const
{
	return 0l;
}


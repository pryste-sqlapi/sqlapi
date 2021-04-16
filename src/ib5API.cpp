// ibAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <ibAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sIB_DLLNames =
#ifdef SA_64BIT
	_TSA("ibclient64.dll;fbclient.dll;gds32.dll");
#else
	_TSA("gds32.dll;fbclient.dll");
#endif
#else
static const char* g_sIB_DLLNames = "libgds" SHARED_OBJ_EXT ":libfbclient" SHARED_OBJ_EXT;
#endif

//////////////////////////////////////////////////////////////////////
// ibConnectionHandles Class
//////////////////////////////////////////////////////////////////////

ibConnectionHandles::ibConnectionHandles()
{
	m_db_handle = ISC_NULL_HANDLE;
	m_tr_handle = ISC_NULL_HANDLE;
}

//////////////////////////////////////////////////////////////////////
// ibCommandHandles Class
//////////////////////////////////////////////////////////////////////

ibCommandHandles::ibCommandHandles()
{
	m_stmt_handle = ISC_NULL_HANDLE;
}

//////////////////////////////////////////////////////////////////////
// ibAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void ibAPI::LoadAPI()
{
	this->isc_attach_database = (isc_attach_database_t)SALoadLibraryFunction(m_hLibrary, "isc_attach_database");	SALibraryFunctionAssert(this->isc_attach_database != NULL, _TSA("isc_attach_database"));
	this->isc_array_gen_sdl = (isc_array_gen_sdl_t)SALoadLibraryFunction(m_hLibrary, "isc_array_gen_sdl");	SALibraryFunctionAssert(this->isc_array_gen_sdl != NULL, _TSA("isc_array_gen_sdl"));
	this->isc_array_get_slice = (isc_array_get_slice_t)SALoadLibraryFunction(m_hLibrary, "isc_array_get_slice");	SALibraryFunctionAssert(this->isc_array_get_slice != NULL, _TSA("isc_array_get_slice"));
	this->isc_array_lookup_bounds = (isc_array_lookup_bounds_t)SALoadLibraryFunction(m_hLibrary, "isc_array_lookup_bounds");	SALibraryFunctionAssert(this->isc_array_lookup_bounds != NULL, _TSA("isc_array_lookup_bounds"));
	this->isc_array_lookup_desc = (isc_array_lookup_desc_t)SALoadLibraryFunction(m_hLibrary, "isc_array_lookup_desc");	SALibraryFunctionAssert(this->isc_array_lookup_desc != NULL, _TSA("isc_array_lookup_desc"));
	this->isc_array_set_desc = (isc_array_set_desc_t)SALoadLibraryFunction(m_hLibrary, "isc_array_set_desc");	SALibraryFunctionAssert(this->isc_array_set_desc != NULL, _TSA("isc_array_set_desc"));
	this->isc_array_put_slice = (isc_array_put_slice_t)SALoadLibraryFunction(m_hLibrary, "isc_array_put_slice");	SALibraryFunctionAssert(this->isc_array_put_slice != NULL, _TSA("isc_array_put_slice"));
	this->isc_blob_default_desc = (isc_blob_default_desc_t)SALoadLibraryFunction(m_hLibrary, "isc_blob_default_desc");	SALibraryFunctionAssert(this->isc_blob_default_desc != NULL, _TSA("isc_blob_default_desc"));
	this->isc_blob_gen_bpb = (isc_blob_gen_bpb_t)SALoadLibraryFunction(m_hLibrary, "isc_blob_gen_bpb");	SALibraryFunctionAssert(this->isc_blob_gen_bpb != NULL, _TSA("isc_blob_gen_bpb"));
	this->isc_blob_info = (isc_blob_info_t)SALoadLibraryFunction(m_hLibrary, "isc_blob_info");	SALibraryFunctionAssert(this->isc_blob_info != NULL, _TSA("isc_blob_info"));
	this->isc_blob_lookup_desc = (isc_blob_lookup_desc_t)SALoadLibraryFunction(m_hLibrary, "isc_blob_lookup_desc");	SALibraryFunctionAssert(this->isc_blob_lookup_desc != NULL, _TSA("isc_blob_lookup_desc"));
	this->isc_blob_set_desc = (isc_blob_set_desc_t)SALoadLibraryFunction(m_hLibrary, "isc_blob_set_desc");	SALibraryFunctionAssert(this->isc_blob_set_desc != NULL, _TSA("isc_blob_set_desc"));
	this->isc_cancel_blob = (isc_cancel_blob_t)SALoadLibraryFunction(m_hLibrary, "isc_cancel_blob");	SALibraryFunctionAssert(this->isc_cancel_blob != NULL, _TSA("isc_cancel_blob"));
	this->isc_cancel_events = (isc_cancel_events_t)SALoadLibraryFunction(m_hLibrary, "isc_cancel_events");	SALibraryFunctionAssert(this->isc_cancel_events != NULL, _TSA("isc_cancel_events"));
	this->isc_close_blob = (isc_close_blob_t)SALoadLibraryFunction(m_hLibrary, "isc_close_blob");	SALibraryFunctionAssert(this->isc_close_blob != NULL, _TSA("isc_close_blob"));
	this->isc_commit_retaining = (isc_commit_retaining_t)SALoadLibraryFunction(m_hLibrary, "isc_commit_retaining");	SALibraryFunctionAssert(this->isc_commit_retaining != NULL, _TSA("isc_commit_retaining"));
	this->isc_commit_transaction = (isc_commit_transaction_t)SALoadLibraryFunction(m_hLibrary, "isc_commit_transaction");	SALibraryFunctionAssert(this->isc_commit_transaction != NULL, _TSA("isc_commit_transaction"));
	this->isc_create_blob = (isc_create_blob_t)SALoadLibraryFunction(m_hLibrary, "isc_create_blob");	SALibraryFunctionAssert(this->isc_create_blob != NULL, _TSA("isc_create_blob"));
	this->isc_create_blob2 = (isc_create_blob2_t)SALoadLibraryFunction(m_hLibrary, "isc_create_blob2");	SALibraryFunctionAssert(this->isc_create_blob2 != NULL, _TSA("isc_create_blob2"));
	this->isc_create_database = (isc_create_database_t)SALoadLibraryFunction(m_hLibrary, "isc_create_database");	SALibraryFunctionAssert(this->isc_create_database != NULL, _TSA("isc_create_database"));
	this->isc_database_info = (isc_database_info_t)SALoadLibraryFunction(m_hLibrary, "isc_database_info");	SALibraryFunctionAssert(this->isc_database_info != NULL, _TSA("isc_database_info"));
	this->isc_decode_date = (isc_decode_date_t)SALoadLibraryFunction(m_hLibrary, "isc_decode_date");	SALibraryFunctionAssert(this->isc_decode_date != NULL, _TSA("isc_decode_date"));
	this->isc_detach_database = (isc_detach_database_t)SALoadLibraryFunction(m_hLibrary, "isc_detach_database");	SALibraryFunctionAssert(this->isc_detach_database != NULL, _TSA("isc_detach_database"));
	this->isc_drop_database = (isc_drop_database_t)SALoadLibraryFunction(m_hLibrary, "isc_drop_database");	SALibraryFunctionAssert(this->isc_drop_database != NULL, _TSA("isc_drop_database"));
	this->isc_dsql_allocate_statement = (isc_dsql_allocate_statement_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_allocate_statement");	SALibraryFunctionAssert(this->isc_dsql_allocate_statement != NULL, _TSA("isc_dsql_allocate_statement"));
	this->isc_dsql_alloc_statement2 = (isc_dsql_alloc_statement2_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_alloc_statement2");	SALibraryFunctionAssert(this->isc_dsql_alloc_statement2 != NULL, _TSA("isc_dsql_alloc_statement2"));
	this->isc_dsql_describe = (isc_dsql_describe_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_describe");	SALibraryFunctionAssert(this->isc_dsql_describe != NULL, _TSA("isc_dsql_describe"));
	this->isc_dsql_describe_bind = (isc_dsql_describe_bind_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_describe_bind");	SALibraryFunctionAssert(this->isc_dsql_describe_bind != NULL, _TSA("isc_dsql_describe_bind"));
	this->isc_dsql_exec_immed2 = (isc_dsql_exec_immed2_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_exec_immed2");	SALibraryFunctionAssert(this->isc_dsql_exec_immed2 != NULL, _TSA("isc_dsql_exec_immed2"));
	this->isc_dsql_execute = (isc_dsql_execute_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute");	SALibraryFunctionAssert(this->isc_dsql_execute != NULL, _TSA("isc_dsql_execute"));
	this->isc_dsql_execute2 = (isc_dsql_execute2_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute2");	SALibraryFunctionAssert(this->isc_dsql_execute2 != NULL, _TSA("isc_dsql_execute2"));
	this->isc_dsql_execute_immediate = (isc_dsql_execute_immediate_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute_immediate");	SALibraryFunctionAssert(this->isc_dsql_execute_immediate != NULL, _TSA("isc_dsql_execute_immediate"));
	this->isc_dsql_fetch = (isc_dsql_fetch_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_fetch");	SALibraryFunctionAssert(this->isc_dsql_fetch != NULL, _TSA("isc_dsql_fetch"));
	this->isc_dsql_finish = (isc_dsql_finish_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_finish");	SALibraryFunctionAssert(this->isc_dsql_finish != NULL, _TSA("isc_dsql_finish"));
	this->isc_dsql_free_statement = (isc_dsql_free_statement_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_free_statement");	SALibraryFunctionAssert(this->isc_dsql_free_statement != NULL, _TSA("isc_dsql_free_statement"));
	this->isc_dsql_insert = (isc_dsql_insert_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_insert");	SALibraryFunctionAssert(this->isc_dsql_insert != NULL, _TSA("isc_dsql_insert"));
	this->isc_dsql_prepare = (isc_dsql_prepare_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_prepare");	SALibraryFunctionAssert(this->isc_dsql_prepare != NULL, _TSA("isc_dsql_prepare"));
	this->isc_dsql_set_cursor_name = (isc_dsql_set_cursor_name_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_set_cursor_name");	SALibraryFunctionAssert(this->isc_dsql_set_cursor_name != NULL, _TSA("isc_dsql_set_cursor_name"));
	this->isc_dsql_sql_info = (isc_dsql_sql_info_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_sql_info");	SALibraryFunctionAssert(this->isc_dsql_sql_info != NULL, _TSA("isc_dsql_sql_info"));
	this->isc_encode_date = (isc_encode_date_t)SALoadLibraryFunction(m_hLibrary, "isc_encode_date");	SALibraryFunctionAssert(this->isc_encode_date != NULL, _TSA("isc_encode_date"));
	this->isc_event_block = (isc_event_block_t)SALoadLibraryFunction(m_hLibrary, "isc_event_block");	SALibraryFunctionAssert(this->isc_event_block != NULL, _TSA("isc_event_block"));
	this->isc_event_counts = (isc_event_counts_t)SALoadLibraryFunction(m_hLibrary, "isc_event_counts");	SALibraryFunctionAssert(this->isc_event_counts != NULL, _TSA("isc_event_counts"));
	this->isc_expand_dpb = (isc_expand_dpb_t)SALoadLibraryFunction(m_hLibrary, "isc_expand_dpb");	SALibraryFunctionAssert(this->isc_expand_dpb != NULL, _TSA("isc_expand_dpb"));
	this->isc_modify_dpb = (isc_modify_dpb_t)SALoadLibraryFunction(m_hLibrary, "isc_modify_dpb");	SALibraryFunctionAssert(this->isc_modify_dpb != NULL, _TSA("isc_modify_dpb"));
	this->isc_free = (isc_free_t)SALoadLibraryFunction(m_hLibrary, "isc_free");	SALibraryFunctionAssert(this->isc_free != NULL, _TSA("isc_free"));
	this->isc_get_segment = (isc_get_segment_t)SALoadLibraryFunction(m_hLibrary, "isc_get_segment");	SALibraryFunctionAssert(this->isc_get_segment != NULL, _TSA("isc_get_segment"));
	this->isc_get_slice = (isc_get_slice_t)SALoadLibraryFunction(m_hLibrary, "isc_get_slice");	SALibraryFunctionAssert(this->isc_get_slice != NULL, _TSA("isc_get_slice"));
	this->isc_interprete = (isc_interprete_t)SALoadLibraryFunction(m_hLibrary, "isc_interprete");	SALibraryFunctionAssert(this->isc_interprete != NULL, _TSA("isc_interprete"));
	this->isc_open_blob = (isc_open_blob_t)SALoadLibraryFunction(m_hLibrary, "isc_open_blob");	SALibraryFunctionAssert(this->isc_open_blob != NULL, _TSA("isc_open_blob"));
	this->isc_open_blob2 = (isc_open_blob2_t)SALoadLibraryFunction(m_hLibrary, "isc_open_blob2");	SALibraryFunctionAssert(this->isc_open_blob2 != NULL, _TSA("isc_open_blob2"));
	this->isc_prepare_transaction2 = (isc_prepare_transaction2_t)SALoadLibraryFunction(m_hLibrary, "isc_prepare_transaction2");	SALibraryFunctionAssert(this->isc_prepare_transaction2 != NULL, _TSA("isc_prepare_transaction2"));
	this->isc_print_sqlerror = (isc_print_sqlerror_t)SALoadLibraryFunction(m_hLibrary, "isc_print_sqlerror");	SALibraryFunctionAssert(this->isc_print_sqlerror != NULL, _TSA("isc_print_sqlerror"));
	this->isc_print_status = (isc_print_status_t)SALoadLibraryFunction(m_hLibrary, "isc_print_status");	SALibraryFunctionAssert(this->isc_print_status != NULL, _TSA("isc_print_status"));
	this->isc_put_segment = (isc_put_segment_t)SALoadLibraryFunction(m_hLibrary, "isc_put_segment");	SALibraryFunctionAssert(this->isc_put_segment != NULL, _TSA("isc_put_segment"));
	this->isc_put_slice = (isc_put_slice_t)SALoadLibraryFunction(m_hLibrary, "isc_put_slice");	SALibraryFunctionAssert(this->isc_put_slice != NULL, _TSA("isc_put_slice"));
	this->isc_que_events = (isc_que_events_t)SALoadLibraryFunction(m_hLibrary, "isc_que_events");	SALibraryFunctionAssert(this->isc_que_events != NULL, _TSA("isc_que_events"));
	this->isc_rollback_transaction = (isc_rollback_transaction_t)SALoadLibraryFunction(m_hLibrary, "isc_rollback_transaction");	SALibraryFunctionAssert(this->isc_rollback_transaction != NULL, _TSA("isc_rollback_transaction"));
	this->isc_start_multiple = (isc_start_multiple_t)SALoadLibraryFunction(m_hLibrary, "isc_start_multiple");	SALibraryFunctionAssert(this->isc_start_multiple != NULL, _TSA("isc_start_multiple"));
	this->isc_start_transaction = (isc_start_transaction_t)SALoadLibraryFunction(m_hLibrary, "isc_start_transaction");	SALibraryFunctionAssert(this->isc_start_transaction != NULL, _TSA("isc_start_transaction"));
	this->isc_sqlcode = (isc_sqlcode_t)SALoadLibraryFunction(m_hLibrary, "isc_sqlcode");	SALibraryFunctionAssert(this->isc_sqlcode != NULL, _TSA("isc_sqlcode"));
	this->isc_sql_interprete = (isc_sql_interprete_t)SALoadLibraryFunction(m_hLibrary, "isc_sql_interprete");	SALibraryFunctionAssert(this->isc_sql_interprete != NULL, _TSA("isc_sql_interprete"));
	this->isc_transaction_info = (isc_transaction_info_t)SALoadLibraryFunction(m_hLibrary, "isc_transaction_info");	SALibraryFunctionAssert(this->isc_transaction_info != NULL, _TSA("isc_transaction_info"));
	this->isc_transact_request = (isc_transact_request_t)SALoadLibraryFunction(m_hLibrary, "isc_transact_request");	SALibraryFunctionAssert(this->isc_transact_request != NULL, _TSA("isc_transact_request"));
	this->isc_vax_integer = (isc_vax_integer_t)SALoadLibraryFunction(m_hLibrary, "isc_vax_integer");	SALibraryFunctionAssert(this->isc_vax_integer != NULL, _TSA("isc_vax_integer"));
	this->isc_add_user = (isc_add_user_t)SALoadLibraryFunction(m_hLibrary, "isc_add_user");	SALibraryFunctionAssert(this->isc_add_user != NULL, _TSA("isc_add_user"));
	this->isc_delete_user = (isc_delete_user_t)SALoadLibraryFunction(m_hLibrary, "isc_delete_user");	SALibraryFunctionAssert(this->isc_delete_user != NULL, _TSA("isc_delete_user"));
	this->isc_modify_user = (isc_modify_user_t)SALoadLibraryFunction(m_hLibrary, "isc_modify_user");	SALibraryFunctionAssert(this->isc_modify_user != NULL, _TSA("isc_modify_user"));
	this->isc_compile_request = (isc_compile_request_t)SALoadLibraryFunction(m_hLibrary, "isc_compile_request");	SALibraryFunctionAssert(this->isc_compile_request != NULL, _TSA("isc_compile_request"));
	this->isc_compile_request2 = (isc_compile_request2_t)SALoadLibraryFunction(m_hLibrary, "isc_compile_request2");	SALibraryFunctionAssert(this->isc_compile_request2 != NULL, _TSA("isc_compile_request2"));
	this->isc_ddl = (isc_ddl_t)SALoadLibraryFunction(m_hLibrary, "isc_ddl");	SALibraryFunctionAssert(this->isc_ddl != NULL, _TSA("isc_ddl"));
	this->isc_prepare_transaction = (isc_prepare_transaction_t)SALoadLibraryFunction(m_hLibrary, "isc_prepare_transaction");	SALibraryFunctionAssert(this->isc_prepare_transaction != NULL, _TSA("isc_prepare_transaction"));
	this->isc_receive = (isc_receive_t)SALoadLibraryFunction(m_hLibrary, "isc_receive");	SALibraryFunctionAssert(this->isc_receive != NULL, _TSA("isc_receive"));
	this->isc_reconnect_transaction = (isc_reconnect_transaction_t)SALoadLibraryFunction(m_hLibrary, "isc_reconnect_transaction");	SALibraryFunctionAssert(this->isc_reconnect_transaction != NULL, _TSA("isc_reconnect_transaction"));
	this->isc_release_request = (isc_release_request_t)SALoadLibraryFunction(m_hLibrary, "isc_release_request");	SALibraryFunctionAssert(this->isc_release_request != NULL, _TSA("isc_release_request"));
	this->isc_request_info = (isc_request_info_t)SALoadLibraryFunction(m_hLibrary, "isc_request_info");	SALibraryFunctionAssert(this->isc_request_info != NULL, _TSA("isc_request_info"));
	this->isc_seek_blob = (isc_seek_blob_t)SALoadLibraryFunction(m_hLibrary, "isc_seek_blob");	SALibraryFunctionAssert(this->isc_seek_blob != NULL, _TSA("isc_seek_blob"));
	this->isc_send = (isc_send_t)SALoadLibraryFunction(m_hLibrary, "isc_send");	SALibraryFunctionAssert(this->isc_send != NULL, _TSA("isc_send"));
	this->isc_start_and_send = (isc_start_and_send_t)SALoadLibraryFunction(m_hLibrary, "isc_start_and_send");	SALibraryFunctionAssert(this->isc_start_and_send != NULL, _TSA("isc_start_and_send"));
	this->isc_start_request = (isc_start_request_t)SALoadLibraryFunction(m_hLibrary, "isc_start_request");	SALibraryFunctionAssert(this->isc_start_request != NULL, _TSA("isc_start_request"));
	this->isc_unwind_request = (isc_unwind_request_t)SALoadLibraryFunction(m_hLibrary, "isc_unwind_request");	SALibraryFunctionAssert(this->isc_unwind_request != NULL, _TSA("isc_unwind_request"));
	this->isc_wait_for_event = (isc_wait_for_event_t)SALoadLibraryFunction(m_hLibrary, "isc_wait_for_event");	SALibraryFunctionAssert(this->isc_wait_for_event != NULL, _TSA("isc_wait_for_event"));
	this->isc_close = (isc_close_t)SALoadLibraryFunction(m_hLibrary, "isc_close");	SALibraryFunctionAssert(this->isc_close != NULL, _TSA("isc_close"));
	this->isc_declare = (isc_declare_t)SALoadLibraryFunction(m_hLibrary, "isc_declare");	SALibraryFunctionAssert(this->isc_declare != NULL, _TSA("isc_declare"));
	this->isc_execute_immediate = (isc_execute_immediate_t)SALoadLibraryFunction(m_hLibrary, "isc_execute_immediate");	SALibraryFunctionAssert(this->isc_execute_immediate != NULL, _TSA("isc_execute_immediate"));
	this->isc_dsql_execute_m = (isc_dsql_execute_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute_m");	SALibraryFunctionAssert(this->isc_dsql_execute_m != NULL, _TSA("isc_dsql_execute_m"));
	this->isc_dsql_execute2_m = (isc_dsql_execute2_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute2_m");	SALibraryFunctionAssert(this->isc_dsql_execute2_m != NULL, _TSA("isc_dsql_execute2_m"));
	this->isc_dsql_execute_immediate_m = (isc_dsql_execute_immediate_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_execute_immediate_m");	SALibraryFunctionAssert(this->isc_dsql_execute_immediate_m != NULL, _TSA("isc_dsql_execute_immediate_m"));
	this->isc_dsql_exec_immed3_m = (isc_dsql_exec_immed3_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_exec_immed3_m");	SALibraryFunctionAssert(this->isc_dsql_exec_immed3_m != NULL, _TSA("isc_dsql_exec_immed3_m"));
	this->isc_dsql_fetch_m = (isc_dsql_fetch_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_fetch_m");	SALibraryFunctionAssert(this->isc_dsql_fetch_m != NULL, _TSA("isc_dsql_fetch_m"));
	this->isc_dsql_insert_m = (isc_dsql_insert_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_insert_m");	SALibraryFunctionAssert(this->isc_dsql_insert_m != NULL, _TSA("isc_dsql_insert_m"));
	this->isc_dsql_prepare_m = (isc_dsql_prepare_m_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_prepare_m");	SALibraryFunctionAssert(this->isc_dsql_prepare_m != NULL, _TSA("isc_dsql_prepare_m"));
	this->isc_dsql_release = (isc_dsql_release_t)SALoadLibraryFunction(m_hLibrary, "isc_dsql_release");	SALibraryFunctionAssert(this->isc_dsql_release != NULL, _TSA("isc_dsql_release"));
	this->isc_embed_dsql_close = (isc_embed_dsql_close_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_close");	SALibraryFunctionAssert(this->isc_embed_dsql_close != NULL, _TSA("isc_embed_dsql_close"));
	this->isc_embed_dsql_declare = (isc_embed_dsql_declare_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_declare");	SALibraryFunctionAssert(this->isc_embed_dsql_declare != NULL, _TSA("isc_embed_dsql_declare"));
	this->isc_embed_dsql_describe = (isc_embed_dsql_describe_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_describe");	SALibraryFunctionAssert(this->isc_embed_dsql_describe != NULL, _TSA("isc_embed_dsql_describe"));
	this->isc_embed_dsql_describe_bind = (isc_embed_dsql_describe_bind_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_describe_bind");	SALibraryFunctionAssert(this->isc_embed_dsql_describe_bind != NULL, _TSA("isc_embed_dsql_describe_bind"));
	this->isc_embed_dsql_execute = (isc_embed_dsql_execute_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_execute");	SALibraryFunctionAssert(this->isc_embed_dsql_execute != NULL, _TSA("isc_embed_dsql_execute"));
	this->isc_embed_dsql_execute2 = (isc_embed_dsql_execute2_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_execute2");	SALibraryFunctionAssert(this->isc_embed_dsql_execute2 != NULL, _TSA("isc_embed_dsql_execute2"));
	this->isc_embed_dsql_execute_immed = (isc_embed_dsql_execute_immed_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_execute_immed");	SALibraryFunctionAssert(this->isc_embed_dsql_execute_immed != NULL, _TSA("isc_embed_dsql_execute_immed"));
	this->isc_embed_dsql_fetch = (isc_embed_dsql_fetch_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_fetch");	SALibraryFunctionAssert(this->isc_embed_dsql_fetch != NULL, _TSA("isc_embed_dsql_fetch"));
	this->isc_embed_dsql_open = (isc_embed_dsql_open_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_open");	SALibraryFunctionAssert(this->isc_embed_dsql_open != NULL, _TSA("isc_embed_dsql_open"));
	this->isc_embed_dsql_open2 = (isc_embed_dsql_open2_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_open2");	SALibraryFunctionAssert(this->isc_embed_dsql_open2 != NULL, _TSA("isc_embed_dsql_open2"));
	this->isc_embed_dsql_insert = (isc_embed_dsql_insert_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_insert");	SALibraryFunctionAssert(this->isc_embed_dsql_insert != NULL, _TSA("isc_embed_dsql_insert"));
	this->isc_embed_dsql_prepare = (isc_embed_dsql_prepare_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_prepare");	SALibraryFunctionAssert(this->isc_embed_dsql_prepare != NULL, _TSA("isc_embed_dsql_prepare"));
	this->isc_embed_dsql_release = (isc_embed_dsql_release_t)SALoadLibraryFunction(m_hLibrary, "isc_embed_dsql_release");	SALibraryFunctionAssert(this->isc_embed_dsql_release != NULL, _TSA("isc_embed_dsql_release"));
	this->isc_ftof = (isc_ftof_t)SALoadLibraryFunction(m_hLibrary, "isc_ftof");	SALibraryFunctionAssert(this->isc_ftof != NULL, _TSA("isc_ftof"));
	this->isc_print_blr = (isc_print_blr_t)SALoadLibraryFunction(m_hLibrary, "isc_print_blr");	SALibraryFunctionAssert(this->isc_print_blr != NULL, _TSA("isc_print_blr"));
	this->isc_set_debug = (isc_set_debug_t)SALoadLibraryFunction(m_hLibrary, "isc_set_debug");	SALibraryFunctionAssert(this->isc_set_debug != NULL, _TSA("isc_set_debug"));
	this->isc_qtoq = (isc_qtoq_t)SALoadLibraryFunction(m_hLibrary, "isc_qtoq");	SALibraryFunctionAssert(this->isc_qtoq != NULL, _TSA("isc_qtoq"));
	this->isc_vtof = (isc_vtof_t)SALoadLibraryFunction(m_hLibrary, "isc_vtof");	SALibraryFunctionAssert(this->isc_vtof != NULL, _TSA("isc_vtof"));
	this->isc_vtov = (isc_vtov_t)SALoadLibraryFunction(m_hLibrary, "isc_vtov");	SALibraryFunctionAssert(this->isc_vtov != NULL, _TSA("isc_vtov"));
	this->isc_version = (isc_version_t)SALoadLibraryFunction(m_hLibrary, "isc_version");	SALibraryFunctionAssert(this->isc_version != NULL, _TSA("isc_version"));
	this->fb_interpret = (fb_interpret_t)SALoadLibraryFunction(m_hLibrary, "fb_interpret");
}

/*virtual */
void ibAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		// load InterBase API library
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("IBASE.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sIB_DLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINDOWS
		try
		{
			m_nIB_DLLVersionLoaded = ::SAGetFileVersionFromString(sLibName);
		}
		catch (SAException&)
		{
			// DO NOTHING!
		}
#else
		m_nIB_DLLVersionLoaded = 0l;	// Version unknown
#endif

		LoadAPI();
	}
}

/*virtual */
void ibAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	m_nIB_DLLVersionLoaded = 0l;
	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

ibAPI::ibAPI()
{
	m_hLibrary = NULL;

	ResetAPI();
}

/*virtual */
long ibAPI::GetClientVersion() const
{
	return m_nIB_DLLVersionLoaded;
}

void ibAPI::ResetAPI()
{
	m_nIB_DLLVersionLoaded = 0l;

	this->isc_attach_database = NULL;
	this->isc_array_gen_sdl = NULL;
	this->isc_array_get_slice = NULL;
	this->isc_array_lookup_bounds = NULL;
	this->isc_array_lookup_desc = NULL;
	this->isc_array_set_desc = NULL;
	this->isc_array_put_slice = NULL;
	this->isc_blob_default_desc = NULL;
	this->isc_blob_gen_bpb = NULL;
	this->isc_blob_info = NULL;
	this->isc_blob_lookup_desc = NULL;
	this->isc_blob_set_desc = NULL;
	this->isc_cancel_blob = NULL;
	this->isc_cancel_events = NULL;
	this->isc_close_blob = NULL;
	this->isc_commit_retaining = NULL;
	this->isc_commit_transaction = NULL;
	this->isc_create_blob = NULL;
	this->isc_create_blob2 = NULL;
	this->isc_create_database = NULL;
	this->isc_database_info = NULL;
	this->isc_decode_date = NULL;
	this->isc_detach_database = NULL;
	this->isc_drop_database = NULL;
	this->isc_dsql_allocate_statement = NULL;
	this->isc_dsql_alloc_statement2 = NULL;
	this->isc_dsql_describe = NULL;
	this->isc_dsql_describe_bind = NULL;
	this->isc_dsql_exec_immed2 = NULL;
	this->isc_dsql_execute = NULL;
	this->isc_dsql_execute2 = NULL;
	this->isc_dsql_execute_immediate = NULL;
	this->isc_dsql_fetch = NULL;
	this->isc_dsql_finish = NULL;
	this->isc_dsql_free_statement = NULL;
	this->isc_dsql_insert = NULL;
	this->isc_dsql_prepare = NULL;
	this->isc_dsql_set_cursor_name = NULL;
	this->isc_dsql_sql_info = NULL;
	this->isc_encode_date = NULL;
	this->isc_event_block = NULL;
	this->isc_event_counts = NULL;
	this->isc_expand_dpb = NULL;
	this->isc_modify_dpb = NULL;
	this->isc_free = NULL;
	this->isc_get_segment = NULL;
	this->isc_get_slice = NULL;
	this->isc_interprete = NULL;
	this->isc_open_blob = NULL;
	this->isc_open_blob2 = NULL;
	this->isc_prepare_transaction2 = NULL;
	this->isc_print_sqlerror = NULL;
	this->isc_print_status = NULL;
	this->isc_put_segment = NULL;
	this->isc_put_slice = NULL;
	this->isc_que_events = NULL;
	this->isc_rollback_transaction = NULL;
	this->isc_start_multiple = NULL;
	this->isc_start_transaction = NULL;
	this->isc_sqlcode = NULL;
	this->isc_sql_interprete = NULL;
	this->isc_transaction_info = NULL;
	this->isc_transact_request = NULL;
	this->isc_vax_integer = NULL;
	this->isc_add_user = NULL;
	this->isc_delete_user = NULL;
	this->isc_modify_user = NULL;
	this->isc_compile_request = NULL;
	this->isc_compile_request2 = NULL;
	this->isc_ddl = NULL;
	this->isc_prepare_transaction = NULL;
	this->isc_receive = NULL;
	this->isc_reconnect_transaction = NULL;
	this->isc_release_request = NULL;
	this->isc_request_info = NULL;
	this->isc_seek_blob = NULL;
	this->isc_send = NULL;
	this->isc_start_and_send = NULL;
	this->isc_start_request = NULL;
	this->isc_unwind_request = NULL;
	this->isc_wait_for_event = NULL;
	this->isc_close = NULL;
	this->isc_declare = NULL;
	this->isc_execute_immediate = NULL;
	this->isc_dsql_execute_m = NULL;
	this->isc_dsql_execute2_m = NULL;
	this->isc_dsql_execute_immediate_m = NULL;
	this->isc_dsql_exec_immed3_m = NULL;
	this->isc_dsql_fetch_m = NULL;
	this->isc_dsql_insert_m = NULL;
	this->isc_dsql_prepare_m = NULL;
	this->isc_dsql_release = NULL;
	this->isc_embed_dsql_close = NULL;
	this->isc_embed_dsql_declare = NULL;
	this->isc_embed_dsql_describe = NULL;
	this->isc_embed_dsql_describe_bind = NULL;
	this->isc_embed_dsql_execute = NULL;
	this->isc_embed_dsql_execute2 = NULL;
	this->isc_embed_dsql_execute_immed = NULL;
	this->isc_embed_dsql_fetch = NULL;
	this->isc_embed_dsql_open = NULL;
	this->isc_embed_dsql_open2 = NULL;
	this->isc_embed_dsql_insert = NULL;
	this->isc_embed_dsql_prepare = NULL;
	this->isc_embed_dsql_release = NULL;
	this->isc_ftof = NULL;
	this->isc_print_blr = NULL;
	this->isc_set_debug = NULL;
	this->isc_qtoq = NULL;
	this->isc_vtof = NULL;
	this->isc_vtov = NULL;
	this->isc_version = NULL;
	this->fb_interpret = NULL;
}

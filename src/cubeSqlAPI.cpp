// cubeSqlAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <cubeSqlAPI.h>

static const SAChar *g_sCubeSQLDLLNames = 
#ifdef SA_64BIT
	_TSA("cubeSQL_64bit.dll;cubesql.dll");
#else
	_TSA("cubesql.dll");
#endif

/*virtual */
void cubeSqlAPI::LoadAPI()
{
	this->cubesql_connect = (cubesql_connect_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_connect"); SALibraryFuncionAssert(this->cubesql_connect != NULL, _TSA("cubesql_connect"));
	this->cubesql_connect_ssl = (cubesql_connect_ssl_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_connect_ssl"); SALibraryFuncionAssert(this->cubesql_connect_ssl != NULL, _TSA("cubesql_connect_ssl"));
	this->cubesql_disconnect = (cubesql_disconnect_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_disconnect"); SALibraryFuncionAssert(this->cubesql_disconnect != NULL, _TSA("cubesql_disconnect"));
	this->cubesql_execute = (cubesql_execute_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_execute"); SALibraryFuncionAssert(this->cubesql_execute != NULL, _TSA("cubesql_execute"));
	this->cubesql_select = (cubesql_select_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_select"); SALibraryFuncionAssert(this->cubesql_select != NULL, _TSA("cubesql_select"));
	this->cubesql_commit = (cubesql_commit_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_commit"); SALibraryFuncionAssert(this->cubesql_commit != NULL, _TSA("cubesql_commit"));
	this->cubesql_rollback = (cubesql_rollback_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_rollback"); SALibraryFuncionAssert(this->cubesql_rollback != NULL, _TSA("cubesql_rollback"));
	this->cubesql_bind = (cubesql_bind_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_bind"); SALibraryFuncionAssert(this->cubesql_bind != NULL, _TSA("cubesql_bind"));
	this->cubesql_ping = (cubesql_ping_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_ping"); SALibraryFuncionAssert(this->cubesql_ping != NULL, _TSA("cubesql_ping"));
	this->cubesql_cancel = (cubesql_cancel_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cancel"); //SALibraryFuncionAssert(this->cubesql_cancel != NULL, _TSA("cubesql_cancel"));
	this->cubesql_errcode = (cubesql_errcode_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_errcode"); SALibraryFuncionAssert(this->cubesql_errcode != NULL, _TSA("cubesql_errcode"));
	this->cubesql_errmsg = (cubesql_errmsg_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_errmsg"); SALibraryFuncionAssert(this->cubesql_errmsg != NULL, _TSA("cubesql_errmsg"));
	this->cubesql_changes = (cubesql_changes_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_changes"); SALibraryFuncionAssert(this->cubesql_changes != NULL, _TSA("cubesql_changes"));
	this->cubesql_trace = (cubesql_trace_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_trace"); SALibraryFuncionAssert(this->cubesql_trace != NULL, _TSA("cubesql_trace"));

	this->cubesql_vmprepare = (cubesql_vmprepare_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmprepare"); SALibraryFuncionAssert(this->cubesql_vmprepare != NULL, _TSA("cubesql_vmprepare"));
	this->cubesql_vmbind_int = (cubesql_vmbind_int_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_int"); SALibraryFuncionAssert(this->cubesql_vmbind_int != NULL, _TSA("cubesql_vmbind_int"));
	this->cubesql_vmbind_double = (cubesql_vmbind_double_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_double"); SALibraryFuncionAssert(this->cubesql_vmbind_double != NULL, _TSA("cubesql_vmbind_double"));
	this->cubesql_vmbind_text = (cubesql_vmbind_text_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_text"); SALibraryFuncionAssert(this->cubesql_vmbind_text != NULL, _TSA("cubesql_vmbind_text"));
	this->cubesql_vmbind_blob = (cubesql_vmbind_blob_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_blob"); SALibraryFuncionAssert(this->cubesql_vmbind_blob != NULL, _TSA("cubesql_vmbind_blob"));
	this->cubesql_vmbind_null = (cubesql_vmbind_null_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_null"); SALibraryFuncionAssert(this->cubesql_vmbind_null != NULL, _TSA("cubesql_vmbind_null"));
	this->cubesql_vmbind_int64 = (cubesql_vmbind_int64_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_int64"); SALibraryFuncionAssert(this->cubesql_vmbind_int64 != NULL, _TSA("cubesql_vmbind_int64"));
	this->cubesql_vmbind_zeroblob = (cubesql_vmbind_zeroblob_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmbind_zeroblob"); SALibraryFuncionAssert(this->cubesql_vmbind_zeroblob != NULL, _TSA("cubesql_vmbind_zeroblob"));
	this->cubesql_vmexecute = (cubesql_vmexecute_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmexecute"); SALibraryFuncionAssert(this->cubesql_vmexecute != NULL, _TSA("cubesql_vmexecute"));
	this->cubesql_vmselect = (cubesql_vmselect_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmselect"); SALibraryFuncionAssert(this->cubesql_vmselect != NULL, _TSA("cubesql_vmselect"));
	this->cubesql_vmclose = (cubesql_vmclose_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_vmclose"); SALibraryFuncionAssert(this->cubesql_vmclose != NULL, _TSA("cubesql_vmclose"));

	this->cubesql_cursor_numrows = (cubesql_cursor_numrows_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_numrows"); SALibraryFuncionAssert(this->cubesql_cursor_numrows != NULL, _TSA("cubesql_cursor_numrows"));
	this->cubesql_cursor_numcolumns = (cubesql_cursor_numcolumns_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_numcolumns"); SALibraryFuncionAssert(this->cubesql_cursor_numcolumns != NULL, _TSA("cubesql_cursor_numcolumns"));
	this->cubesql_cursor_currentrow = (cubesql_cursor_currentrow_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_currentrow"); SALibraryFuncionAssert(this->cubesql_cursor_currentrow != NULL, _TSA("cubesql_cursor_currentrow"));
	this->cubesql_cursor_seek = (cubesql_cursor_seek_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_seek"); SALibraryFuncionAssert(this->cubesql_cursor_seek != NULL, _TSA("cubesql_cursor_seek"));
	this->cubesql_cursor_iseof = (cubesql_cursor_iseof_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_iseof"); SALibraryFuncionAssert(this->cubesql_cursor_iseof != NULL, _TSA("cubesql_cursor_iseof"));
	this->cubesql_cursor_columntype = (cubesql_cursor_columntype_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_columntype"); SALibraryFuncionAssert(this->cubesql_cursor_columntype != NULL, _TSA("cubesql_cursor_columntype"));
	this->cubesql_cursor_field = (cubesql_cursor_field_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_field"); SALibraryFuncionAssert(this->cubesql_cursor_field != NULL, _TSA("cubesql_cursor_field"));
	this->cubesql_cursor_rowid = (cubesql_cursor_rowid_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_rowid"); SALibraryFuncionAssert(this->cubesql_cursor_rowid != NULL, _TSA("cubesql_cursor_rowid"));
	this->cubesql_cursor_int64 = (cubesql_cursor_int64_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_int64"); SALibraryFuncionAssert(this->cubesql_cursor_int64 != NULL, _TSA("cubesql_cursor_int64"));
	this->cubesql_cursor_int = (cubesql_cursor_int_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_int"); SALibraryFuncionAssert(this->cubesql_cursor_int != NULL, _TSA("cubesql_cursor_int"));
	this->cubesql_cursor_double = (cubesql_cursor_double_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_double"); SALibraryFuncionAssert(this->cubesql_cursor_double != NULL, _TSA("cubesql_cursor_double"));
	this->cubesql_cursor_cstring = (cubesql_cursor_cstring_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_cstring"); SALibraryFuncionAssert(this->cubesql_cursor_cstring != NULL, _TSA("cubesql_cursor_cstring"));
	this->cubesql_cursor_cstring_static = (cubesql_cursor_cstring_static_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_cstring_static"); SALibraryFuncionAssert(this->cubesql_cursor_cstring_static != NULL, _TSA("cubesql_cursor_cstring_static"));
	this->cubesql_cursor_free = (cubesql_cursor_free_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_cursor_free"); SALibraryFuncionAssert(this->cubesql_cursor_free != NULL, _TSA("cubesql_cursor_free"));

	this->cubesql_send_data = (cubesql_send_data_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_send_data");
	this->cubesql_send_enddata = (cubesql_send_enddata_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_send_enddata");
	this->cubesql_receive_data = (cubesql_receive_data_t)::GetProcAddress((HMODULE)m_hLibrary, "cubesql_receive_data");
}

/*virtual */
void cubeSqlAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("CUBESQL.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sCubeSQLDLLNames;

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
}

/*virtual */
void cubeSqlAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		::FreeLibrary((HMODULE)m_hLibrary);
		m_hLibrary = NULL;
	}
}

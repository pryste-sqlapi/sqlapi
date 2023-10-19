// cubeSqlAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <cubeSqlAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sCubeSQLDLLNames = 
#ifdef SA_64BIT
	_TSA("cubeSQL_64bit.dll;cubesql.dll");
#else
	_TSA("cubesql.dll");
#endif
#else
#ifndef SHARED_OBJ_SUFFUX
#	if defined(_REENTRANT) || defined(SA_USE_PTHREAD)
#		define SHARED_OBJ_SUFFUX "_r"
#	else
#		define SHARED_OBJ_SUFFUX ""
#	endif
#endif

static const char* g_sCubeSQLDLLNames = "libcubesql" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif


//////////////////////////////////////////////////////////////////////
// cubeSqlConnectionHandles Class
//////////////////////////////////////////////////////////////////////

cubeSqlConnectionHandles::cubeSqlConnectionHandles()
{
	pDb = NULL;
}

//////////////////////////////////////////////////////////////////////
// cubeSqlCommandHandles Class
//////////////////////////////////////////////////////////////////////

cubeSqlCommandHandles::cubeSqlCommandHandles()
{
	pVm = NULL;
	pC = NULL;
}

//////////////////////////////////////////////////////////////////////
// cubeSqlAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void cubeSqlAPI::LoadAPI()
{
	this->cubesql_connect = (cubesql_connect_t)SALoadLibraryFunction(m_hLibrary, "cubesql_connect"); SALibraryFunctionAssert(this->cubesql_connect != NULL, _TSA("cubesql_connect"));
	this->cubesql_connect_ssl = (cubesql_connect_ssl_t)SALoadLibraryFunction(m_hLibrary, "cubesql_connect_ssl"); SALibraryFunctionAssert(this->cubesql_connect_ssl != NULL, _TSA("cubesql_connect_ssl"));
	this->cubesql_disconnect = (cubesql_disconnect_t)SALoadLibraryFunction(m_hLibrary, "cubesql_disconnect"); SALibraryFunctionAssert(this->cubesql_disconnect != NULL, _TSA("cubesql_disconnect"));
	this->cubesql_execute = (cubesql_execute_t)SALoadLibraryFunction(m_hLibrary, "cubesql_execute"); SALibraryFunctionAssert(this->cubesql_execute != NULL, _TSA("cubesql_execute"));
	this->cubesql_select = (cubesql_select_t)SALoadLibraryFunction(m_hLibrary, "cubesql_select"); SALibraryFunctionAssert(this->cubesql_select != NULL, _TSA("cubesql_select"));
	this->cubesql_commit = (cubesql_commit_t)SALoadLibraryFunction(m_hLibrary, "cubesql_commit"); SALibraryFunctionAssert(this->cubesql_commit != NULL, _TSA("cubesql_commit"));
	this->cubesql_rollback = (cubesql_rollback_t)SALoadLibraryFunction(m_hLibrary, "cubesql_rollback"); SALibraryFunctionAssert(this->cubesql_rollback != NULL, _TSA("cubesql_rollback"));
	this->cubesql_bind = (cubesql_bind_t)SALoadLibraryFunction(m_hLibrary, "cubesql_bind"); SALibraryFunctionAssert(this->cubesql_bind != NULL, _TSA("cubesql_bind"));
	this->cubesql_ping = (cubesql_ping_t)SALoadLibraryFunction(m_hLibrary, "cubesql_ping"); SALibraryFunctionAssert(this->cubesql_ping != NULL, _TSA("cubesql_ping"));
	this->cubesql_cancel = (cubesql_cancel_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cancel"); //SALibraryFunctionAssert(this->cubesql_cancel != NULL, _TSA("cubesql_cancel"));
	this->cubesql_errcode = (cubesql_errcode_t)SALoadLibraryFunction(m_hLibrary, "cubesql_errcode"); SALibraryFunctionAssert(this->cubesql_errcode != NULL, _TSA("cubesql_errcode"));
	this->cubesql_errmsg = (cubesql_errmsg_t)SALoadLibraryFunction(m_hLibrary, "cubesql_errmsg"); SALibraryFunctionAssert(this->cubesql_errmsg != NULL, _TSA("cubesql_errmsg"));
	this->cubesql_changes = (cubesql_changes_t)SALoadLibraryFunction(m_hLibrary, "cubesql_changes"); SALibraryFunctionAssert(this->cubesql_changes != NULL, _TSA("cubesql_changes"));
	this->cubesql_trace = (cubesql_trace_t)SALoadLibraryFunction(m_hLibrary, "cubesql_set_trace_callback"); // SALibraryFunctionAssert(this->cubesql_trace != NULL, _TSA("cubesql_trace"));
	if(NULL == this->cubesql_trace)
		this->cubesql_trace = (cubesql_trace_t)SALoadLibraryFunction(m_hLibrary, "cubesql_trace");
	this->cubesql_vmprepare = (cubesql_vmprepare_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmprepare"); SALibraryFunctionAssert(this->cubesql_vmprepare != NULL, _TSA("cubesql_vmprepare"));
	this->cubesql_vmbind_int = (cubesql_vmbind_int_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_int"); SALibraryFunctionAssert(this->cubesql_vmbind_int != NULL, _TSA("cubesql_vmbind_int"));
	this->cubesql_vmbind_double = (cubesql_vmbind_double_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_double"); SALibraryFunctionAssert(this->cubesql_vmbind_double != NULL, _TSA("cubesql_vmbind_double"));
	this->cubesql_vmbind_text = (cubesql_vmbind_text_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_text"); SALibraryFunctionAssert(this->cubesql_vmbind_text != NULL, _TSA("cubesql_vmbind_text"));
	this->cubesql_vmbind_blob = (cubesql_vmbind_blob_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_blob"); SALibraryFunctionAssert(this->cubesql_vmbind_blob != NULL, _TSA("cubesql_vmbind_blob"));
	this->cubesql_vmbind_null = (cubesql_vmbind_null_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_null"); SALibraryFunctionAssert(this->cubesql_vmbind_null != NULL, _TSA("cubesql_vmbind_null"));
	this->cubesql_vmbind_int64 = (cubesql_vmbind_int64_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_int64"); SALibraryFunctionAssert(this->cubesql_vmbind_int64 != NULL, _TSA("cubesql_vmbind_int64"));
	this->cubesql_vmbind_zeroblob = (cubesql_vmbind_zeroblob_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmbind_zeroblob"); SALibraryFunctionAssert(this->cubesql_vmbind_zeroblob != NULL, _TSA("cubesql_vmbind_zeroblob"));
	this->cubesql_vmexecute = (cubesql_vmexecute_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmexecute"); SALibraryFunctionAssert(this->cubesql_vmexecute != NULL, _TSA("cubesql_vmexecute"));
	this->cubesql_vmselect = (cubesql_vmselect_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmselect"); SALibraryFunctionAssert(this->cubesql_vmselect != NULL, _TSA("cubesql_vmselect"));
	this->cubesql_vmclose = (cubesql_vmclose_t)SALoadLibraryFunction(m_hLibrary, "cubesql_vmclose"); SALibraryFunctionAssert(this->cubesql_vmclose != NULL, _TSA("cubesql_vmclose"));

	this->cubesql_cursor_numrows = (cubesql_cursor_numrows_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_numrows"); SALibraryFunctionAssert(this->cubesql_cursor_numrows != NULL, _TSA("cubesql_cursor_numrows"));
	this->cubesql_cursor_numcolumns = (cubesql_cursor_numcolumns_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_numcolumns"); SALibraryFunctionAssert(this->cubesql_cursor_numcolumns != NULL, _TSA("cubesql_cursor_numcolumns"));
	this->cubesql_cursor_currentrow = (cubesql_cursor_currentrow_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_currentrow"); SALibraryFunctionAssert(this->cubesql_cursor_currentrow != NULL, _TSA("cubesql_cursor_currentrow"));
	this->cubesql_cursor_seek = (cubesql_cursor_seek_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_seek"); SALibraryFunctionAssert(this->cubesql_cursor_seek != NULL, _TSA("cubesql_cursor_seek"));
	this->cubesql_cursor_iseof = (cubesql_cursor_iseof_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_iseof"); SALibraryFunctionAssert(this->cubesql_cursor_iseof != NULL, _TSA("cubesql_cursor_iseof"));
	this->cubesql_cursor_columntype = (cubesql_cursor_columntype_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_columntype"); SALibraryFunctionAssert(this->cubesql_cursor_columntype != NULL, _TSA("cubesql_cursor_columntype"));
	this->cubesql_cursor_field = (cubesql_cursor_field_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_field"); SALibraryFunctionAssert(this->cubesql_cursor_field != NULL, _TSA("cubesql_cursor_field"));
	this->cubesql_cursor_rowid = (cubesql_cursor_rowid_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_rowid"); SALibraryFunctionAssert(this->cubesql_cursor_rowid != NULL, _TSA("cubesql_cursor_rowid"));
	this->cubesql_cursor_int64 = (cubesql_cursor_int64_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_int64"); SALibraryFunctionAssert(this->cubesql_cursor_int64 != NULL, _TSA("cubesql_cursor_int64"));
	this->cubesql_cursor_int = (cubesql_cursor_int_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_int"); SALibraryFunctionAssert(this->cubesql_cursor_int != NULL, _TSA("cubesql_cursor_int"));
	this->cubesql_cursor_double = (cubesql_cursor_double_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_double"); SALibraryFunctionAssert(this->cubesql_cursor_double != NULL, _TSA("cubesql_cursor_double"));
	this->cubesql_cursor_cstring = (cubesql_cursor_cstring_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_cstring"); SALibraryFunctionAssert(this->cubesql_cursor_cstring != NULL, _TSA("cubesql_cursor_cstring"));
	this->cubesql_cursor_cstring_static = (cubesql_cursor_cstring_static_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_cstring_static"); SALibraryFunctionAssert(this->cubesql_cursor_cstring_static != NULL, _TSA("cubesql_cursor_cstring_static"));
	this->cubesql_cursor_free = (cubesql_cursor_free_t)SALoadLibraryFunction(m_hLibrary, "cubesql_cursor_free"); SALibraryFunctionAssert(this->cubesql_cursor_free != NULL, _TSA("cubesql_cursor_free"));

	this->cubesql_send_data = (cubesql_send_data_t)SALoadLibraryFunction(m_hLibrary, "cubesql_send_data");
	this->cubesql_send_enddata = (cubesql_send_enddata_t)SALoadLibraryFunction(m_hLibrary, "cubesql_send_enddata");
	this->cubesql_receive_data = (cubesql_receive_data_t)SALoadLibraryFunction(m_hLibrary, "cubesql_receive_data");

	this->cubesql_affected_rows = (cubesql_affected_rows_t)SALoadLibraryFunction(m_hLibrary, "cubesql_affected_rows");
	this->cubesql_last_inserted_rowID = (cubesql_last_inserted_rowID_t)SALoadLibraryFunction(m_hLibrary, "cubesql_last_inserted_rowID");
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

			// load CubeSQL library
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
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
}

/*virtual */
void cubeSqlAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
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

cubeSqlAPI::cubeSqlAPI() : m_hLibrary(NULL), m_nDLLVersionLoaded(0)
{
	ResetAPI();
}

void cubeSqlAPI::SetTraceFunction(SAConnection& con, cubesql_trace_callback trace, void* arg)
{
	if (con.isConnected())
	{
		cubeSqlConnectionHandles* pCH = (cubeSqlConnectionHandles*)con.NativeHandles();
		if(NULL != this->cubesql_trace)
			this->cubesql_trace(pCH->pDb, trace, arg);
	}
}

void cubeSqlAPI::ResetAPI()
{
	this->cubesql_connect = NULL;
	this->cubesql_connect_ssl = NULL;
	this->cubesql_disconnect = NULL;
	this->cubesql_execute = NULL;
	this->cubesql_select = NULL;
	this->cubesql_commit = NULL;
	this->cubesql_rollback = NULL;
	this->cubesql_bind = NULL;
	this->cubesql_ping = NULL;
	this->cubesql_cancel = NULL;
	this->cubesql_errcode = NULL;
	this->cubesql_errmsg = NULL;
	this->cubesql_changes = NULL;
	this->cubesql_trace = NULL;

	this->cubesql_vmprepare = NULL;
	this->cubesql_vmbind_int = NULL;
	this->cubesql_vmbind_double = NULL;
	this->cubesql_vmbind_text = NULL;
	this->cubesql_vmbind_blob = NULL;
	this->cubesql_vmbind_null = NULL;
	this->cubesql_vmbind_int64 = NULL;
	this->cubesql_vmbind_zeroblob = NULL;
	this->cubesql_vmexecute = NULL;
	this->cubesql_vmselect = NULL;
	this->cubesql_vmclose = NULL;

	this->cubesql_cursor_numrows = NULL;
	this->cubesql_cursor_numcolumns = NULL;
	this->cubesql_cursor_currentrow = NULL;
	this->cubesql_cursor_seek = NULL;
	this->cubesql_cursor_iseof = NULL;
	this->cubesql_cursor_columntype = NULL;
	this->cubesql_cursor_field = NULL;
	this->cubesql_cursor_rowid = NULL;
	this->cubesql_cursor_int64 = NULL;
	this->cubesql_cursor_int = NULL;
	this->cubesql_cursor_double = NULL;
	this->cubesql_cursor_cstring = NULL;
	this->cubesql_cursor_cstring_static = NULL;
	this->cubesql_cursor_free = NULL;

	this->cubesql_send_data = NULL;
	this->cubesql_send_enddata = NULL;
	this->cubesql_receive_data = NULL;

	this->cubesql_affected_rows = NULL;
	this->cubesql_last_inserted_rowID = NULL;
}

/*virtual */
int cubeSqlAPI::GetClientVersion() const
{
	return 0l;
}

void cubeSqlAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_CUBESQL
	this->cubesql_connect = ::cubesql_connect;
	this->cubesql_connect_ssl = ::cubesql_connect_ssl;
	this->cubesql_disconnect = ::cubesql_disconnect;
	this->cubesql_execute = ::cubesql_execute;
	this->cubesql_select = ::cubesql_select;
	this->cubesql_commit = ::cubesql_commit;
	this->cubesql_rollback = ::cubesql_rollback;
	this->cubesql_bind = ::cubesql_bind;
	this->cubesql_ping = ::cubesql_ping;
	this->cubesql_cancel = ::cubesql_cancel;
	this->cubesql_errcode = ::cubesql_errcode;
	this->cubesql_errmsg = ::cubesql_errmsg;
	this->cubesql_changes = ::cubesql_changes;
	this->cubesql_trace = ::cubesql_set_trace_callback; // ::cubesql_trace;

	this->cubesql_vmprepare = ::cubesql_vmprepare;
	this->cubesql_vmbind_int = ::cubesql_vmbind_int;
	this->cubesql_vmbind_double = ::cubesql_vmbind_double;
	this->cubesql_vmbind_text = ::cubesql_vmbind_text;
	this->cubesql_vmbind_blob = ::cubesql_vmbind_blob;
	this->cubesql_vmbind_null = ::cubesql_vmbind_null;
	this->cubesql_vmbind_int64 = ::cubesql_vmbind_int64;
	this->cubesql_vmbind_zeroblob = ::cubesql_vmbind_zeroblob;
	this->cubesql_vmexecute = ::cubesql_vmexecute;
	this->cubesql_vmselect = ::cubesql_vmselect;
	this->cubesql_vmclose = ::cubesql_vmclose;

	this->cubesql_cursor_numrows = ::cubesql_cursor_numrows;
	this->cubesql_cursor_numcolumns = ::cubesql_cursor_numcolumns;
	this->cubesql_cursor_currentrow = ::cubesql_cursor_currentrow;
	this->cubesql_cursor_seek = ::cubesql_cursor_seek;
	this->cubesql_cursor_iseof = ::cubesql_cursor_iseof;
	this->cubesql_cursor_columntype = ::cubesql_cursor_columntype;
	this->cubesql_cursor_field = ::cubesql_cursor_field;
	this->cubesql_cursor_rowid = ::cubesql_cursor_rowid;
	this->cubesql_cursor_int64 = ::cubesql_cursor_int64;
	this->cubesql_cursor_int = ::cubesql_cursor_int;
	this->cubesql_cursor_double = ::cubesql_cursor_double;
	this->cubesql_cursor_cstring = ::cubesql_cursor_cstring;
	this->cubesql_cursor_cstring_static = ::cubesql_cursor_cstring_static;
	this->cubesql_cursor_free = ::cubesql_cursor_free;

	this->cubesql_send_data = ::cubesql_send_data;
	this->cubesql_send_enddata = ::cubesql_send_enddata;
	this->cubesql_receive_data = ::cubesql_receive_data;

	this->cubesql_affected_rows = ::cubesql_affected_rows;
	this->cubesql_last_inserted_rowID = ::cubesql_last_inserted_rowID;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_CUBESQL
}

void cubeSqlAPI::Check(csqldb* pDb, const SAString& sCommandText, int nError)
{
	if (CUBESQL_NOERR == nError)
		return;

	SAString sMessage;
	int nDbError = nError;
	if (CUBESQL_ERR == nError)
	{
		if (NULL == pDb)
			throw SAException(SA_Library_Error, nError, -1, _TSA("Fatal error: m_handles.pDb => NULL"));

		nDbError = this->cubesql_errcode(pDb);
		sMessage = (const char*)this->cubesql_errmsg(pDb);
	}
	else if (CUBESQL_PARAMETER_ERROR == nError)
	{
		sMessage = _TSA("Parameter error(s)");
	}
	else if (CUBESQL_MEMORY_ERROR == nError)
	{
		sMessage = _TSA("Memory error(s)");
	}
	else if (CUBESQL_PROTOCOL_ERROR == nError)
	{
		sMessage = _TSA("Protocol error(s)");
	}
	else if (CUBESQL_ZLIB_ERROR == nError)
	{
		sMessage = _TSA("ZLIB error(s)");
	}
	else if (CUBESQL_SSL_ERROR == nError)
	{
		sMessage = _TSA("SSL error(s)");
	}
	else if (CUBESQL_SSL_CERT_ERROR == nError)
	{
		sMessage = _TSA("SSL sert error(s)");
	}
	else if (CUBESQL_SSL_DISABLED_ERROR == nError)
	{
		sMessage = _TSA("SSL disabled error(s)");
	}

	throw SAException(SA_DBMS_API_Error, nDbError, sCommandText, -1, sMessage);
}

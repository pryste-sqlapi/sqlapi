// sybAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <sybAPI.h>

#ifdef SQLAPI_WINDOWS
#ifdef SA_64BIT
#	define SHARED_OBJ_SUFFUX _TSA("64")
#else
#	define SHARED_OBJ_SUFFUX _TSA("")
#endif

static const SAChar *g_sDLLName_CT = _TSA("libsybct") SHARED_OBJ_SUFFUX SHARED_OBJ_EXT _TSA(";libct") SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const SAChar *g_sDLLName_CS = _TSA("libsybcs") SHARED_OBJ_SUFFUX SHARED_OBJ_EXT _TSA(";libcs") SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#else
#ifndef SHARED_OBJ_SUFFUX
#	if defined(_REENTRANT) || defined(SA_USE_PTHREAD)
#		ifdef SA_64BIT
#			define SHARED_OBJ_SUFFUX "_r64"
#		else
#			define SHARED_OBJ_SUFFUX "_r"
#		endif
#	else
#		ifdef SA_64BIT
#			define SHARED_OBJ_SUFFUX "64"
#		else
#			define SHARED_OBJ_SUFFUX ""
#		endif
#	endif
#endif

//
// System libraries Sybase CD-Lib can require
//
// HPUX(PA-RISK): -lcl -lm -ldld -lBSD
// HPUX(ia64): -lcl -lm -ldld
// Linux: -ldl -lnsl -lm
// Solaris: -lsocket -lnsl -ldl -m
// AIX: -lm

//
// Network libraries, we used to load them - should be loaded by OCS
/*
static const char *g_sDLLName_INSCK = "libinsck" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_TLI = "libtli" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
*/

//
// Communication libraries
#if defined(SQLAPI_AIX)
static const char* g_sDLLName_INTL = "libsybintl" SHARED_OBJ_SUFFUX ".so:libsybintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libintl" SHARED_OBJ_SUFFUX ".so:libintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_COMN = "libsybcomn" SHARED_OBJ_SUFFUX ".so:libsybcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcomn" SHARED_OBJ_SUFFUX ".so:libcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_TCL = "libsybtcl" SHARED_OBJ_SUFFUX ".so:libsybtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libtcl" SHARED_OBJ_SUFFUX "so.:libtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#else
static const char* g_sDLLName_INTL = "libsybintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_COMN = "libsybcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_TCL = "libsybtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif

// From ASE 15.0 - seems should be auto loaded too
/*
static const char *g_sDLLName_UNIC = "libsybunic" SHARED_OBJ_SUFFUX  SHARED_OBJ_EXT;
*/

// CT-Lib, CS-Lib
#if defined (SQLAPI_AIX)
static const char* g_sDLLName_CS = "libsybcs" SHARED_OBJ_SUFFUX ".so:libsybcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcs" SHARED_OBJ_SUFFUX ".so:libcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_CT = "libsybct" SHARED_OBJ_SUFFUX ".so:libsybct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libct" SHARED_OBJ_SUFFUX ".so:libct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#else
static const char* g_sDLLName_CS = "libsybcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char* g_sDLLName_CT = "libsybct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif
#endif

//////////////////////////////////////////////////////////////////////
// sybConnectionHandles Class
//////////////////////////////////////////////////////////////////////
sybConnectionHandles::sybConnectionHandles()
{
	m_connection = NULL;
}

//////////////////////////////////////////////////////////////////////
// sybCommandHandles Class
//////////////////////////////////////////////////////////////////////
sybCommandHandles::sybCommandHandles()
{
	m_command = NULL;
}

//////////////////////////////////////////////////////////////////////
// SASybErrInfo Class
//////////////////////////////////////////////////////////////////////
SASybErrInfo::SASybErrInfo() : msgnumber(0), line(-1)
{
	memset(msgstring, 0, CS_MAX_MSG);

	fMsgHandler = NULL;
	pMsgAddInfo = NULL;
}

/*virtual */
SASybErrInfo::~SASybErrInfo()
{
}


/*static */
CS_RETCODE CS_PUBLIC sybAPI::DefaultClientMsg_cb(
	CS_CONTEXT* context, CS_CONNECTION* connection, CS_CLIENTMSG* message)
{
	SASybErrInfo* pSybErrInfo = getSybErrInfo(pLastAPI, context, connection);
	if (!pSybErrInfo)
		return CS_SUCCEED;

	SACriticalSectionScope cs(pSybErrInfo);

	if (pSybErrInfo->msgnumber == 0	// only if no error is waiting to be handled yet
		&& message->severity != CS_SV_INFORM)
	{
		int nLength = sa_min(message->msgstringlen, CS_MAX_MSG);
		pSybErrInfo->msgnumber = message->msgnumber;
		sa_strncpy(pSybErrInfo->msgstring, message->msgstring, nLength);
		pSybErrInfo->msgstring[nLength] = 0;
		pSybErrInfo->line = -1;

		if (CS_SEVERITY(message->msgnumber) == CS_SV_RETRY_FAIL &&
			CS_NUMBER(message->msgnumber) == 63 &&
			CS_ORIGIN(message->msgnumber) == 2 &&
			CS_LAYER(message->msgnumber) == 1)
		{
			CS_INT status = 0;
			if (pLastAPI->ct_con_props(connection, CS_GET, CS_LOGIN_STATUS,
				&status, CS_UNUSED, NULL) == CS_SUCCEED && status)
			{
				// command timeout
				pLastAPI->ct_cancel(connection, NULL, CS_CANCEL_ATTN);
			}
		}
	}

	if (NULL != pSybErrInfo->fMsgHandler)
		pSybErrInfo->fMsgHandler(message, false, pSybErrInfo->pMsgAddInfo);
	else if (NULL != pLastAPI->errorInfo.fMsgHandler)
		pLastAPI->errorInfo.fMsgHandler(message, false, pLastAPI->errorInfo.pMsgAddInfo);

	return CS_SUCCEED;
}

/*static */
CS_RETCODE CS_PUBLIC sybAPI::DefaultServerMsg_cb(
	CS_CONTEXT* context, CS_CONNECTION* connection, CS_SERVERMSG* message)
{
	SASybErrInfo* pSybErrInfo = getSybErrInfo(pLastAPI, context, connection);
	if (!pSybErrInfo)
		return CS_SUCCEED;

	SACriticalSectionScope cs(pSybErrInfo);

	if (pSybErrInfo->msgnumber == 0	// only if no error is waiting to be handled yet
		&& message->severity > 10)
	{
		pSybErrInfo->msgnumber = message->msgnumber;
		if (message->proclen)
		{
			int nLength = sa_min(message->proclen, CS_MAX_MSG - 2);
			sa_strncpy(pSybErrInfo->msgstring, message->proc, nLength);
			pSybErrInfo->msgstring[nLength] = 0;			
			sa_strncat(pSybErrInfo->msgstring, ": ", 2);
			sa_strncat(pSybErrInfo->msgstring, message->text, sa_min(message->textlen, CS_MAX_MSG - nLength - 2));
		}
		else
		{
			int nLength = sa_min(message->textlen, CS_MAX_MSG);
			sa_strncpy(pSybErrInfo->msgstring, message->text, nLength);
			pSybErrInfo->msgstring[nLength] = 0;
		}
		pSybErrInfo->line = message->line;
	}

	if (NULL != pSybErrInfo->fMsgHandler)
		pSybErrInfo->fMsgHandler(message, true, pSybErrInfo->pMsgAddInfo);
	else if (NULL != pLastAPI->errorInfo.fMsgHandler)
		pLastAPI->errorInfo.fMsgHandler(message, true, pLastAPI->errorInfo.pMsgAddInfo);

	return CS_SUCCEED;
}

//////////////////////////////////////////////////////////////////////
// sybAPI Class
//////////////////////////////////////////////////////////////////////
/*static */
sybAPI* sybAPI::pLastAPI = NULL;

/*static */
SASybErrInfo* sybAPI::getSybErrInfo(const sybAPI* pAPI, CS_CONTEXT* context, CS_CONNECTION* connection)
{
	if (!pAPI)
		return NULL;

	SASybErrInfo* pSybErrInfo = NULL;
	// get (allocated) user data where to return error info
	if (connection)
	{
		pAPI->ct_con_props(
			connection,
			CS_GET,
			CS_USERDATA,
			&pSybErrInfo,
			(CS_INT)sizeof(SASybErrInfo*),
			NULL);
	}
	if (!pSybErrInfo && context)
	{
		pAPI->cs_config(
			context,
			CS_GET,
			CS_USERDATA,
			&pSybErrInfo,
			(CS_INT)sizeof(SASybErrInfo*),
			NULL);
	}

	assert(pSybErrInfo);
	return pSybErrInfo;
}

/*virtual */
void sybAPI::LoadAPI()
{
	this->ct_debug = (ct_debug_t)SALoadLibraryFunction(m_hDLL_CT, "ct_debug"); SALibraryFunctionAssert(this->ct_debug != NULL, _TSA("ct_debug"));
	this->ct_bind = (ct_bind_t)SALoadLibraryFunction(m_hDLL_CT, "ct_bind");	SALibraryFunctionAssert(this->ct_bind != NULL, _TSA("ct_bind"));
	this->ct_br_column = (ct_br_column_t)SALoadLibraryFunction(m_hDLL_CT, "ct_br_column");	SALibraryFunctionAssert(this->ct_br_column != NULL, _TSA("ct_br_column"));
	this->ct_br_table = (ct_br_table_t)SALoadLibraryFunction(m_hDLL_CT, "ct_br_table");	SALibraryFunctionAssert(this->ct_br_table != NULL, _TSA("ct_br_table"));
	this->ct_callback = (ct_callback_t)SALoadLibraryFunction(m_hDLL_CT, "ct_callback");	SALibraryFunctionAssert(this->ct_callback != NULL, _TSA("ct_callback"));
	this->ct_cancel = (ct_cancel_t)SALoadLibraryFunction(m_hDLL_CT, "ct_cancel");	SALibraryFunctionAssert(this->ct_cancel != NULL, _TSA("ct_cancel"));
	this->ct_capability = (ct_capability_t)SALoadLibraryFunction(m_hDLL_CT, "ct_capability");	SALibraryFunctionAssert(this->ct_capability != NULL, _TSA("ct_capability"));
	this->ct_compute_info = (ct_compute_info_t)SALoadLibraryFunction(m_hDLL_CT, "ct_compute_info");	SALibraryFunctionAssert(this->ct_compute_info != NULL, _TSA("ct_compute_info"));
	this->ct_close = (ct_close_t)SALoadLibraryFunction(m_hDLL_CT, "ct_close");	SALibraryFunctionAssert(this->ct_close != NULL, _TSA("ct_close"));
	this->ct_cmd_alloc = (ct_cmd_alloc_t)SALoadLibraryFunction(m_hDLL_CT, "ct_cmd_alloc");	SALibraryFunctionAssert(this->ct_cmd_alloc != NULL, _TSA("ct_cmd_alloc"));
	this->ct_cmd_drop = (ct_cmd_drop_t)SALoadLibraryFunction(m_hDLL_CT, "ct_cmd_drop");	SALibraryFunctionAssert(this->ct_cmd_drop != NULL, _TSA("ct_cmd_drop"));
	this->ct_cmd_props = (ct_cmd_props_t)SALoadLibraryFunction(m_hDLL_CT, "ct_cmd_props");	SALibraryFunctionAssert(this->ct_cmd_props != NULL, _TSA("ct_cmd_props"));
	this->ct_command = (ct_command_t)SALoadLibraryFunction(m_hDLL_CT, "ct_command");	SALibraryFunctionAssert(this->ct_command != NULL, _TSA("ct_command"));
	this->ct_con_alloc = (ct_con_alloc_t)SALoadLibraryFunction(m_hDLL_CT, "ct_con_alloc");	SALibraryFunctionAssert(this->ct_con_alloc != NULL, _TSA("ct_con_alloc"));
	this->ct_con_drop = (ct_con_drop_t)SALoadLibraryFunction(m_hDLL_CT, "ct_con_drop");	SALibraryFunctionAssert(this->ct_con_drop != NULL, _TSA("ct_con_drop"));
	this->ct_con_props = (ct_con_props_t)SALoadLibraryFunction(m_hDLL_CT, "ct_con_props");	SALibraryFunctionAssert(this->ct_con_props != NULL, _TSA("ct_con_props"));
	this->ct_connect = (ct_connect_t)SALoadLibraryFunction(m_hDLL_CT, "ct_connect");	SALibraryFunctionAssert(this->ct_connect != NULL, _TSA("ct_connect"));
	this->ct_config = (ct_config_t)SALoadLibraryFunction(m_hDLL_CT, "ct_config");	SALibraryFunctionAssert(this->ct_config != NULL, _TSA("ct_config"));
	this->ct_cursor = (ct_cursor_t)SALoadLibraryFunction(m_hDLL_CT, "ct_cursor");	SALibraryFunctionAssert(this->ct_cursor != NULL, _TSA("ct_cursor"));
	this->ct_dyndesc = (ct_dyndesc_t)SALoadLibraryFunction(m_hDLL_CT, "ct_dyndesc");	SALibraryFunctionAssert(this->ct_dyndesc != NULL, _TSA("ct_dyndesc"));
	this->ct_describe = (ct_describe_t)SALoadLibraryFunction(m_hDLL_CT, "ct_describe");	SALibraryFunctionAssert(this->ct_describe != NULL, _TSA("ct_describe"));
	this->ct_diag = (ct_diag_t)SALoadLibraryFunction(m_hDLL_CT, "ct_diag");	SALibraryFunctionAssert(this->ct_diag != NULL, _TSA("ct_diag"));
	this->ct_dynamic = (ct_dynamic_t)SALoadLibraryFunction(m_hDLL_CT, "ct_dynamic");	SALibraryFunctionAssert(this->ct_dynamic != NULL, _TSA("ct_dynamic"));
	this->ct_dynsqlda = (ct_dynsqlda_t)SALoadLibraryFunction(m_hDLL_CT, "ct_dynsqlda");	//SALibraryFunctionAssert(this->ct_dynsqlda != NULL, _TSA("ct_dynsqlda"));
	this->ct_exit = (ct_exit_t)SALoadLibraryFunction(m_hDLL_CT, "ct_exit");	SALibraryFunctionAssert(this->ct_exit != NULL, _TSA("ct_exit"));
	this->ct_fetch = (ct_fetch_t)SALoadLibraryFunction(m_hDLL_CT, "ct_fetch");	SALibraryFunctionAssert(this->ct_fetch != NULL, _TSA("ct_fetch"));
	this->ct_getformat = (ct_getformat_t)SALoadLibraryFunction(m_hDLL_CT, "ct_getformat");	SALibraryFunctionAssert(this->ct_getformat != NULL, _TSA("ct_getformat"));
	this->ct_keydata = (ct_keydata_t)SALoadLibraryFunction(m_hDLL_CT, "ct_keydata");	SALibraryFunctionAssert(this->ct_keydata != NULL, _TSA("ct_keydata"));
	this->ct_init = (ct_init_t)SALoadLibraryFunction(m_hDLL_CT, "ct_init");	SALibraryFunctionAssert(this->ct_init != NULL, _TSA("ct_init"));
	this->ct_options = (ct_options_t)SALoadLibraryFunction(m_hDLL_CT, "ct_options");	SALibraryFunctionAssert(this->ct_options != NULL, _TSA("ct_options"));
	this->ct_param = (syb_ct_param_t)SALoadLibraryFunction(m_hDLL_CT, "ct_param");	SALibraryFunctionAssert(this->ct_param != NULL, _TSA("ct_param"));
	this->ct_getloginfo = (ct_getloginfo_t)SALoadLibraryFunction(m_hDLL_CT, "ct_getloginfo");	SALibraryFunctionAssert(this->ct_getloginfo != NULL, _TSA("ct_getloginfo"));
	this->ct_setloginfo = (ct_setloginfo_t)SALoadLibraryFunction(m_hDLL_CT, "ct_setloginfo");	SALibraryFunctionAssert(this->ct_setloginfo != NULL, _TSA("ct_setloginfo"));
	this->ct_recvpassthru = (ct_recvpassthru_t)SALoadLibraryFunction(m_hDLL_CT, "ct_recvpassthru");	SALibraryFunctionAssert(this->ct_recvpassthru != NULL, _TSA("ct_recvpassthru"));
	this->ct_sendpassthru = (ct_sendpassthru_t)SALoadLibraryFunction(m_hDLL_CT, "ct_sendpassthru");	SALibraryFunctionAssert(this->ct_sendpassthru != NULL, _TSA("ct_sendpassthru"));
	this->ct_poll = (ct_poll_t)SALoadLibraryFunction(m_hDLL_CT, "ct_poll");	SALibraryFunctionAssert(this->ct_poll != NULL, _TSA("ct_poll"));
	this->ct_remote_pwd = (ct_remote_pwd_t)SALoadLibraryFunction(m_hDLL_CT, "ct_remote_pwd");	SALibraryFunctionAssert(this->ct_remote_pwd != NULL, _TSA("ct_remote_pwd"));
	this->ct_results = (ct_results_t)SALoadLibraryFunction(m_hDLL_CT, "ct_results");	SALibraryFunctionAssert(this->ct_results != NULL, _TSA("ct_results"));
	this->ct_res_info = (ct_res_info_t)SALoadLibraryFunction(m_hDLL_CT, "ct_res_info");	SALibraryFunctionAssert(this->ct_res_info != NULL, _TSA("ct_res_info"));
	this->ct_send = (ct_send_t)SALoadLibraryFunction(m_hDLL_CT, "ct_send");	SALibraryFunctionAssert(this->ct_send != NULL, _TSA("ct_send"));
	this->ct_get_data = (ct_get_data_t)SALoadLibraryFunction(m_hDLL_CT, "ct_get_data");	SALibraryFunctionAssert(this->ct_get_data != NULL, _TSA("ct_get_data"));
	this->ct_send_data = (ct_send_data_t)SALoadLibraryFunction(m_hDLL_CT, "ct_send_data");	SALibraryFunctionAssert(this->ct_send_data != NULL, _TSA("ct_send_data"));
	this->ct_data_info = (ct_data_info_t)SALoadLibraryFunction(m_hDLL_CT, "ct_data_info");	SALibraryFunctionAssert(this->ct_data_info != NULL, _TSA("ct_data_info"));
	this->ct_wakeup = (ct_wakeup_t)SALoadLibraryFunction(m_hDLL_CT, "ct_wakeup");	SALibraryFunctionAssert(this->ct_wakeup != NULL, _TSA("ct_wakeup"));
	this->ct_labels = (ct_labels_t)SALoadLibraryFunction(m_hDLL_CT, "ct_labels");	SALibraryFunctionAssert(this->ct_labels != NULL, _TSA("ct_labels"));
	this->ct_ds_lookup = (ct_ds_lookup_t)SALoadLibraryFunction(m_hDLL_CT, "ct_ds_lookup");	//SALibraryFunctionAssert(this->ct_ds_lookup != NULL, _TSA("ct_ds_lookup"));
	this->ct_ds_dropobj = (ct_ds_dropobj_t)SALoadLibraryFunction(m_hDLL_CT, "ct_ds_dropobj");	//SALibraryFunctionAssert(this->ct_ds_dropobj != NULL, _TSA("ct_ds_dropobj"));
	this->ct_ds_objinfo = (ct_ds_objinfo_t)SALoadLibraryFunction(m_hDLL_CT, "ct_ds_objinfo");	//SALibraryFunctionAssert(this->ct_ds_objinfo != NULL, _TSA("ct_ds_objinfo"));
	this->ct_setparam = (ct_setparam_t)SALoadLibraryFunction(m_hDLL_CT, "ct_setparam");	//SALibraryFunctionAssert(this->ct_setparam != NULL, _TSA("ct_setparam"));

	this->ct_scroll_fetch = (ct_scroll_fetch_t)SALoadLibraryFunction(m_hDLL_CT, "ct_scroll_fetch");

	this->cs_calc = (cs_calc_t)SALoadLibraryFunction(m_hDLL_CS, "cs_calc");	SALibraryFunctionAssert(this->cs_calc != NULL, _TSA("cs_calc"));
	this->cs_cmp = (cs_cmp_t)SALoadLibraryFunction(m_hDLL_CS, "cs_cmp");	SALibraryFunctionAssert(this->cs_cmp != NULL, _TSA("cs_cmp"));
	this->cs_convert = (cs_convert_t)SALoadLibraryFunction(m_hDLL_CS, "cs_convert");	SALibraryFunctionAssert(this->cs_convert != NULL, _TSA("cs_convert"));
	this->cs_will_convert = (cs_will_convert_t)SALoadLibraryFunction(m_hDLL_CS, "cs_will_convert");	SALibraryFunctionAssert(this->cs_will_convert != NULL, _TSA("cs_will_convert"));
	this->cs_set_convert = (cs_set_convert_t)SALoadLibraryFunction(m_hDLL_CS, "cs_set_convert");	SALibraryFunctionAssert(this->cs_set_convert != NULL, _TSA("cs_set_convert"));
	this->cs_setnull = (cs_setnull_t)SALoadLibraryFunction(m_hDLL_CS, "cs_setnull");	SALibraryFunctionAssert(this->cs_setnull != NULL, _TSA("cs_setnull"));
	this->cs_config = (cs_config_t)SALoadLibraryFunction(m_hDLL_CS, "cs_config");	SALibraryFunctionAssert(this->cs_config != NULL, _TSA("cs_config"));
	this->cs_ctx_alloc = (cs_ctx_alloc_t)SALoadLibraryFunction(m_hDLL_CS, "cs_ctx_alloc");	SALibraryFunctionAssert(this->cs_ctx_alloc != NULL, _TSA("cs_ctx_alloc"));
	this->cs_ctx_drop = (cs_ctx_drop_t)SALoadLibraryFunction(m_hDLL_CS, "cs_ctx_drop");	SALibraryFunctionAssert(this->cs_ctx_drop != NULL, _TSA("cs_ctx_drop"));
	this->cs_ctx_global = (cs_ctx_global_t)SALoadLibraryFunction(m_hDLL_CS, "cs_ctx_global");	SALibraryFunctionAssert(this->cs_ctx_global != NULL, _TSA("cs_ctx_global"));
	this->cs_objects = (cs_objects_t)SALoadLibraryFunction(m_hDLL_CS, "cs_objects");	SALibraryFunctionAssert(this->cs_objects != NULL, _TSA("cs_objects"));
	this->cs_diag = (cs_diag_t)SALoadLibraryFunction(m_hDLL_CS, "cs_diag");	SALibraryFunctionAssert(this->cs_diag != NULL, _TSA("cs_diag"));
	this->cs_dt_crack = (cs_dt_crack_t)SALoadLibraryFunction(m_hDLL_CS, "cs_dt_crack");	SALibraryFunctionAssert(this->cs_dt_crack != NULL, _TSA("cs_dt_crack"));
	this->cs_dt_info = (cs_dt_info_t)SALoadLibraryFunction(m_hDLL_CS, "cs_dt_info");	SALibraryFunctionAssert(this->cs_dt_info != NULL, _TSA("cs_dt_info"));
	this->cs_locale = (cs_locale_t)SALoadLibraryFunction(m_hDLL_CS, "cs_locale");	SALibraryFunctionAssert(this->cs_locale != NULL, _TSA("cs_locale"));
	this->cs_loc_alloc = (cs_loc_alloc_t)SALoadLibraryFunction(m_hDLL_CS, "cs_loc_alloc");	SALibraryFunctionAssert(this->cs_loc_alloc != NULL, _TSA("cs_loc_alloc"));
	this->cs_loc_drop = (cs_loc_drop_t)SALoadLibraryFunction(m_hDLL_CS, "cs_loc_drop");	SALibraryFunctionAssert(this->cs_loc_drop != NULL, _TSA("cs_loc_drop"));
	this->cs_strbuild = (cs_strbuild_t)SALoadLibraryFunction(m_hDLL_CS, "cs_strbuild");	SALibraryFunctionAssert(this->cs_strbuild != NULL, _TSA("cs_strbuild"));
	this->cs_strcmp = (cs_strcmp_t)SALoadLibraryFunction(m_hDLL_CS, "cs_strcmp");	SALibraryFunctionAssert(this->cs_strcmp != NULL, _TSA("cs_strcmp"));
	this->cs_time = (cs_time_t)SALoadLibraryFunction(m_hDLL_CS, "cs_time");	SALibraryFunctionAssert(this->cs_time != NULL, _TSA("cs_time"));
	this->cs_manage_convert = (cs_manage_convert_t)SALoadLibraryFunction(m_hDLL_CS, "cs_manage_convert");	//SALibraryFunctionAssert(this->cs_manage_convert != NULL, _TSA("cs_manage_convert"));
	this->cs_conv_mult = (cs_conv_mult_t)SALoadLibraryFunction(m_hDLL_CS, "cs_conv_mult");	//SALibraryFunctionAssert(this->cs_conv_mult != NULL, _TSA("cs_conv_mult"));
}

/*virtual */
void sybAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hDLL_CS || !m_hDLL_CT)
	{
		try
		{
			// WARNING:
			// adding RTLD_GLOBAL flag will cause core dump 
			// at ct_exit on some systems,
			// for example on Alpha Compaq True64 UNIX

			SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SYBCT.LIBS"));
			if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
			{
				LoadStaticAPI();

				m_hDLL_CS = m_hDLL_CT = SQLAPI_STATIC_LIB_HANDLE;
			}
			else
			{
#ifndef SQLAPI_WINDOWS
				sLibsList = pOptions->Option(_TSA("SYBINTL.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_INTL;
				m_hDLL_INTL = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_INTL)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				sLibsList = pOptions->Option(_TSA("SYBCOMN.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_COMN;
				m_hDLL_COMN = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_COMN)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				sLibsList = pOptions->Option(_TSA("SYBTCL.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_TCL;
				m_hDLL_TCL = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_TCL)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);
#endif
				sLibsList = pOptions->Option(_TSA("SYBCT.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_CT;
				m_hDLL_CT = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_CT)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				sLibsList = pOptions->Option(_TSA("SYBCS.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_CS;
				m_hDLL_CS = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_CS)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				LoadAPI();
			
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
			}
		}
		catch (SAException &)
		{
			// clean up
			if (NULL != m_hDLL_CT)
				SAFreeLibrary(m_hDLL_CT);
			m_hDLL_CT = NULL;
			if (NULL != m_hDLL_CS)
				SAFreeLibrary(m_hDLL_CS);
			m_hDLL_CS = NULL;
			if (NULL != m_hDLL_TCL)
				SAFreeLibrary(m_hDLL_TCL);
			m_hDLL_TCL = NULL;
			if (NULL != m_hDLL_COMN)
				SAFreeLibrary(m_hDLL_COMN);
			m_hDLL_COMN = NULL;
			if (NULL != m_hDLL_INTL)
				SAFreeLibrary(m_hDLL_INTL);
			m_hDLL_INTL = NULL;
			
			throw;
		}
	}

	if (!m_context)
		InitEnv(pOptions);
}

/*virtual */
void sybAPI::UnInitializeClient(const SAPI* pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_context)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hDLL_CT && m_hDLL_CT != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hDLL_CT);
		if (m_hDLL_CS == m_hDLL_CT)
			m_hDLL_CS = NULL;
		m_hDLL_CT = NULL;
	}
	if (m_hDLL_CS && m_hDLL_CS != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hDLL_CS);
		m_hDLL_CS = NULL;
	}

	if (NULL != m_hDLL_TCL)
		SAFreeLibrary(m_hDLL_TCL);
	m_hDLL_TCL = NULL;
	if (NULL != m_hDLL_COMN)
		SAFreeLibrary(m_hDLL_COMN);
	m_hDLL_COMN = NULL;
	if (NULL != m_hDLL_INTL)
		SAFreeLibrary(m_hDLL_INTL);
	m_hDLL_INTL = NULL;
}

sybAPI::sybAPI() : m_nDLLVersionLoaded(0)
{
	m_nLongDataMax = 1024;

	m_hDLL_CT = NULL;
	m_hDLL_CS = NULL;
	m_hDLL_TCL = NULL;
	m_hDLL_COMN = NULL;
	m_hDLL_INTL = NULL;

	m_context = NULL;
	m_locale = NULL;

	ResetAPI();
}

/*virtual */
int sybAPI::GetClientVersion() const
{
	if (!m_context)
		return m_nDLLVersionLoaded;

	char szVer[1024];
	Check(this->ct_config(m_context, CS_GET, CS_VER_STRING,
		szVer, 1024, NULL));

	return SAExtractVersionFromString(szVer);
}

void sybAPI::InitEnv(const SAOptions* pOptions)
{
	assert(m_context == NULL);

	// allocate context
	CS_CONTEXT* context = NULL;

	try
	{
		CS_INT nClientLibraryVersion = GetClientLibraryVersion(pOptions);

		// version is initialized here only to prevent compiler's warning
		CS_INT version = CS_VERSION_110;
		CS_RETCODE rc = CS_FAIL;

#ifdef CS_VERSION_160
		// try 16.0 behavior
		if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_160)
		{
			version = CS_VERSION_160;
			rc = this->cs_ctx_alloc(version, &context);
		}
#endif

#ifdef CS_VERSION_157
		if (rc == CS_FAIL) // 15.7 behavior not supported?
		{

			// try 15.7 behavior
			if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_157)
			{
				version = CS_VERSION_157;
				rc = this->cs_ctx_alloc(version, &context);
			}
#endif

#ifdef CS_VERSION_155
			if (rc == CS_FAIL) // 15.7 behavior not supported?
			{
				// try 15.5 behavior
				if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_155)
				{
					version = CS_VERSION_155;
					rc = this->cs_ctx_alloc(version, &context);
				}
#endif

#ifdef CS_VERSION_150
				if (rc == CS_FAIL)       // 15.5 behavior not supported?
				{
					// try 15.0 behavior
					if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_150)
					{
						version = CS_VERSION_150;
						rc = this->cs_ctx_alloc(version, &context);
					}
#endif
#ifdef CS_VERSION_125
					if (rc == CS_FAIL)       // 15.0 behavior not supported?
					{
						// try 12.5 behavior
						if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_125)
						{
							version = CS_VERSION_125;
							rc = this->cs_ctx_alloc(version, &context);
						}
#endif
						if (rc == CS_FAIL)	// 12.5 behavior not supported?
						{
							// try 11.0 behavior
							if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_110)
							{
								version = CS_VERSION_110;
								rc = this->cs_ctx_alloc(version, &context);
							}
							if (rc == CS_FAIL)	// 11.0 behavior not supported?
							{
								// try 10.0 behavior
								if (!nClientLibraryVersion || nClientLibraryVersion == CS_VERSION_100)
								{
									version = CS_VERSION_100;
									rc = this->cs_ctx_alloc(version, &context);
								}
							}
						}
#ifdef CS_VERSION_125
					}
#endif
#ifdef CS_VERSION_150
				}
#endif
#ifdef CS_VERSION_155
			}
#endif
#ifdef CS_VERSION_157
		}
#endif
		if (rc == CS_MEM_ERROR)
			throw SAException(SA_Library_Error, -1, -1, _TSA("cs_ctx_alloc -> CS_MEM_ERROR"));
		if (rc == CS_FAIL)
			throw SAException(SA_Library_Error, -1, -1, _TSA("cs_ctx_alloc -> CS_FAIL"));
		assert(rc == CS_SUCCEED);

		rc = this->ct_init(context, version);
		if (rc == CS_MEM_ERROR)
			throw SAException(SA_Library_Error, -1, -1, _TSA("ct_init -> CS_MEM_ERROR"));
		if (rc == CS_FAIL)
			throw SAException(SA_Library_Error, -1, -1, _TSA("ct_init -> CS_FAIL"));
		assert(rc == CS_SUCCEED);

		SASybErrInfo* pSybErrInfo = &errorInfo;
		this->cs_config(
			context,
			CS_SET,
			CS_USERDATA,
			&pSybErrInfo,
			(CS_INT)sizeof(SASybErrInfo*),
			NULL);

		// set context level callbacks
		this->ct_callback(
			context, NULL, CS_SET, CS_CLIENTMSG_CB,
			(CS_VOID*)DefaultClientMsg_cb);
		this->ct_callback(
			context, NULL, CS_SET, CS_SERVERMSG_CB,
			(CS_VOID*)DefaultServerMsg_cb);

		m_context = context;
	}
	catch (SAException&)
	{
		// clean up
		if (context)
		{
			CS_RETCODE retcode = this->ct_exit(context, CS_UNUSED);
			assert(retcode == CS_SUCCEED);
			if (retcode != CS_SUCCEED)
				this->ct_exit(context, CS_FORCE_EXIT);

			this->cs_ctx_drop(context);
		}

		throw;
	}

	assert(m_context != NULL);

#ifdef SA_UNICODE_WITH_UTF8
	Check(this->cs_loc_alloc(m_context, &m_locale));
#endif
	SAString sOption = pOptions->Option(_TSA("CS_LOCALE"));
	if (sOption.IsEmpty())
		sOption = pOptions->Option(_TSA("CS_LC_ALL"));
	if (!sOption.IsEmpty())
	{
		if (NULL == m_locale)
			Check(this->cs_loc_alloc(m_context, &m_locale));
		Check(this->cs_locale(m_context, CS_SET, m_locale, CS_LC_ALL,
			(CS_CHAR*)sOption.GetMultiByteChars(), CS_NULLTERM, NULL));
	}
#ifdef SA_UNICODE_WITH_UTF8
	Check(this->cs_locale(m_context, CS_SET, m_locale,
		CS_SYB_CHARSET, (CS_CHAR*)"utf8", CS_NULLTERM, NULL));
#else
	sOption = pOptions->Option(_TSA("CS_SYB_CHARSET"));
	if (!sOption.IsEmpty())
	{
		if (NULL == m_locale)
			Check(this->cs_loc_alloc(m_context, &m_locale));
		Check(this->cs_locale(m_context, CS_SET, m_locale,
			CS_SYB_CHARSET, (CS_CHAR*)sOption.GetMultiByteChars(), CS_NULLTERM, NULL));
	}
#endif
}

void sybAPI::UnInitEnv()
{
	assert(m_context != NULL);

	Check(this->ct_exit(m_context, CS_UNUSED));

	if (m_locale)
		this->cs_loc_drop(m_context, m_locale);
	m_locale = NULL;

	this->cs_ctx_drop(m_context);
	m_context = NULL;

}

CS_RETCODE sybAPI::Check(CS_RETCODE rcd) const
{
	// get (allocated) user data where to return error info
	SASybErrInfo* pSybErrInfo = getSybErrInfo(this, m_context, NULL);
	if (!pSybErrInfo)
		return rcd;

	SACriticalSectionScope cs(pSybErrInfo);

	// save
	CS_MSGNUM msgnumber = pSybErrInfo->msgnumber;
	pSybErrInfo->msgnumber = 0;

	if (msgnumber)
	{
		SAString sMsg;
#ifdef SA_UNICODE_WITH_UTF8
		sMsg.SetUTF8Chars(pSybErrInfo->msgstring);
#else
		sMsg = SAString(pSybErrInfo->msgstring);
#endif

		throw SAException(SA_DBMS_API_Error, msgnumber, pSybErrInfo->line, sMsg);
	}

	return rcd;
}

CS_INT sybAPI::GetClientLibraryVersion(const SAOptions* pOptions)
{
	SAString sCS_VERSION = pOptions->Option(_TSA("CS_VERSION"));
#ifdef CS_VERSION_160
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_160")) == 0)
		return CS_VERSION_160;
#endif
#ifdef CS_VERSION_157
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_157")) == 0)
		return CS_VERSION_157;
#endif
#ifdef CS_VERSION_155
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_155")) == 0)
		return CS_VERSION_155;
#endif
#ifdef CS_VERSION_150
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_150")) == 0)
		return CS_VERSION_150;
#endif
#ifdef CS_VERSION_125
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_125")) == 0)
		return CS_VERSION_125;
#endif
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_110")) == 0)
		return CS_VERSION_110;
	if (sCS_VERSION.CompareNoCase(_TSA("CS_VERSION_100")) == 0)
		return CS_VERSION_100;

	CS_INT version = 0;

	if (sCS_VERSION.CompareNoCase(_TSA("Detect")) == 0)
	{
		// allocate context
		CS_CONTEXT* context = NULL;
		// should always be supported
		CS_RETCODE rc = this->cs_ctx_alloc(CS_VERSION_100, &context);
		if (rc == CS_SUCCEED)
		{
			rc = this->ct_init(context, CS_VERSION_100);
			if (rc == CS_SUCCEED)
			{
				char sVer[1024];
				rc = this->ct_config(
					context,
					CS_GET, CS_VER_STRING,
					sVer, 1024,
					NULL);
				if (rc == CS_SUCCEED)
				{
					long nVersion = SAExtractVersionFromString(sVer);
#ifdef CS_VERSION_160
					if (nVersion >= 0x00100000)
						version = CS_VERSION_160;
					else
#endif
#ifdef CS_VERSION_157
						if (nVersion >= 0x000F0007)
							version = CS_VERSION_157;
						else
#endif
#ifdef CS_VERSION_155
							if (nVersion >= 0x000F0005)
								version = CS_VERSION_155;
							else
#endif
#ifdef CS_VERSION_150
								if (nVersion >= 0x000F0000)
									version = CS_VERSION_150;
								else
#endif
#ifdef CS_VERSION_125
									if (nVersion >= 0x000C0005)
										version = CS_VERSION_125;
									else
#endif
										if (nVersion >= 0x000B0000)
											version = CS_VERSION_110;
										else
										{
											assert(nVersion >= 0x000A0000);
											version = CS_VERSION_100;
										}
				}
			}
		}

		// clean-up
		if (context)
		{
			this->ct_exit(context, CS_UNUSED);
			this->cs_ctx_drop(context);
		}
	}

	return version;
}

CS_RETCODE sybAPI::Convert(CS_DATAFMT* srcfmt, CS_BYTE* srcdata, CS_DATAFMT* destfmt, CS_BYTE* destdata, CS_INT* outlen)
{
	assert(m_context != NULL);
	return Check(this->cs_convert(m_context, srcfmt, srcdata, destfmt, destdata, outlen));
}

SAString sybAPI::ConvertToString(CS_INT srctype, CS_BYTE* src, CS_INT srclen)
{
	SAString sConverted;
	CS_INT destlen = sa_max(1024, srclen * 2);
	CS_BYTE* dest = (CS_BYTE*)new char[destlen];

	CS_DATAFMT srcfmt, destfmt;
	memset(&srcfmt, 0, sizeof(CS_DATAFMT));
	memset(&destfmt, 0, sizeof(CS_DATAFMT));

	srcfmt.datatype = srctype;
	srcfmt.format = CS_FMT_UNUSED;
	srcfmt.maxlength = srclen;
	srcfmt.locale = NULL;
	//srcfmt.name = NULL;
	srcfmt.namelen = 0;
	srcfmt.scale = 0;
	srcfmt.precision = 0;
	srcfmt.status = 0;
	srcfmt.count = 0;
	srcfmt.usertype = 0;

	destfmt.datatype = CS_CHAR_TYPE;
	destfmt.format = CS_FMT_UNUSED;
	destfmt.maxlength = destlen;
	destfmt.locale = NULL;
	//destfmt.name = "";
	destfmt.namelen = 0;
	destfmt.scale = 0;
	destfmt.precision = 0;
	destfmt.status = 0;
	destfmt.count = 0;
	destfmt.usertype = 0;

	CS_INT resultlen = 0;
	Convert(&srcfmt, src, &destfmt, dest, &resultlen);

	sConverted = SAString((const char*)dest, resultlen);
	delete[](char*)dest;

	return sConverted;
}

void sybAPI::ResetAPI()
{
	this->ct_debug = NULL;
	this->ct_bind = NULL;
	this->ct_br_column = NULL;
	this->ct_br_table = NULL;
	this->ct_callback = NULL;
	this->ct_cancel = NULL;
	this->ct_capability = NULL;
	this->ct_compute_info = NULL;
	this->ct_close = NULL;
	this->ct_cmd_alloc = NULL;
	this->ct_cmd_drop = NULL;
	this->ct_cmd_props = NULL;
	this->ct_command = NULL;
	this->ct_con_alloc = NULL;
	this->ct_con_drop = NULL;
	this->ct_con_props = NULL;
	this->ct_connect = NULL;
	this->ct_config = NULL;
	this->ct_cursor = NULL;
	this->ct_dyndesc = NULL;
	this->ct_describe = NULL;
	this->ct_diag = NULL;
	this->ct_dynamic = NULL;
	this->ct_dynsqlda = NULL;
	this->ct_exit = NULL;
	this->ct_fetch = NULL;
	this->ct_getformat = NULL;
	this->ct_keydata = NULL;
	this->ct_init = NULL;
	this->ct_options = NULL;
	this->ct_param = NULL;
	this->ct_getloginfo = NULL;
	this->ct_setloginfo = NULL;
	this->ct_recvpassthru = NULL;
	this->ct_sendpassthru = NULL;
	this->ct_poll = NULL;
	this->ct_remote_pwd = NULL;
	this->ct_results = NULL;
	this->ct_res_info = NULL;
	this->ct_send = NULL;
	this->ct_get_data = NULL;
	this->ct_send_data = NULL;
	this->ct_data_info = NULL;
	this->ct_wakeup = NULL;
	this->ct_labels = NULL;
	this->ct_ds_lookup = NULL;
	this->ct_ds_dropobj = NULL;
	this->ct_ds_objinfo = NULL;
	this->ct_setparam = NULL;

	this->cs_calc = NULL;
	this->cs_cmp = NULL;
	this->cs_convert = NULL;
	this->cs_will_convert = NULL;
	this->cs_set_convert = NULL;
	this->cs_setnull = NULL;
	this->cs_config = NULL;
	this->cs_ctx_alloc = NULL;
	this->cs_ctx_drop = NULL;
	this->cs_ctx_global = NULL;
	this->cs_objects = NULL;
	this->cs_diag = NULL;
	this->cs_dt_crack = NULL;
	this->cs_dt_info = NULL;
	this->cs_locale = NULL;
	this->cs_loc_alloc = NULL;
	this->cs_loc_drop = NULL;
	this->cs_strbuild = NULL;
	this->cs_strcmp = NULL;
	this->cs_time = NULL;
	this->cs_manage_convert = NULL;
	this->cs_conv_mult = NULL;

	this->ct_scroll_fetch = NULL;
}

int& sybAPI::DefaultLongMaxLength()
{
	return m_nLongDataMax;
}

void sybAPI::SetMessageCallback(saSybMsgHandler_t fHandler, void* pAddInfo, SAConnection* pCon/* = NULL*/)
{
	if (NULL == pCon)
	{
		SACriticalSectionScope cs(&errorInfo);
		this->errorInfo.fMsgHandler = fHandler;
		this->errorInfo.pMsgAddInfo = pAddInfo;
	}
	else if (pCon->isConnected() && SA_Sybase_Client == pCon->Client())
	{
		sybConnectionHandles* pHCon = (sybConnectionHandles*)pCon->NativeHandles();
		SASybErrInfo* pSybErrInfo = getSybErrInfo(this, NULL, pHCon->m_connection);
		if (NULL != pSybErrInfo)
		{
			SACriticalSectionScope cs(pSybErrInfo);
			pSybErrInfo->fMsgHandler = fHandler;
			pSybErrInfo->pMsgAddInfo = pAddInfo;
		}
	}
}

void sybAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_SYBASE
	this->ct_debug = ::ct_debug;
	this->ct_bind = ::ct_bind;
	this->ct_br_column = ::ct_br_column;
	this->ct_br_table = ::ct_br_table;
	this->ct_callback = ::ct_callback;
	this->ct_cancel = ::ct_cancel;
	this->ct_capability = ::ct_capability;
	this->ct_compute_info = ::ct_compute_info;
	this->ct_close = ::ct_close;
	this->ct_cmd_alloc = ::ct_cmd_alloc;
	this->ct_cmd_drop = ::ct_cmd_drop;
	this->ct_cmd_props = ::ct_cmd_props;
	this->ct_command = ::ct_command;
	this->ct_con_alloc = ::ct_con_alloc;
	this->ct_con_drop = ::ct_con_drop;
	this->ct_con_props = ::ct_con_props;
	this->ct_connect = ::ct_connect;
	this->ct_config = ::ct_config;
	this->ct_cursor = ::ct_cursor;
	this->ct_dyndesc = ::ct_dyndesc;
	this->ct_describe = ::ct_describe;
	this->ct_diag = ::ct_diag;
	this->ct_dynamic = ::ct_dynamic;
	//this->ct_dynsqlda	= ::ct_dynsqlda;
	this->ct_exit = ::ct_exit;
	this->ct_fetch = ::ct_fetch;
	this->ct_getformat = ::ct_getformat;
	this->ct_keydata = ::ct_keydata;
	this->ct_init = ::ct_init;
	this->ct_options = ::ct_options;
	this->ct_param = ::ct_param;
	this->ct_getloginfo = ::ct_getloginfo;
	this->ct_setloginfo = ::ct_setloginfo;
	this->ct_recvpassthru = ::ct_recvpassthru;
	this->ct_sendpassthru = ::ct_sendpassthru;
	this->ct_poll = ::ct_poll;
	this->ct_remote_pwd = ::ct_remote_pwd;
	this->ct_results = ::ct_results;
	this->ct_res_info = ::ct_res_info;
	this->ct_send = ::ct_send;
	this->ct_get_data = ::ct_get_data;
	this->ct_send_data = ::ct_send_data;
	this->ct_data_info = ::ct_data_info;
	this->ct_wakeup = ::ct_wakeup;
	this->ct_labels = ::ct_labels;
	//this->ct_ds_lookup	= ::ct_ds_lookup;
	//this->ct_ds_dropobj	= ::ct_ds_dropobj;
	//this->ct_ds_objinfo	= ::ct_ds_objinfo;
	//this->ct_setparam	= ::ct_setparam;

	this->ct_scroll_fetch = ::ct_scroll_fetch;

	this->cs_calc = ::cs_calc;
	this->cs_cmp = ::cs_cmp;
	this->cs_convert = ::cs_convert;
	this->cs_will_convert = ::cs_will_convert;
	this->cs_set_convert = ::cs_set_convert;
	this->cs_setnull = ::cs_setnull;
	this->cs_config = ::cs_config;
	this->cs_ctx_alloc = ::cs_ctx_alloc;
	this->cs_ctx_drop = ::cs_ctx_drop;
	this->cs_ctx_global = ::cs_ctx_global;
	this->cs_objects = ::cs_objects;
	this->cs_diag = ::cs_diag;
	this->cs_dt_crack = ::cs_dt_crack;
	this->cs_dt_info = ::cs_dt_info;
	this->cs_locale = ::cs_locale;
	this->cs_loc_alloc = ::cs_loc_alloc;
	this->cs_loc_drop = ::cs_loc_drop;
	this->cs_strbuild = ::cs_strbuild;
	this->cs_strcmp = ::cs_strcmp;
	this->cs_time = ::cs_time;
	//this->cs_manage_convert	= ::cs_manage_convert;
	//this->cs_conv_mult	= ::cs_conv_mult;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_SYBASE
}

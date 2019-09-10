// sybAPI_linux.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <sybAPI.h>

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
static const char *g_sDLLName_INTL = "libsybintl" SHARED_OBJ_SUFFUX ".so:libsybintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libintl" SHARED_OBJ_SUFFUX ".so:libintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_COMN = "libsybcomn" SHARED_OBJ_SUFFUX ".so:libsybcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcomn" SHARED_OBJ_SUFFUX ".so:libcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_TCL = "libsybtcl" SHARED_OBJ_SUFFUX ".so:libsybtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libtcl" SHARED_OBJ_SUFFUX "so.:libtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#else
static const char *g_sDLLName_INTL = "libsybintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libintl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_COMN = "libsybcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcomn" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_TCL = "libsybtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libtcl" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif

// From ASE 15.0 - seems should be auto loaded too
/*
static const char *g_sDLLName_UNIC = "libsybunic" SHARED_OBJ_SUFFUX  SHARED_OBJ_EXT;
*/

// CT-Lib, CS-Lib
#if defined (SQLAPI_AIX)
static const char *g_sDLLName_CS = "libsybcs" SHARED_OBJ_SUFFUX ".so:libsybcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcs" SHARED_OBJ_SUFFUX ".so:libcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_CT = "libsybct" SHARED_OBJ_SUFFUX ".so:libsybct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libct" SHARED_OBJ_SUFFUX ".so:libct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#else
static const char *g_sDLLName_CS = "libsybcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libcs" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
static const char *g_sDLLName_CT = "libsybct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT ":libct" SHARED_OBJ_SUFFUX SHARED_OBJ_EXT;
#endif

/*virtual */
void sybAPI::LoadAPI()
{
	this->ct_debug	= (ct_debug_t)dlsym(m_hDLL_CT, "ct_debug");	SALibraryFuncionAssert(this->ct_debug != NULL, _TSA("ct_debug"));
	this->ct_bind	= (ct_bind_t)dlsym(m_hDLL_CT, "ct_bind");	SALibraryFuncionAssert(this->ct_bind != NULL, _TSA("ct_bind"));
	this->ct_br_column	= (ct_br_column_t)dlsym(m_hDLL_CT, "ct_br_column");	SALibraryFuncionAssert(this->ct_br_column != NULL, _TSA("ct_br_column"));
	this->ct_br_table	= (ct_br_table_t)dlsym(m_hDLL_CT, "ct_br_table");	SALibraryFuncionAssert(this->ct_br_table != NULL, _TSA("ct_br_table"));
	this->ct_callback	= (ct_callback_t)dlsym(m_hDLL_CT, "ct_callback");	SALibraryFuncionAssert(this->ct_callback != NULL, _TSA("ct_callback"));
	this->ct_cancel	= (ct_cancel_t)dlsym(m_hDLL_CT, "ct_cancel");	SALibraryFuncionAssert(this->ct_cancel != NULL, _TSA("ct_cancel"));
	this->ct_capability	= (ct_capability_t)dlsym(m_hDLL_CT, "ct_capability");	SALibraryFuncionAssert(this->ct_capability != NULL, _TSA("ct_capability"));
	this->ct_compute_info	= (ct_compute_info_t)dlsym(m_hDLL_CT, "ct_compute_info");	SALibraryFuncionAssert(this->ct_compute_info != NULL, _TSA("ct_compute_info"));
	this->ct_close	= (ct_close_t)dlsym(m_hDLL_CT, "ct_close");	SALibraryFuncionAssert(this->ct_close != NULL, _TSA("ct_close"));
	this->ct_cmd_alloc	= (ct_cmd_alloc_t)dlsym(m_hDLL_CT, "ct_cmd_alloc");	SALibraryFuncionAssert(this->ct_cmd_alloc != NULL, _TSA("ct_cmd_alloc"));
	this->ct_cmd_drop	= (ct_cmd_drop_t)dlsym(m_hDLL_CT, "ct_cmd_drop");	SALibraryFuncionAssert(this->ct_cmd_drop != NULL, _TSA("ct_cmd_drop"));
	this->ct_cmd_props	= (ct_cmd_props_t)dlsym(m_hDLL_CT, "ct_cmd_props");	SALibraryFuncionAssert(this->ct_cmd_props != NULL, _TSA("ct_cmd_props"));
	this->ct_command	= (ct_command_t)dlsym(m_hDLL_CT, "ct_command");	SALibraryFuncionAssert(this->ct_command != NULL, _TSA("ct_command"));
	this->ct_con_alloc	= (ct_con_alloc_t)dlsym(m_hDLL_CT, "ct_con_alloc");	SALibraryFuncionAssert(this->ct_con_alloc != NULL, _TSA("ct_con_alloc"));
	this->ct_con_drop	= (ct_con_drop_t)dlsym(m_hDLL_CT, "ct_con_drop");	SALibraryFuncionAssert(this->ct_con_drop != NULL, _TSA("ct_con_drop"));
	this->ct_con_props	= (ct_con_props_t)dlsym(m_hDLL_CT, "ct_con_props");	SALibraryFuncionAssert(this->ct_con_props != NULL, _TSA("ct_con_props"));
	this->ct_connect	= (ct_connect_t)dlsym(m_hDLL_CT, "ct_connect");	SALibraryFuncionAssert(this->ct_connect != NULL, _TSA("ct_connect"));
	this->ct_config	= (ct_config_t)dlsym(m_hDLL_CT, "ct_config");	SALibraryFuncionAssert(this->ct_config != NULL, _TSA("ct_config"));
	this->ct_cursor	= (ct_cursor_t)dlsym(m_hDLL_CT, "ct_cursor");	SALibraryFuncionAssert(this->ct_cursor != NULL, _TSA("ct_cursor"));
	this->ct_dyndesc	= (ct_dyndesc_t)dlsym(m_hDLL_CT, "ct_dyndesc");	SALibraryFuncionAssert(this->ct_dyndesc != NULL, _TSA("ct_dyndesc"));
	this->ct_describe	= (ct_describe_t)dlsym(m_hDLL_CT, "ct_describe");	SALibraryFuncionAssert(this->ct_describe != NULL, _TSA("ct_describe"));
	this->ct_diag	= (ct_diag_t)dlsym(m_hDLL_CT, "ct_diag");	SALibraryFuncionAssert(this->ct_diag != NULL, _TSA("ct_diag"));
	this->ct_dynamic	= (ct_dynamic_t)dlsym(m_hDLL_CT, "ct_dynamic");	SALibraryFuncionAssert(this->ct_dynamic != NULL, _TSA("ct_dynamic"));
	this->ct_dynsqlda	= (ct_dynsqlda_t)dlsym(m_hDLL_CT, "ct_dynsqlda"); // SALibraryFuncionAssert(this->ct_dynsqlda != NULL, _TSA("ct_dynsqlda"));
	this->ct_exit	= (ct_exit_t)dlsym(m_hDLL_CT, "ct_exit");	SALibraryFuncionAssert(this->ct_exit != NULL, _TSA("ct_exit"));
	this->ct_fetch	= (ct_fetch_t)dlsym(m_hDLL_CT, "ct_fetch");	SALibraryFuncionAssert(this->ct_fetch != NULL, _TSA("ct_fetch"));
	this->ct_getformat	= (ct_getformat_t)dlsym(m_hDLL_CT, "ct_getformat");	SALibraryFuncionAssert(this->ct_getformat != NULL, _TSA("ct_getformat"));
	this->ct_keydata	= (ct_keydata_t)dlsym(m_hDLL_CT, "ct_keydata");	SALibraryFuncionAssert(this->ct_keydata != NULL, _TSA("ct_keydata"));
	this->ct_init	= (ct_init_t)dlsym(m_hDLL_CT, "ct_init");	SALibraryFuncionAssert(this->ct_init != NULL, _TSA("ct_init"));
	this->ct_options	= (ct_options_t)dlsym(m_hDLL_CT, "ct_options");	SALibraryFuncionAssert(this->ct_options != NULL, _TSA("ct_options"));
	this->ct_param	= (syb_ct_param_t)dlsym(m_hDLL_CT, "ct_param");	SALibraryFuncionAssert(this->ct_param != NULL, _TSA("ct_param"));
	this->ct_getloginfo	= (ct_getloginfo_t)dlsym(m_hDLL_CT, "ct_getloginfo");	SALibraryFuncionAssert(this->ct_getloginfo != NULL, _TSA("ct_getloginfo"));
	this->ct_setloginfo	= (ct_setloginfo_t)dlsym(m_hDLL_CT, "ct_setloginfo");	SALibraryFuncionAssert(this->ct_setloginfo != NULL, _TSA("ct_setloginfo"));
	this->ct_recvpassthru	= (ct_recvpassthru_t)dlsym(m_hDLL_CT, "ct_recvpassthru");	SALibraryFuncionAssert(this->ct_recvpassthru != NULL, _TSA("ct_recvpassthru"));
	this->ct_sendpassthru	= (ct_sendpassthru_t)dlsym(m_hDLL_CT, "ct_sendpassthru");	SALibraryFuncionAssert(this->ct_sendpassthru != NULL, _TSA("ct_sendpassthru"));
	this->ct_poll	= (ct_poll_t)dlsym(m_hDLL_CT, "ct_poll");	SALibraryFuncionAssert(this->ct_poll != NULL, _TSA("ct_poll"));
	this->ct_remote_pwd	= (ct_remote_pwd_t)dlsym(m_hDLL_CT, "ct_remote_pwd");	SALibraryFuncionAssert(this->ct_remote_pwd != NULL, _TSA("ct_remote_pwd"));
	this->ct_results	= (ct_results_t)dlsym(m_hDLL_CT, "ct_results");	SALibraryFuncionAssert(this->ct_results != NULL, _TSA("ct_results"));
	this->ct_res_info	= (ct_res_info_t)dlsym(m_hDLL_CT, "ct_res_info");	SALibraryFuncionAssert(this->ct_res_info != NULL, _TSA("ct_res_info"));
	this->ct_send	= (ct_send_t)dlsym(m_hDLL_CT, "ct_send");	SALibraryFuncionAssert(this->ct_send != NULL, _TSA("ct_send"));
	this->ct_get_data	= (ct_get_data_t)dlsym(m_hDLL_CT, "ct_get_data");	SALibraryFuncionAssert(this->ct_get_data != NULL, _TSA("ct_get_data"));
	this->ct_send_data	= (ct_send_data_t)dlsym(m_hDLL_CT, "ct_send_data");	SALibraryFuncionAssert(this->ct_send_data != NULL, _TSA("ct_send_data"));
	this->ct_data_info	= (ct_data_info_t)dlsym(m_hDLL_CT, "ct_data_info");	SALibraryFuncionAssert(this->ct_data_info != NULL, _TSA("ct_data_info"));
	this->ct_wakeup	= (ct_wakeup_t)dlsym(m_hDLL_CT, "ct_wakeup");	SALibraryFuncionAssert(this->ct_wakeup != NULL, _TSA("ct_wakeup"));
	this->ct_labels	= (ct_labels_t)dlsym(m_hDLL_CT, "ct_labels");	SALibraryFuncionAssert(this->ct_labels != NULL, _TSA("ct_labels"));
	this->ct_ds_lookup	= (ct_ds_lookup_t)dlsym(m_hDLL_CT, "ct_ds_lookup");	// SALibraryFuncionAssert(this->ct_ds_lookup != NULL, _TSA("ct_ds_lookup"));
	this->ct_ds_dropobj	= (ct_ds_dropobj_t)dlsym(m_hDLL_CT, "ct_ds_dropobj");	// SALibraryFuncionAssert(this->ct_ds_dropobj != NULL, _TSA("ct_ds_dropobj"));
	this->ct_ds_objinfo	= (ct_ds_objinfo_t)dlsym(m_hDLL_CT, "ct_ds_objinfo");	// SALibraryFuncionAssert(this->ct_ds_objinfo != NULL, _TSA("ct_ds_objinfo"));
	this->ct_setparam	= (ct_setparam_t)dlsym(m_hDLL_CT, "ct_setparam");	// SALibraryFuncionAssert(this->ct_setparam != NULL, _TSA("ct_setparam"));

	this->ct_scroll_fetch = (ct_scroll_fetch_t)dlsym(m_hDLL_CT, "ct_scroll_fetch");

	this->cs_calc	= (cs_calc_t)dlsym(m_hDLL_CS, "cs_calc");	SALibraryFuncionAssert(this->cs_calc != NULL, _TSA("cs_calc"));
	this->cs_cmp	= (cs_cmp_t)dlsym(m_hDLL_CS, "cs_cmp");	SALibraryFuncionAssert(this->cs_cmp != NULL, _TSA("cs_cmp"));
	this->cs_convert	= (cs_convert_t)dlsym(m_hDLL_CS, "cs_convert");	SALibraryFuncionAssert(this->cs_convert != NULL, _TSA("cs_convert"));
	this->cs_will_convert	= (cs_will_convert_t)dlsym(m_hDLL_CS, "cs_will_convert");	SALibraryFuncionAssert(this->cs_will_convert != NULL, _TSA("cs_will_convert"));
	this->cs_set_convert	= (cs_set_convert_t)dlsym(m_hDLL_CS, "cs_set_convert");	SALibraryFuncionAssert(this->cs_set_convert != NULL, _TSA("cs_set_convert"));
	this->cs_setnull	= (cs_setnull_t)dlsym(m_hDLL_CS, "cs_setnull");	SALibraryFuncionAssert(this->cs_setnull != NULL, _TSA("cs_setnull"));
	this->cs_config	= (cs_config_t)dlsym(m_hDLL_CS, "cs_config");	SALibraryFuncionAssert(this->cs_config != NULL, _TSA("cs_config"));
	this->cs_ctx_alloc	= (cs_ctx_alloc_t)dlsym(m_hDLL_CS, "cs_ctx_alloc");	SALibraryFuncionAssert(this->cs_ctx_alloc != NULL, _TSA("cs_ctx_alloc"));
	this->cs_ctx_drop	= (cs_ctx_drop_t)dlsym(m_hDLL_CS, "cs_ctx_drop");	SALibraryFuncionAssert(this->cs_ctx_drop != NULL, _TSA("cs_ctx_drop"));
	this->cs_ctx_global	= (cs_ctx_global_t)dlsym(m_hDLL_CS, "cs_ctx_global");	SALibraryFuncionAssert(this->cs_ctx_global != NULL, _TSA("cs_ctx_global"));
	this->cs_objects	= (cs_objects_t)dlsym(m_hDLL_CS, "cs_objects");	SALibraryFuncionAssert(this->cs_objects != NULL, _TSA("cs_objects"));
	this->cs_diag	= (cs_diag_t)dlsym(m_hDLL_CS, "cs_diag");	SALibraryFuncionAssert(this->cs_diag != NULL, _TSA("cs_diag"));
	this->cs_dt_crack	= (cs_dt_crack_t)dlsym(m_hDLL_CS, "cs_dt_crack");	SALibraryFuncionAssert(this->cs_dt_crack != NULL, _TSA("cs_dt_crack"));
	this->cs_dt_info	= (cs_dt_info_t)dlsym(m_hDLL_CS, "cs_dt_info");	SALibraryFuncionAssert(this->cs_dt_info != NULL, _TSA("cs_dt_info"));
	this->cs_locale	= (cs_locale_t)dlsym(m_hDLL_CS, "cs_locale");	SALibraryFuncionAssert(this->cs_locale != NULL, _TSA("cs_locale"));
	this->cs_loc_alloc	= (cs_loc_alloc_t)dlsym(m_hDLL_CS, "cs_loc_alloc");	SALibraryFuncionAssert(this->cs_loc_alloc != NULL, _TSA("cs_loc_alloc"));
	this->cs_loc_drop	= (cs_loc_drop_t)dlsym(m_hDLL_CS, "cs_loc_drop");	SALibraryFuncionAssert(this->cs_loc_drop != NULL, _TSA("cs_loc_drop"));
	this->cs_strbuild	= (cs_strbuild_t)dlsym(m_hDLL_CS, "cs_strbuild");	SALibraryFuncionAssert(this->cs_strbuild != NULL, _TSA("cs_strbuild"));
	this->cs_strcmp	= (cs_strcmp_t)dlsym(m_hDLL_CS, "cs_strcmp");	SALibraryFuncionAssert(this->cs_strcmp != NULL, _TSA("cs_strcmp"));
	this->cs_time	= (cs_time_t)dlsym(m_hDLL_CS, "cs_time");	SALibraryFuncionAssert(this->cs_time != NULL, _TSA("cs_time"));
	this->cs_manage_convert	= (cs_manage_convert_t)dlsym(m_hDLL_CS, "cs_manage_convert");	// SALibraryFuncionAssert(this->cs_manage_convert != NULL, _TSA("cs_manage_convert"));
	this->cs_conv_mult	= (cs_conv_mult_t)dlsym(m_hDLL_CS, "cs_conv_mult");	// SALibraryFuncionAssert(this->cs_conv_mult != NULL, _TSA("cs_conv_mult"));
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

				sLibsList = pOptions->Option(_TSA("SYBCS.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_CS;
				m_hDLL_CS = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_CS)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				sLibsList = pOptions->Option(_TSA("SYBCT.LIBS"));
				if (sLibsList.IsEmpty())
					sLibsList = g_sDLLName_CT;
				m_hDLL_CT = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY | RTLD_GLOBAL);
				if (NULL == m_hDLL_CT)
					throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

				LoadAPI();
			}
		}
		catch (SAException &)	// clean up on error
		{
			if (NULL != m_hDLL_CT)
				::dlclose(m_hDLL_CT);
			m_hDLL_CT = NULL;
			if (NULL != m_hDLL_CS)
				::dlclose(m_hDLL_CS);
			m_hDLL_CS = NULL;
			if (NULL != m_hDLL_TCL)
				::dlclose(m_hDLL_TCL);
			m_hDLL_TCL = NULL;
			if (NULL != m_hDLL_COMN)
				::dlclose(m_hDLL_COMN);
			m_hDLL_COMN = NULL;
			if (NULL != m_hDLL_INTL)
				::dlclose(m_hDLL_INTL);
			m_hDLL_INTL = NULL;

			throw;
		}
	}

	if (!m_context)
		InitEnv(pOptions);
}

/*virtual */
void sybAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (m_context)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hDLL_CT && m_hDLL_CT != SQLAPI_STATIC_LIB_HANDLE)
	{
		::dlclose(m_hDLL_CT);
		if (m_hDLL_CS == m_hDLL_CT)
			m_hDLL_CS = NULL;
		m_hDLL_CT = NULL;
	}
	if (m_hDLL_CS && m_hDLL_CS != SQLAPI_STATIC_LIB_HANDLE)
	{
		::dlclose(m_hDLL_CS);
		m_hDLL_CS = NULL;
	}

	if (NULL != m_hDLL_TCL)
		::dlclose(m_hDLL_TCL);
	m_hDLL_TCL = NULL;
	if (NULL != m_hDLL_COMN)
		::dlclose(m_hDLL_COMN);
	m_hDLL_COMN = NULL;
	if (NULL != m_hDLL_INTL)
		::dlclose(m_hDLL_INTL);
	m_hDLL_INTL = NULL;
}


// sbAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <sbAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar* g_sSBDLLNames = _TSA("sqlwntm.dll");
#else
static const char* g_sSBDLLNames = "libsqlbapl" SHARED_OBJ_EXT;
#endif

//////////////////////////////////////////////////////////////////////
// sb6ConnectionHandles Class
//////////////////////////////////////////////////////////////////////

sb6ConnectionHandles::sb6ConnectionHandles()
{
}

//////////////////////////////////////////////////////////////////////
// sb7ConnectionHandles Class
//////////////////////////////////////////////////////////////////////

sb7ConnectionHandles::sb7ConnectionHandles()
{
}

//////////////////////////////////////////////////////////////////////
// sbCommandHandles Class
//////////////////////////////////////////////////////////////////////

sbCommandHandles::sbCommandHandles() : m_cur(0)
{
}

//////////////////////////////////////////////////////////////////////
// sbAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void sbAPI::LoadAPI()
{
	//	this->sqlarf	= (sqlarf_t)SALoadLibraryFunction(m_hLibrary, "sqlarf");	SALibraryFunctionAssert(this->sqlarf != NULL, _TSA("sqlarf"));
	this->sqlbbr = (sqlbbr_t)SALoadLibraryFunction(m_hLibrary, "sqlbbr");	SALibraryFunctionAssert(this->sqlbbr != NULL, _TSA("sqlbbr"));
	this->sqlbdb = (sqlbdb_t)SALoadLibraryFunction(m_hLibrary, "sqlbdb");	SALibraryFunctionAssert(this->sqlbdb != NULL, _TSA("sqlbdb"));
	this->sqlbef = (sqlbef_t)SALoadLibraryFunction(m_hLibrary, "sqlbef");	SALibraryFunctionAssert(this->sqlbef != NULL, _TSA("sqlbef"));
	this->sqlber = (sqlber_t)SALoadLibraryFunction(m_hLibrary, "sqlber");	SALibraryFunctionAssert(this->sqlber != NULL, _TSA("sqlber"));
	this->sqlbkp = (sqlbkp_t)SALoadLibraryFunction(m_hLibrary, "sqlbkp");	SALibraryFunctionAssert(this->sqlbkp != NULL, _TSA("sqlbkp"));
	this->sqlbld = (sqlbld_t)SALoadLibraryFunction(m_hLibrary, "sqlbld");	SALibraryFunctionAssert(this->sqlbld != NULL, _TSA("sqlbld"));
	this->sqlblf = (sqlblf_t)SALoadLibraryFunction(m_hLibrary, "sqlblf");	SALibraryFunctionAssert(this->sqlblf != NULL, _TSA("sqlblf"));
	this->sqlblk = (sqlblk_t)SALoadLibraryFunction(m_hLibrary, "sqlblk");	SALibraryFunctionAssert(this->sqlblk != NULL, _TSA("sqlblk"));
	this->sqlbln = (sqlbln_t)SALoadLibraryFunction(m_hLibrary, "sqlbln");	SALibraryFunctionAssert(this->sqlbln != NULL, _TSA("sqlbln"));
	this->sqlbna = (sqlbna_t)SALoadLibraryFunction(m_hLibrary, "sqlbna");	SALibraryFunctionAssert(this->sqlbna != NULL, _TSA("sqlbna"));
	this->sqlbnd = (sqlbnd_t)SALoadLibraryFunction(m_hLibrary, "sqlbnd");	SALibraryFunctionAssert(this->sqlbnd != NULL, _TSA("sqlbnd"));
	this->sqlbnn = (sqlbnn_t)SALoadLibraryFunction(m_hLibrary, "sqlbnn");	SALibraryFunctionAssert(this->sqlbnn != NULL, _TSA("sqlbnn"));
	this->sqlbnu = (sqlbnu_t)SALoadLibraryFunction(m_hLibrary, "sqlbnu");	SALibraryFunctionAssert(this->sqlbnu != NULL, _TSA("sqlbnu"));
	this->sqlbss = (sqlbss_t)SALoadLibraryFunction(m_hLibrary, "sqlbss");	SALibraryFunctionAssert(this->sqlbss != NULL, _TSA("sqlbss"));
	this->sqlcan = (sqlcan_t)SALoadLibraryFunction(m_hLibrary, "sqlcan");	SALibraryFunctionAssert(this->sqlcan != NULL, _TSA("sqlcan"));
	this->sqlcbv = (sqlcbv_t)SALoadLibraryFunction(m_hLibrary, "sqlcbv");	SALibraryFunctionAssert(this->sqlcbv != NULL, _TSA("sqlcbv"));
	this->sqlcdr = (sqlcdr_t)SALoadLibraryFunction(m_hLibrary, "sqlcdr");	SALibraryFunctionAssert(this->sqlcdr != NULL, _TSA("sqlcdr"));
	this->sqlcex = (sqlcex_t)SALoadLibraryFunction(m_hLibrary, "sqlcex");	SALibraryFunctionAssert(this->sqlcex != NULL, _TSA("sqlcex"));
	this->sqlclf = (sqlclf_t)SALoadLibraryFunction(m_hLibrary, "sqlclf");	SALibraryFunctionAssert(this->sqlclf != NULL, _TSA("sqlclf"));
	this->sqlcmt = (sqlcmt_t)SALoadLibraryFunction(m_hLibrary, "sqlcmt");	SALibraryFunctionAssert(this->sqlcmt != NULL, _TSA("sqlcmt"));
	this->sqlcnc = (sqlcnc_t)SALoadLibraryFunction(m_hLibrary, "sqlcnc");	SALibraryFunctionAssert(this->sqlcnc != NULL, _TSA("sqlcnc"));
	this->sqlcnr = (sqlcnr_t)SALoadLibraryFunction(m_hLibrary, "sqlcnr");	SALibraryFunctionAssert(this->sqlcnr != NULL, _TSA("sqlcnr"));
	this->sqlcom = (sqlcom_t)SALoadLibraryFunction(m_hLibrary, "sqlcom");	SALibraryFunctionAssert(this->sqlcom != NULL, _TSA("sqlcom"));
	this->sqlcon = (sqlcon_t)SALoadLibraryFunction(m_hLibrary, "sqlcon");	SALibraryFunctionAssert(this->sqlcon != NULL, _TSA("sqlcon"));
	this->sqlcpy = (sqlcpy_t)SALoadLibraryFunction(m_hLibrary, "sqlcpy");	SALibraryFunctionAssert(this->sqlcpy != NULL, _TSA("sqlcpy"));
	this->sqlcre = (sqlcre_t)SALoadLibraryFunction(m_hLibrary, "sqlcre");	SALibraryFunctionAssert(this->sqlcre != NULL, _TSA("sqlcre"));
	this->sqlcrf = (sqlcrf_t)SALoadLibraryFunction(m_hLibrary, "sqlcrf");	SALibraryFunctionAssert(this->sqlcrf != NULL, _TSA("sqlcrf"));
	this->sqlcrs = (sqlcrs_t)SALoadLibraryFunction(m_hLibrary, "sqlcrs");	SALibraryFunctionAssert(this->sqlcrs != NULL, _TSA("sqlcrs"));
	this->sqlcsv = (sqlcsv_t)SALoadLibraryFunction(m_hLibrary, "sqlcsv");	SALibraryFunctionAssert(this->sqlcsv != NULL, _TSA("sqlcsv"));
	this->sqlcty = (sqlcty_t)SALoadLibraryFunction(m_hLibrary, "sqlcty");	SALibraryFunctionAssert(this->sqlcty != NULL, _TSA("sqlcty"));
	this->sqldbn = (sqldbn_t)SALoadLibraryFunction(m_hLibrary, "sqldbn");	SALibraryFunctionAssert(this->sqldbn != NULL, _TSA("sqldbn"));
	this->sqlded = (sqlded_t)SALoadLibraryFunction(m_hLibrary, "sqlded");	SALibraryFunctionAssert(this->sqlded != NULL, _TSA("sqlded"));
	this->sqldel = (sqldel_t)SALoadLibraryFunction(m_hLibrary, "sqldel");	SALibraryFunctionAssert(this->sqldel != NULL, _TSA("sqldel"));
	this->sqldes = (sqldes_t)SALoadLibraryFunction(m_hLibrary, "sqldes");	SALibraryFunctionAssert(this->sqldes != NULL, _TSA("sqldes"));
	this->sqldid = (sqldid_t)SALoadLibraryFunction(m_hLibrary, "sqldid");	SALibraryFunctionAssert(this->sqldid != NULL, _TSA("sqldid"));
	this->sqldii = (sqldii_t)SALoadLibraryFunction(m_hLibrary, "sqldii");	SALibraryFunctionAssert(this->sqldii != NULL, _TSA("sqldii"));
	this->sqldin = (sqldin_t)SALoadLibraryFunction(m_hLibrary, "sqldin");	SALibraryFunctionAssert(this->sqldin != NULL, _TSA("sqldin"));
	this->sqldir = (sqldir_t)SALoadLibraryFunction(m_hLibrary, "sqldir");	SALibraryFunctionAssert(this->sqldir != NULL, _TSA("sqldir"));
	this->sqldis = (sqldis_t)SALoadLibraryFunction(m_hLibrary, "sqldis");	SALibraryFunctionAssert(this->sqldis != NULL, _TSA("sqldis"));
	this->sqldon = (sqldon_t)SALoadLibraryFunction(m_hLibrary, "sqldon");	SALibraryFunctionAssert(this->sqldon != NULL, _TSA("sqldon"));
	this->sqldox = (sqldox_t)SALoadLibraryFunction(m_hLibrary, "sqldox");	SALibraryFunctionAssert(this->sqldox != NULL, _TSA("sqldox"));
	this->sqldrc = (sqldrc_t)SALoadLibraryFunction(m_hLibrary, "sqldrc");	SALibraryFunctionAssert(this->sqldrc != NULL, _TSA("sqldrc"));
	this->sqldro = (sqldro_t)SALoadLibraryFunction(m_hLibrary, "sqldro");	SALibraryFunctionAssert(this->sqldro != NULL, _TSA("sqldro"));
	this->sqldrr = (sqldrr_t)SALoadLibraryFunction(m_hLibrary, "sqldrr");	SALibraryFunctionAssert(this->sqldrr != NULL, _TSA("sqldrr"));
	this->sqldrs = (sqldrs_t)SALoadLibraryFunction(m_hLibrary, "sqldrs");	SALibraryFunctionAssert(this->sqldrs != NULL, _TSA("sqldrs"));
	this->sqldsc = (sqldsc_t)SALoadLibraryFunction(m_hLibrary, "sqldsc");	SALibraryFunctionAssert(this->sqldsc != NULL, _TSA("sqldsc"));
	this->sqldst = (sqldst_t)SALoadLibraryFunction(m_hLibrary, "sqldst");	SALibraryFunctionAssert(this->sqldst != NULL, _TSA("sqldst"));
	this->sqldsv = (sqldsv_t)SALoadLibraryFunction(m_hLibrary, "sqldsv");	SALibraryFunctionAssert(this->sqldsv != NULL, _TSA("sqldsv"));
	this->sqlebk = (sqlebk_t)SALoadLibraryFunction(m_hLibrary, "sqlebk");	SALibraryFunctionAssert(this->sqlebk != NULL, _TSA("sqlebk"));
	this->sqlefb = (sqlefb_t)SALoadLibraryFunction(m_hLibrary, "sqlefb");	SALibraryFunctionAssert(this->sqlefb != NULL, _TSA("sqlefb"));
	this->sqlelo = (sqlelo_t)SALoadLibraryFunction(m_hLibrary, "sqlelo");	SALibraryFunctionAssert(this->sqlelo != NULL, _TSA("sqlelo"));
	this->sqlenr = (sqlenr_t)SALoadLibraryFunction(m_hLibrary, "sqlenr");	SALibraryFunctionAssert(this->sqlenr != NULL, _TSA("sqlenr"));
	this->sqlepo = (sqlepo_t)SALoadLibraryFunction(m_hLibrary, "sqlepo");	SALibraryFunctionAssert(this->sqlepo != NULL, _TSA("sqlepo"));
	this->sqlerf = (sqlerf_t)SALoadLibraryFunction(m_hLibrary, "sqlerf");	SALibraryFunctionAssert(this->sqlerf != NULL, _TSA("sqlerf"));
	this->sqlerr = (sqlerr_t)SALoadLibraryFunction(m_hLibrary, "sqlerr");	SALibraryFunctionAssert(this->sqlerr != NULL, _TSA("sqlerr"));
	this->sqlers = (sqlers_t)SALoadLibraryFunction(m_hLibrary, "sqlers");	SALibraryFunctionAssert(this->sqlers != NULL, _TSA("sqlers"));
	this->sqletx = (sqletx_t)SALoadLibraryFunction(m_hLibrary, "sqletx");	SALibraryFunctionAssert(this->sqletx != NULL, _TSA("sqletx"));
	this->sqlexe = (sqlexe_t)SALoadLibraryFunction(m_hLibrary, "sqlexe");	SALibraryFunctionAssert(this->sqlexe != NULL, _TSA("sqlexe"));
	this->sqlexp = (sqlexp_t)SALoadLibraryFunction(m_hLibrary, "sqlexp");	SALibraryFunctionAssert(this->sqlexp != NULL, _TSA("sqlexp"));
	this->sqlfbk = (sqlfbk_t)SALoadLibraryFunction(m_hLibrary, "sqlfbk");	SALibraryFunctionAssert(this->sqlfbk != NULL, _TSA("sqlfbk"));
	this->sqlfer = (sqlfer_t)SALoadLibraryFunction(m_hLibrary, "sqlfer");	SALibraryFunctionAssert(this->sqlfer != NULL, _TSA("sqlfer"));
	this->sqlfet = (sqlfet_t)SALoadLibraryFunction(m_hLibrary, "sqlfet");	SALibraryFunctionAssert(this->sqlfet != NULL, _TSA("sqlfet"));
	this->sqlfgt = (sqlfgt_t)SALoadLibraryFunction(m_hLibrary, "sqlfgt");	SALibraryFunctionAssert(this->sqlfgt != NULL, _TSA("sqlfgt"));
	this->sqlfpt = (sqlfpt_t)SALoadLibraryFunction(m_hLibrary, "sqlfpt");	SALibraryFunctionAssert(this->sqlfpt != NULL, _TSA("sqlfpt"));
	this->sqlfqn = (sqlfqn_t)SALoadLibraryFunction(m_hLibrary, "sqlfqn");	SALibraryFunctionAssert(this->sqlfqn != NULL, _TSA("sqlfqn"));
	this->sqlgbi = (sqlgbi_t)SALoadLibraryFunction(m_hLibrary, "sqlgbi");	SALibraryFunctionAssert(this->sqlgbi != NULL, _TSA("sqlgbi"));
	this->sqlgdi = (sqlgdi_t)SALoadLibraryFunction(m_hLibrary, "sqlgdi");	SALibraryFunctionAssert(this->sqlgdi != NULL, _TSA("sqlgdi"));
	this->sqlget = (sqlget_t)SALoadLibraryFunction(m_hLibrary, "sqlget");	SALibraryFunctionAssert(this->sqlget != NULL, _TSA("sqlget"));
	this->sqlgfi = (sqlgfi_t)SALoadLibraryFunction(m_hLibrary, "sqlgfi");	SALibraryFunctionAssert(this->sqlgfi != NULL, _TSA("sqlgfi"));
	this->sqlgls = (sqlgls_t)SALoadLibraryFunction(m_hLibrary, "sqlgls");	SALibraryFunctionAssert(this->sqlgls != NULL, _TSA("sqlgls"));
	this->sqlgnl = (sqlgnl_t)SALoadLibraryFunction(m_hLibrary, "sqlgnl");	SALibraryFunctionAssert(this->sqlgnl != NULL, _TSA("sqlgnl"));
	this->sqlgnr = (sqlgnr_t)SALoadLibraryFunction(m_hLibrary, "sqlgnr");	SALibraryFunctionAssert(this->sqlgnr != NULL, _TSA("sqlgnr"));
	this->sqlgsi = (sqlgsi_t)SALoadLibraryFunction(m_hLibrary, "sqlgsi");	SALibraryFunctionAssert(this->sqlgsi != NULL, _TSA("sqlgsi"));
	this->sqlidb = (sqlidb_t)SALoadLibraryFunction(m_hLibrary, "sqlidb");	SALibraryFunctionAssert(this->sqlidb != NULL, _TSA("sqlidb"));
	this->sqlims = (sqlims_t)SALoadLibraryFunction(m_hLibrary, "sqlims");	SALibraryFunctionAssert(this->sqlims != NULL, _TSA("sqlims"));
	this->sqlind = (sqlind_t)SALoadLibraryFunction(m_hLibrary, "sqlind");	SALibraryFunctionAssert(this->sqlind != NULL, _TSA("sqlind"));
	this->sqlini = (sqlini_t)SALoadLibraryFunction(m_hLibrary, "sqlini");	SALibraryFunctionAssert(this->sqlini != NULL, _TSA("sqlini"));
	this->sqlins = (sqlins_t)SALoadLibraryFunction(m_hLibrary, "sqlins");	SALibraryFunctionAssert(this->sqlins != NULL, _TSA("sqlins"));
	this->sqllab = (sqllab_t)SALoadLibraryFunction(m_hLibrary, "sqllab");	SALibraryFunctionAssert(this->sqllab != NULL, _TSA("sqllab"));
	this->sqlldp = (sqlldp_t)SALoadLibraryFunction(m_hLibrary, "sqlldp");	SALibraryFunctionAssert(this->sqlldp != NULL, _TSA("sqlldp"));
	this->sqllsk = (sqllsk_t)SALoadLibraryFunction(m_hLibrary, "sqllsk");	SALibraryFunctionAssert(this->sqllsk != NULL, _TSA("sqllsk"));
	this->sqlmcl = (sqlmcl_t)SALoadLibraryFunction(m_hLibrary, "sqlmcl");	SALibraryFunctionAssert(this->sqlmcl != NULL, _TSA("sqlmcl"));
	this->sqlmdl = (sqlmdl_t)SALoadLibraryFunction(m_hLibrary, "sqlmdl");	SALibraryFunctionAssert(this->sqlmdl != NULL, _TSA("sqlmdl"));
	this->sqlmop = (sqlmop_t)SALoadLibraryFunction(m_hLibrary, "sqlmop");	SALibraryFunctionAssert(this->sqlmop != NULL, _TSA("sqlmop"));
	this->sqlmrd = (sqlmrd_t)SALoadLibraryFunction(m_hLibrary, "sqlmrd");	SALibraryFunctionAssert(this->sqlmrd != NULL, _TSA("sqlmrd"));
	this->sqlmsk = (sqlmsk_t)SALoadLibraryFunction(m_hLibrary, "sqlmsk");	SALibraryFunctionAssert(this->sqlmsk != NULL, _TSA("sqlmsk"));
	this->sqlmwr = (sqlmwr_t)SALoadLibraryFunction(m_hLibrary, "sqlmwr");	SALibraryFunctionAssert(this->sqlmwr != NULL, _TSA("sqlmwr"));
	this->sqlnbv = (sqlnbv_t)SALoadLibraryFunction(m_hLibrary, "sqlnbv");	SALibraryFunctionAssert(this->sqlnbv != NULL, _TSA("sqlnbv"));
	this->sqlnii = (sqlnii_t)SALoadLibraryFunction(m_hLibrary, "sqlnii");	SALibraryFunctionAssert(this->sqlnii != NULL, _TSA("sqlnii"));
	this->sqlnrr = (sqlnrr_t)SALoadLibraryFunction(m_hLibrary, "sqlnrr");	SALibraryFunctionAssert(this->sqlnrr != NULL, _TSA("sqlnrr"));
	this->sqlnsi = (sqlnsi_t)SALoadLibraryFunction(m_hLibrary, "sqlnsi");	SALibraryFunctionAssert(this->sqlnsi != NULL, _TSA("sqlnsi"));
	this->sqloms = (sqloms_t)SALoadLibraryFunction(m_hLibrary, "sqloms");	SALibraryFunctionAssert(this->sqloms != NULL, _TSA("sqloms"));
	this->sqlprs = (sqlprs_t)SALoadLibraryFunction(m_hLibrary, "sqlprs");	SALibraryFunctionAssert(this->sqlprs != NULL, _TSA("sqlprs"));
	this->sqlrbf = (sqlrbf_t)SALoadLibraryFunction(m_hLibrary, "sqlrbf");	SALibraryFunctionAssert(this->sqlrbf != NULL, _TSA("sqlrbf"));
	this->sqlrbk = (sqlrbk_t)SALoadLibraryFunction(m_hLibrary, "sqlrbk");	SALibraryFunctionAssert(this->sqlrbk != NULL, _TSA("sqlrbk"));
	this->sqlrcd = (sqlrcd_t)SALoadLibraryFunction(m_hLibrary, "sqlrcd");	SALibraryFunctionAssert(this->sqlrcd != NULL, _TSA("sqlrcd"));
	this->sqlrdb = (sqlrdb_t)SALoadLibraryFunction(m_hLibrary, "sqlrdb");	SALibraryFunctionAssert(this->sqlrdb != NULL, _TSA("sqlrdb"));
	this->sqlrdc = (sqlrdc_t)SALoadLibraryFunction(m_hLibrary, "sqlrdc");	SALibraryFunctionAssert(this->sqlrdc != NULL, _TSA("sqlrdc"));
	this->sqlrel = (sqlrel_t)SALoadLibraryFunction(m_hLibrary, "sqlrel");	SALibraryFunctionAssert(this->sqlrel != NULL, _TSA("sqlrel"));
	this->sqlres = (sqlres_t)SALoadLibraryFunction(m_hLibrary, "sqlres");	SALibraryFunctionAssert(this->sqlres != NULL, _TSA("sqlres"));
	this->sqlret = (sqlret_t)SALoadLibraryFunction(m_hLibrary, "sqlret");	SALibraryFunctionAssert(this->sqlret != NULL, _TSA("sqlret"));
	this->sqlrlf = (sqlrlf_t)SALoadLibraryFunction(m_hLibrary, "sqlrlf");	SALibraryFunctionAssert(this->sqlrlf != NULL, _TSA("sqlrlf"));
	this->sqlrlo = (sqlrlo_t)SALoadLibraryFunction(m_hLibrary, "sqlrlo");	SALibraryFunctionAssert(this->sqlrlo != NULL, _TSA("sqlrlo"));
	this->sqlrof = (sqlrof_t)SALoadLibraryFunction(m_hLibrary, "sqlrof");	SALibraryFunctionAssert(this->sqlrof != NULL, _TSA("sqlrof"));
	this->sqlrow = (sqlrow_t)SALoadLibraryFunction(m_hLibrary, "sqlrow");	SALibraryFunctionAssert(this->sqlrow != NULL, _TSA("sqlrow"));
	this->sqlrrd = (sqlrrd_t)SALoadLibraryFunction(m_hLibrary, "sqlrrd");	SALibraryFunctionAssert(this->sqlrrd != NULL, _TSA("sqlrrd"));
	this->sqlrrs = (sqlrrs_t)SALoadLibraryFunction(m_hLibrary, "sqlrrs");	SALibraryFunctionAssert(this->sqlrrs != NULL, _TSA("sqlrrs"));
	this->sqlrsi = (sqlrsi_t)SALoadLibraryFunction(m_hLibrary, "sqlrsi");	SALibraryFunctionAssert(this->sqlrsi != NULL, _TSA("sqlrsi"));
	this->sqlrss = (sqlrss_t)SALoadLibraryFunction(m_hLibrary, "sqlrss");	SALibraryFunctionAssert(this->sqlrss != NULL, _TSA("sqlrss"));
	this->sqlsab = (sqlsab_t)SALoadLibraryFunction(m_hLibrary, "sqlsab");	SALibraryFunctionAssert(this->sqlsab != NULL, _TSA("sqlsab"));
	this->sqlsap = (sqlsap_t)SALoadLibraryFunction(m_hLibrary, "sqlsap");	SALibraryFunctionAssert(this->sqlsap != NULL, _TSA("sqlsap"));
	this->sqlscl = (sqlscl_t)SALoadLibraryFunction(m_hLibrary, "sqlscl");	SALibraryFunctionAssert(this->sqlscl != NULL, _TSA("sqlscl"));
	this->sqlscn = (sqlscn_t)SALoadLibraryFunction(m_hLibrary, "sqlscn");	SALibraryFunctionAssert(this->sqlscn != NULL, _TSA("sqlscn"));
	this->sqlscp = (sqlscp_t)SALoadLibraryFunction(m_hLibrary, "sqlscp");	SALibraryFunctionAssert(this->sqlscp != NULL, _TSA("sqlscp"));
	this->sqlsdn = (sqlsdn_t)SALoadLibraryFunction(m_hLibrary, "sqlsdn");	SALibraryFunctionAssert(this->sqlsdn != NULL, _TSA("sqlsdn"));
	this->sqlsds = (sqlsds_t)SALoadLibraryFunction(m_hLibrary, "sqlsds");	SALibraryFunctionAssert(this->sqlsds != NULL, _TSA("sqlsds"));
	this->sqlsdx = (sqlsdx_t)SALoadLibraryFunction(m_hLibrary, "sqlsdx");	SALibraryFunctionAssert(this->sqlsdx != NULL, _TSA("sqlsdx"));
	this->sqlset = (sqlset_t)SALoadLibraryFunction(m_hLibrary, "sqlset");	SALibraryFunctionAssert(this->sqlset != NULL, _TSA("sqlset"));
	this->sqlsil = (sqlsil_t)SALoadLibraryFunction(m_hLibrary, "sqlsil");	SALibraryFunctionAssert(this->sqlsil != NULL, _TSA("sqlsil"));
	this->sqlslp = (sqlslp_t)SALoadLibraryFunction(m_hLibrary, "sqlslp");	SALibraryFunctionAssert(this->sqlslp != NULL, _TSA("sqlslp"));
	this->sqlspr = (sqlspr_t)SALoadLibraryFunction(m_hLibrary, "sqlspr");	SALibraryFunctionAssert(this->sqlspr != NULL, _TSA("sqlspr"));
	this->sqlsrf = (sqlsrf_t)SALoadLibraryFunction(m_hLibrary, "sqlsrf");	SALibraryFunctionAssert(this->sqlsrf != NULL, _TSA("sqlsrf"));
	this->sqlsrs = (sqlsrs_t)SALoadLibraryFunction(m_hLibrary, "sqlsrs");	SALibraryFunctionAssert(this->sqlsrs != NULL, _TSA("sqlsrs"));
	this->sqlssb = (sqlssb_t)SALoadLibraryFunction(m_hLibrary, "sqlssb");	SALibraryFunctionAssert(this->sqlssb != NULL, _TSA("sqlssb"));
	this->sqlsss = (sqlsss_t)SALoadLibraryFunction(m_hLibrary, "sqlsss");	SALibraryFunctionAssert(this->sqlsss != NULL, _TSA("sqlsss"));
	this->sqlsta = (sqlsta_t)SALoadLibraryFunction(m_hLibrary, "sqlsta");	SALibraryFunctionAssert(this->sqlsta != NULL, _TSA("sqlsta"));
	this->sqlstm = (sqlstm_t)SALoadLibraryFunction(m_hLibrary, "sqlstm");	SALibraryFunctionAssert(this->sqlstm != NULL, _TSA("sqlstm"));
	this->sqlsto = (sqlsto_t)SALoadLibraryFunction(m_hLibrary, "sqlsto");	SALibraryFunctionAssert(this->sqlsto != NULL, _TSA("sqlsto"));
	this->sqlstr = (sqlstr_t)SALoadLibraryFunction(m_hLibrary, "sqlstr");	SALibraryFunctionAssert(this->sqlstr != NULL, _TSA("sqlstr"));
	this->sqlsxt = (sqlsxt_t)SALoadLibraryFunction(m_hLibrary, "sqlsxt");	SALibraryFunctionAssert(this->sqlsxt != NULL, _TSA("sqlsxt"));
	this->sqlsys = (sqlsys_t)SALoadLibraryFunction(m_hLibrary, "sqlsys");	SALibraryFunctionAssert(this->sqlsys != NULL, _TSA("sqlsys"));
	this->sqltec = (sqltec_t)SALoadLibraryFunction(m_hLibrary, "sqltec");	SALibraryFunctionAssert(this->sqltec != NULL, _TSA("sqltec"));
	this->sqltem = (sqltem_t)SALoadLibraryFunction(m_hLibrary, "sqltem");	SALibraryFunctionAssert(this->sqltem != NULL, _TSA("sqltem"));
	this->sqltio = (sqltio_t)SALoadLibraryFunction(m_hLibrary, "sqltio");	SALibraryFunctionAssert(this->sqltio != NULL, _TSA("sqltio"));
	this->sqlunl = (sqlunl_t)SALoadLibraryFunction(m_hLibrary, "sqlunl");	SALibraryFunctionAssert(this->sqlunl != NULL, _TSA("sqlunl"));
	this->sqlurs = (sqlurs_t)SALoadLibraryFunction(m_hLibrary, "sqlurs");	SALibraryFunctionAssert(this->sqlurs != NULL, _TSA("sqlurs"));
	this->sqlwdc = (sqlwdc_t)SALoadLibraryFunction(m_hLibrary, "sqlwdc");	SALibraryFunctionAssert(this->sqlwdc != NULL, _TSA("sqlwdc"));
	this->sqlwlo = (sqlwlo_t)SALoadLibraryFunction(m_hLibrary, "sqlwlo");	SALibraryFunctionAssert(this->sqlwlo != NULL, _TSA("sqlwlo"));
	this->sqlxad = (sqlxad_t)SALoadLibraryFunction(m_hLibrary, "sqlxad");	SALibraryFunctionAssert(this->sqlxad != NULL, _TSA("sqlxad"));
	this->sqlxcn = (sqlxcn_t)SALoadLibraryFunction(m_hLibrary, "sqlxcn");	SALibraryFunctionAssert(this->sqlxcn != NULL, _TSA("sqlxcn"));
	this->sqlxda = (sqlxda_t)SALoadLibraryFunction(m_hLibrary, "sqlxda");	SALibraryFunctionAssert(this->sqlxda != NULL, _TSA("sqlxda"));
	this->sqlxdp = (sqlxdp_t)SALoadLibraryFunction(m_hLibrary, "sqlxdp");	SALibraryFunctionAssert(this->sqlxdp != NULL, _TSA("sqlxdp"));
	this->sqlxdv = (sqlxdv_t)SALoadLibraryFunction(m_hLibrary, "sqlxdv");	SALibraryFunctionAssert(this->sqlxdv != NULL, _TSA("sqlxdv"));
	this->sqlxer = (sqlxer_t)SALoadLibraryFunction(m_hLibrary, "sqlxer");	SALibraryFunctionAssert(this->sqlxer != NULL, _TSA("sqlxer"));
	this->sqlxml = (sqlxml_t)SALoadLibraryFunction(m_hLibrary, "sqlxml");	SALibraryFunctionAssert(this->sqlxml != NULL, _TSA("sqlxml"));
	this->sqlxnp = (sqlxnp_t)SALoadLibraryFunction(m_hLibrary, "sqlxnp");	SALibraryFunctionAssert(this->sqlxnp != NULL, _TSA("sqlxnp"));
	this->sqlxpd = (sqlxpd_t)SALoadLibraryFunction(m_hLibrary, "sqlxpd");	SALibraryFunctionAssert(this->sqlxpd != NULL, _TSA("sqlxpd"));
	this->sqlxsb = (sqlxsb_t)SALoadLibraryFunction(m_hLibrary, "sqlxsb");	SALibraryFunctionAssert(this->sqlxsb != NULL, _TSA("sqlxsb"));

	// load version 7 specific
#ifdef SQLAPI_WINDOWS
	if (HIWORD(m_nSBDLLVersionLoaded) >= 7)
#endif
	{
		this->sqlcch = (sqlcch_t)SALoadLibraryFunction(m_hLibrary, "sqlcch");	SALibraryFunctionAssert(this->sqlcch != NULL, _TSA("sqlcch"));
		this->sqldch = (sqldch_t)SALoadLibraryFunction(m_hLibrary, "sqldch");	SALibraryFunctionAssert(this->sqldch != NULL, _TSA("sqldch"));
		this->sqlopc = (sqlopc_t)SALoadLibraryFunction(m_hLibrary, "sqlopc");	SALibraryFunctionAssert(this->sqlopc != NULL, _TSA("sqlopc"));
	}
}

// detects if version 7 or higher is available
bool sbAPI::CanBeLoadedSB7()
{
#ifdef SQLAPI_WINDOWS
	return (HIWORD(m_nSBDLLVersionLoaded) >= 7);
#else
	return true;
#endif
}

/*virtual */
void sbAPI::InitializeClient(const SAOptions* pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		// load SQLBase API library
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLBASE.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sSBDLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
		if (NULL == m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINDOWS
		try
		{
			m_nSBDLLVersionLoaded = ::SAGetFileVersionFromString(sLibName);
		}
		catch (SAException&)
		{
			// DO NOTHING
		}
#endif

		LoadAPI();

		this->sqlini((SQLTPFP)(0));
	}
}

/*virtual */
void sbAPI::UnInitializeClient(const SAPI* pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	this->sqldon();
	m_nSBDLLVersionLoaded = 0;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

sbAPI::sbAPI() : m_hLibrary(NULL), m_nSBDLLVersionLoaded(0)
{
	this->ResetAPI();
}

/*virtual */
int sbAPI::GetClientVersion() const
{
	return m_nSBDLLVersionLoaded;
}

/*virtual */
void sbAPI::ResetAPI()
{
	this->sqlarf = NULL;
	this->sqlbbr = NULL;
	this->sqlbdb = NULL;
	this->sqlbef = NULL;
	this->sqlber = NULL;
	this->sqlbkp = NULL;
	this->sqlbld = NULL;
	this->sqlblf = NULL;
	this->sqlblk = NULL;
	this->sqlbln = NULL;
	this->sqlbna = NULL;
	this->sqlbnd = NULL;
	this->sqlbnn = NULL;
	this->sqlbnu = NULL;
	this->sqlbss = NULL;
	this->sqlcan = NULL;
	this->sqlcbv = NULL;
	this->sqlcdr = NULL;
	this->sqlcex = NULL;
	this->sqlclf = NULL;
	this->sqlcmt = NULL;
	this->sqlcnc = NULL;
	this->sqlcnr = NULL;
	this->sqlcom = NULL;
	this->sqlcon = NULL;
	this->sqlcpy = NULL;
	this->sqlcre = NULL;
	this->sqlcrf = NULL;
	this->sqlcrs = NULL;
	this->sqlcsv = NULL;
	this->sqlcty = NULL;
	this->sqldbn = NULL;
	this->sqlded = NULL;
	this->sqldel = NULL;
	this->sqldes = NULL;
	this->sqldid = NULL;
	this->sqldii = NULL;
	this->sqldin = NULL;
	this->sqldir = NULL;
	this->sqldis = NULL;
	this->sqldon = NULL;
	this->sqldox = NULL;
	this->sqldrc = NULL;
	this->sqldro = NULL;
	this->sqldrr = NULL;
	this->sqldrs = NULL;
	this->sqldsc = NULL;
	this->sqldst = NULL;
	this->sqldsv = NULL;
	this->sqlebk = NULL;
	this->sqlefb = NULL;
	this->sqlelo = NULL;
	this->sqlenr = NULL;
	this->sqlepo = NULL;
	this->sqlerf = NULL;
	this->sqlerr = NULL;
	this->sqlers = NULL;
	this->sqletx = NULL;
	this->sqlexe = NULL;
	this->sqlexp = NULL;
	this->sqlfbk = NULL;
	this->sqlfer = NULL;
	this->sqlfet = NULL;
	this->sqlfgt = NULL;
	this->sqlfpt = NULL;
	this->sqlfqn = NULL;
	this->sqlgbi = NULL;
	this->sqlgdi = NULL;
	this->sqlget = NULL;
	this->sqlgfi = NULL;
	this->sqlgls = NULL;
	this->sqlgnl = NULL;
	this->sqlgnr = NULL;
	this->sqlgsi = NULL;
	this->sqlidb = NULL;
	this->sqlims = NULL;
	this->sqlind = NULL;
	this->sqlini = NULL;
	this->sqlins = NULL;
	this->sqllab = NULL;
	this->sqlldp = NULL;
	this->sqllsk = NULL;
	this->sqlmcl = NULL;
	this->sqlmdl = NULL;
	this->sqlmop = NULL;
	this->sqlmrd = NULL;
	this->sqlmsk = NULL;
	this->sqlmwr = NULL;
	this->sqlnbv = NULL;
	this->sqlnii = NULL;
	this->sqlnrr = NULL;
	this->sqlnsi = NULL;
	this->sqloms = NULL;
	this->sqlprs = NULL;
	this->sqlrbf = NULL;
	this->sqlrbk = NULL;
	this->sqlrcd = NULL;
	this->sqlrdb = NULL;
	this->sqlrdc = NULL;
	this->sqlrel = NULL;
	this->sqlres = NULL;
	this->sqlret = NULL;
	this->sqlrlf = NULL;
	this->sqlrlo = NULL;
	this->sqlrof = NULL;
	this->sqlrow = NULL;
	this->sqlrrd = NULL;
	this->sqlrrs = NULL;
	this->sqlrsi = NULL;
	this->sqlrss = NULL;
	this->sqlsab = NULL;
	this->sqlsap = NULL;
	this->sqlscl = NULL;
	this->sqlscn = NULL;
	this->sqlscp = NULL;
	this->sqlsdn = NULL;
	this->sqlsds = NULL;
	this->sqlsdx = NULL;
	this->sqlset = NULL;
	this->sqlsil = NULL;
	this->sqlslp = NULL;
	this->sqlspr = NULL;
	this->sqlsrf = NULL;
	this->sqlsrs = NULL;
	this->sqlssb = NULL;
	this->sqlsss = NULL;
	this->sqlsta = NULL;
	this->sqlstm = NULL;
	this->sqlsto = NULL;
	this->sqlstr = NULL;
	this->sqlsxt = NULL;
	this->sqlsys = NULL;
	this->sqltec = NULL;
	this->sqltem = NULL;
	this->sqltio = NULL;
	this->sqlunl = NULL;
	this->sqlurs = NULL;
	this->sqlwdc = NULL;
	this->sqlwlo = NULL;
	this->sqlxad = NULL;
	this->sqlxcn = NULL;
	this->sqlxda = NULL;
	this->sqlxdp = NULL;
	this->sqlxdv = NULL;
	this->sqlxer = NULL;
	this->sqlxml = NULL;
	this->sqlxnp = NULL;
	this->sqlxpd = NULL;
	this->sqlxsb = NULL;

	// free version 7 specific
	this->sqlcch = NULL;
	this->sqldch = NULL;
	this->sqlopc = NULL;
}

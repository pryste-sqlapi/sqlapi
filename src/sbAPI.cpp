// sbAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <sbAPI.h>

static const SAChar *g_sSBDLLNames = _TSA("sqlwntm.dll");

/*virtual */
void sbAPI::LoadAPI()
{
	//	this->sqlarf	= (sqlarf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlarf");	SALibraryFuncionAssert(this->sqlarf != NULL, _TSA("sqlarf"));
	this->sqlbbr = (sqlbbr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbbr");	SALibraryFuncionAssert(this->sqlbbr != NULL, _TSA("sqlbbr"));
	this->sqlbdb = (sqlbdb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbdb");	SALibraryFuncionAssert(this->sqlbdb != NULL, _TSA("sqlbdb"));
	this->sqlbef = (sqlbef_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbef");	SALibraryFuncionAssert(this->sqlbef != NULL, _TSA("sqlbef"));
	this->sqlber = (sqlber_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlber");	SALibraryFuncionAssert(this->sqlber != NULL, _TSA("sqlber"));
	this->sqlbkp = (sqlbkp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbkp");	SALibraryFuncionAssert(this->sqlbkp != NULL, _TSA("sqlbkp"));
	this->sqlbld = (sqlbld_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbld");	SALibraryFuncionAssert(this->sqlbld != NULL, _TSA("sqlbld"));
	this->sqlblf = (sqlblf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlblf");	SALibraryFuncionAssert(this->sqlblf != NULL, _TSA("sqlblf"));
	this->sqlblk = (sqlblk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlblk");	SALibraryFuncionAssert(this->sqlblk != NULL, _TSA("sqlblk"));
	this->sqlbln = (sqlbln_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbln");	SALibraryFuncionAssert(this->sqlbln != NULL, _TSA("sqlbln"));
	this->sqlbna = (sqlbna_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbna");	SALibraryFuncionAssert(this->sqlbna != NULL, _TSA("sqlbna"));
	this->sqlbnd = (sqlbnd_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbnd");	SALibraryFuncionAssert(this->sqlbnd != NULL, _TSA("sqlbnd"));
	this->sqlbnn = (sqlbnn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbnn");	SALibraryFuncionAssert(this->sqlbnn != NULL, _TSA("sqlbnn"));
	this->sqlbnu = (sqlbnu_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbnu");	SALibraryFuncionAssert(this->sqlbnu != NULL, _TSA("sqlbnu"));
	this->sqlbss = (sqlbss_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlbss");	SALibraryFuncionAssert(this->sqlbss != NULL, _TSA("sqlbss"));
	this->sqlcan = (sqlcan_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcan");	SALibraryFuncionAssert(this->sqlcan != NULL, _TSA("sqlcan"));
	this->sqlcbv = (sqlcbv_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcbv");	SALibraryFuncionAssert(this->sqlcbv != NULL, _TSA("sqlcbv"));
	this->sqlcdr = (sqlcdr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcdr");	SALibraryFuncionAssert(this->sqlcdr != NULL, _TSA("sqlcdr"));
	this->sqlcex = (sqlcex_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcex");	SALibraryFuncionAssert(this->sqlcex != NULL, _TSA("sqlcex"));
	this->sqlclf = (sqlclf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlclf");	SALibraryFuncionAssert(this->sqlclf != NULL, _TSA("sqlclf"));
	this->sqlcmt = (sqlcmt_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcmt");	SALibraryFuncionAssert(this->sqlcmt != NULL, _TSA("sqlcmt"));
	this->sqlcnc = (sqlcnc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcnc");	SALibraryFuncionAssert(this->sqlcnc != NULL, _TSA("sqlcnc"));
	this->sqlcnr = (sqlcnr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcnr");	SALibraryFuncionAssert(this->sqlcnr != NULL, _TSA("sqlcnr"));
	this->sqlcom = (sqlcom_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcom");	SALibraryFuncionAssert(this->sqlcom != NULL, _TSA("sqlcom"));
	this->sqlcon = (sqlcon_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcon");	SALibraryFuncionAssert(this->sqlcon != NULL, _TSA("sqlcon"));
	this->sqlcpy = (sqlcpy_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcpy");	SALibraryFuncionAssert(this->sqlcpy != NULL, _TSA("sqlcpy"));
	this->sqlcre = (sqlcre_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcre");	SALibraryFuncionAssert(this->sqlcre != NULL, _TSA("sqlcre"));
	this->sqlcrf = (sqlcrf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcrf");	SALibraryFuncionAssert(this->sqlcrf != NULL, _TSA("sqlcrf"));
	this->sqlcrs = (sqlcrs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcrs");	SALibraryFuncionAssert(this->sqlcrs != NULL, _TSA("sqlcrs"));
	this->sqlcsv = (sqlcsv_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcsv");	SALibraryFuncionAssert(this->sqlcsv != NULL, _TSA("sqlcsv"));
	this->sqlcty = (sqlcty_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcty");	SALibraryFuncionAssert(this->sqlcty != NULL, _TSA("sqlcty"));
	this->sqldbn = (sqldbn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldbn");	SALibraryFuncionAssert(this->sqldbn != NULL, _TSA("sqldbn"));
	this->sqlded = (sqlded_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlded");	SALibraryFuncionAssert(this->sqlded != NULL, _TSA("sqlded"));
	this->sqldel = (sqldel_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldel");	SALibraryFuncionAssert(this->sqldel != NULL, _TSA("sqldel"));
	this->sqldes = (sqldes_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldes");	SALibraryFuncionAssert(this->sqldes != NULL, _TSA("sqldes"));
	this->sqldid = (sqldid_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldid");	SALibraryFuncionAssert(this->sqldid != NULL, _TSA("sqldid"));
	this->sqldii = (sqldii_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldii");	SALibraryFuncionAssert(this->sqldii != NULL, _TSA("sqldii"));
	this->sqldin = (sqldin_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldin");	SALibraryFuncionAssert(this->sqldin != NULL, _TSA("sqldin"));
	this->sqldir = (sqldir_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldir");	SALibraryFuncionAssert(this->sqldir != NULL, _TSA("sqldir"));
	this->sqldis = (sqldis_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldis");	SALibraryFuncionAssert(this->sqldis != NULL, _TSA("sqldis"));
	this->sqldon = (sqldon_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldon");	SALibraryFuncionAssert(this->sqldon != NULL, _TSA("sqldon"));
	this->sqldox = (sqldox_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldox");	SALibraryFuncionAssert(this->sqldox != NULL, _TSA("sqldox"));
	this->sqldrc = (sqldrc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldrc");	SALibraryFuncionAssert(this->sqldrc != NULL, _TSA("sqldrc"));
	this->sqldro = (sqldro_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldro");	SALibraryFuncionAssert(this->sqldro != NULL, _TSA("sqldro"));
	this->sqldrr = (sqldrr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldrr");	SALibraryFuncionAssert(this->sqldrr != NULL, _TSA("sqldrr"));
	this->sqldrs = (sqldrs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldrs");	SALibraryFuncionAssert(this->sqldrs != NULL, _TSA("sqldrs"));
	this->sqldsc = (sqldsc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldsc");	SALibraryFuncionAssert(this->sqldsc != NULL, _TSA("sqldsc"));
	this->sqldst = (sqldst_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldst");	SALibraryFuncionAssert(this->sqldst != NULL, _TSA("sqldst"));
	this->sqldsv = (sqldsv_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldsv");	SALibraryFuncionAssert(this->sqldsv != NULL, _TSA("sqldsv"));
	this->sqlebk = (sqlebk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlebk");	SALibraryFuncionAssert(this->sqlebk != NULL, _TSA("sqlebk"));
	this->sqlefb = (sqlefb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlefb");	SALibraryFuncionAssert(this->sqlefb != NULL, _TSA("sqlefb"));
	this->sqlelo = (sqlelo_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlelo");	SALibraryFuncionAssert(this->sqlelo != NULL, _TSA("sqlelo"));
	this->sqlenr = (sqlenr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlenr");	SALibraryFuncionAssert(this->sqlenr != NULL, _TSA("sqlenr"));
	this->sqlepo = (sqlepo_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlepo");	SALibraryFuncionAssert(this->sqlepo != NULL, _TSA("sqlepo"));
	this->sqlerf = (sqlerf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlerf");	SALibraryFuncionAssert(this->sqlerf != NULL, _TSA("sqlerf"));
	this->sqlerr = (sqlerr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlerr");	SALibraryFuncionAssert(this->sqlerr != NULL, _TSA("sqlerr"));
	this->sqlers = (sqlers_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlers");	SALibraryFuncionAssert(this->sqlers != NULL, _TSA("sqlers"));
	this->sqletx = (sqletx_t)::GetProcAddress((HMODULE)m_hLibrary, "sqletx");	SALibraryFuncionAssert(this->sqletx != NULL, _TSA("sqletx"));
	this->sqlexe = (sqlexe_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlexe");	SALibraryFuncionAssert(this->sqlexe != NULL, _TSA("sqlexe"));
	this->sqlexp = (sqlexp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlexp");	SALibraryFuncionAssert(this->sqlexp != NULL, _TSA("sqlexp"));
	this->sqlfbk = (sqlfbk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfbk");	SALibraryFuncionAssert(this->sqlfbk != NULL, _TSA("sqlfbk"));
	this->sqlfer = (sqlfer_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfer");	SALibraryFuncionAssert(this->sqlfer != NULL, _TSA("sqlfer"));
	this->sqlfet = (sqlfet_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfet");	SALibraryFuncionAssert(this->sqlfet != NULL, _TSA("sqlfet"));
	this->sqlfgt = (sqlfgt_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfgt");	SALibraryFuncionAssert(this->sqlfgt != NULL, _TSA("sqlfgt"));
	this->sqlfpt = (sqlfpt_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfpt");	SALibraryFuncionAssert(this->sqlfpt != NULL, _TSA("sqlfpt"));
	this->sqlfqn = (sqlfqn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlfqn");	SALibraryFuncionAssert(this->sqlfqn != NULL, _TSA("sqlfqn"));
	this->sqlgbi = (sqlgbi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgbi");	SALibraryFuncionAssert(this->sqlgbi != NULL, _TSA("sqlgbi"));
	this->sqlgdi = (sqlgdi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgdi");	SALibraryFuncionAssert(this->sqlgdi != NULL, _TSA("sqlgdi"));
	this->sqlget = (sqlget_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlget");	SALibraryFuncionAssert(this->sqlget != NULL, _TSA("sqlget"));
	this->sqlgfi = (sqlgfi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgfi");	SALibraryFuncionAssert(this->sqlgfi != NULL, _TSA("sqlgfi"));
	this->sqlgls = (sqlgls_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgls");	SALibraryFuncionAssert(this->sqlgls != NULL, _TSA("sqlgls"));
	this->sqlgnl = (sqlgnl_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgnl");	SALibraryFuncionAssert(this->sqlgnl != NULL, _TSA("sqlgnl"));
	this->sqlgnr = (sqlgnr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgnr");	SALibraryFuncionAssert(this->sqlgnr != NULL, _TSA("sqlgnr"));
	this->sqlgsi = (sqlgsi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlgsi");	SALibraryFuncionAssert(this->sqlgsi != NULL, _TSA("sqlgsi"));
	this->sqlidb = (sqlidb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlidb");	SALibraryFuncionAssert(this->sqlidb != NULL, _TSA("sqlidb"));
	this->sqlims = (sqlims_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlims");	SALibraryFuncionAssert(this->sqlims != NULL, _TSA("sqlims"));
	this->sqlind = (sqlind_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlind");	SALibraryFuncionAssert(this->sqlind != NULL, _TSA("sqlind"));
	this->sqlini = (sqlini_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlini");	SALibraryFuncionAssert(this->sqlini != NULL, _TSA("sqlini"));
	this->sqlins = (sqlins_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlins");	SALibraryFuncionAssert(this->sqlins != NULL, _TSA("sqlins"));
	this->sqllab = (sqllab_t)::GetProcAddress((HMODULE)m_hLibrary, "sqllab");	SALibraryFuncionAssert(this->sqllab != NULL, _TSA("sqllab"));
	this->sqlldp = (sqlldp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlldp");	SALibraryFuncionAssert(this->sqlldp != NULL, _TSA("sqlldp"));
	this->sqllsk = (sqllsk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqllsk");	SALibraryFuncionAssert(this->sqllsk != NULL, _TSA("sqllsk"));
	this->sqlmcl = (sqlmcl_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmcl");	SALibraryFuncionAssert(this->sqlmcl != NULL, _TSA("sqlmcl"));
	this->sqlmdl = (sqlmdl_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmdl");	SALibraryFuncionAssert(this->sqlmdl != NULL, _TSA("sqlmdl"));
	this->sqlmop = (sqlmop_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmop");	SALibraryFuncionAssert(this->sqlmop != NULL, _TSA("sqlmop"));
	this->sqlmrd = (sqlmrd_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmrd");	SALibraryFuncionAssert(this->sqlmrd != NULL, _TSA("sqlmrd"));
	this->sqlmsk = (sqlmsk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmsk");	SALibraryFuncionAssert(this->sqlmsk != NULL, _TSA("sqlmsk"));
	this->sqlmwr = (sqlmwr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlmwr");	SALibraryFuncionAssert(this->sqlmwr != NULL, _TSA("sqlmwr"));
	this->sqlnbv = (sqlnbv_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlnbv");	SALibraryFuncionAssert(this->sqlnbv != NULL, _TSA("sqlnbv"));
	this->sqlnii = (sqlnii_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlnii");	SALibraryFuncionAssert(this->sqlnii != NULL, _TSA("sqlnii"));
	this->sqlnrr = (sqlnrr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlnrr");	SALibraryFuncionAssert(this->sqlnrr != NULL, _TSA("sqlnrr"));
	this->sqlnsi = (sqlnsi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlnsi");	SALibraryFuncionAssert(this->sqlnsi != NULL, _TSA("sqlnsi"));
	this->sqloms = (sqloms_t)::GetProcAddress((HMODULE)m_hLibrary, "sqloms");	SALibraryFuncionAssert(this->sqloms != NULL, _TSA("sqloms"));
	this->sqlprs = (sqlprs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlprs");	SALibraryFuncionAssert(this->sqlprs != NULL, _TSA("sqlprs"));
	this->sqlrbf = (sqlrbf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrbf");	SALibraryFuncionAssert(this->sqlrbf != NULL, _TSA("sqlrbf"));
	this->sqlrbk = (sqlrbk_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrbk");	SALibraryFuncionAssert(this->sqlrbk != NULL, _TSA("sqlrbk"));
	this->sqlrcd = (sqlrcd_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrcd");	SALibraryFuncionAssert(this->sqlrcd != NULL, _TSA("sqlrcd"));
	this->sqlrdb = (sqlrdb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrdb");	SALibraryFuncionAssert(this->sqlrdb != NULL, _TSA("sqlrdb"));
	this->sqlrdc = (sqlrdc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrdc");	SALibraryFuncionAssert(this->sqlrdc != NULL, _TSA("sqlrdc"));
	this->sqlrel = (sqlrel_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrel");	SALibraryFuncionAssert(this->sqlrel != NULL, _TSA("sqlrel"));
	this->sqlres = (sqlres_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlres");	SALibraryFuncionAssert(this->sqlres != NULL, _TSA("sqlres"));
	this->sqlret = (sqlret_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlret");	SALibraryFuncionAssert(this->sqlret != NULL, _TSA("sqlret"));
	this->sqlrlf = (sqlrlf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrlf");	SALibraryFuncionAssert(this->sqlrlf != NULL, _TSA("sqlrlf"));
	this->sqlrlo = (sqlrlo_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrlo");	SALibraryFuncionAssert(this->sqlrlo != NULL, _TSA("sqlrlo"));
	this->sqlrof = (sqlrof_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrof");	SALibraryFuncionAssert(this->sqlrof != NULL, _TSA("sqlrof"));
	this->sqlrow = (sqlrow_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrow");	SALibraryFuncionAssert(this->sqlrow != NULL, _TSA("sqlrow"));
	this->sqlrrd = (sqlrrd_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrrd");	SALibraryFuncionAssert(this->sqlrrd != NULL, _TSA("sqlrrd"));
	this->sqlrrs = (sqlrrs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrrs");	SALibraryFuncionAssert(this->sqlrrs != NULL, _TSA("sqlrrs"));
	this->sqlrsi = (sqlrsi_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrsi");	SALibraryFuncionAssert(this->sqlrsi != NULL, _TSA("sqlrsi"));
	this->sqlrss = (sqlrss_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlrss");	SALibraryFuncionAssert(this->sqlrss != NULL, _TSA("sqlrss"));
	this->sqlsab = (sqlsab_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsab");	SALibraryFuncionAssert(this->sqlsab != NULL, _TSA("sqlsab"));
	this->sqlsap = (sqlsap_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsap");	SALibraryFuncionAssert(this->sqlsap != NULL, _TSA("sqlsap"));
	this->sqlscl = (sqlscl_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlscl");	SALibraryFuncionAssert(this->sqlscl != NULL, _TSA("sqlscl"));
	this->sqlscn = (sqlscn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlscn");	SALibraryFuncionAssert(this->sqlscn != NULL, _TSA("sqlscn"));
	this->sqlscp = (sqlscp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlscp");	SALibraryFuncionAssert(this->sqlscp != NULL, _TSA("sqlscp"));
	this->sqlsdn = (sqlsdn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsdn");	SALibraryFuncionAssert(this->sqlsdn != NULL, _TSA("sqlsdn"));
	this->sqlsds = (sqlsds_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsds");	SALibraryFuncionAssert(this->sqlsds != NULL, _TSA("sqlsds"));
	this->sqlsdx = (sqlsdx_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsdx");	SALibraryFuncionAssert(this->sqlsdx != NULL, _TSA("sqlsdx"));
	this->sqlset = (sqlset_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlset");	SALibraryFuncionAssert(this->sqlset != NULL, _TSA("sqlset"));
	this->sqlsil = (sqlsil_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsil");	SALibraryFuncionAssert(this->sqlsil != NULL, _TSA("sqlsil"));
	this->sqlslp = (sqlslp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlslp");	SALibraryFuncionAssert(this->sqlslp != NULL, _TSA("sqlslp"));
	this->sqlspr = (sqlspr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlspr");	SALibraryFuncionAssert(this->sqlspr != NULL, _TSA("sqlspr"));
	this->sqlsrf = (sqlsrf_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsrf");	SALibraryFuncionAssert(this->sqlsrf != NULL, _TSA("sqlsrf"));
	this->sqlsrs = (sqlsrs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsrs");	SALibraryFuncionAssert(this->sqlsrs != NULL, _TSA("sqlsrs"));
	this->sqlssb = (sqlssb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlssb");	SALibraryFuncionAssert(this->sqlssb != NULL, _TSA("sqlssb"));
	this->sqlsss = (sqlsss_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsss");	SALibraryFuncionAssert(this->sqlsss != NULL, _TSA("sqlsss"));
	this->sqlsta = (sqlsta_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsta");	SALibraryFuncionAssert(this->sqlsta != NULL, _TSA("sqlsta"));
	this->sqlstm = (sqlstm_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlstm");	SALibraryFuncionAssert(this->sqlstm != NULL, _TSA("sqlstm"));
	this->sqlsto = (sqlsto_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsto");	SALibraryFuncionAssert(this->sqlsto != NULL, _TSA("sqlsto"));
	this->sqlstr = (sqlstr_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlstr");	SALibraryFuncionAssert(this->sqlstr != NULL, _TSA("sqlstr"));
	this->sqlsxt = (sqlsxt_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsxt");	SALibraryFuncionAssert(this->sqlsxt != NULL, _TSA("sqlsxt"));
	this->sqlsys = (sqlsys_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlsys");	SALibraryFuncionAssert(this->sqlsys != NULL, _TSA("sqlsys"));
	this->sqltec = (sqltec_t)::GetProcAddress((HMODULE)m_hLibrary, "sqltec");	SALibraryFuncionAssert(this->sqltec != NULL, _TSA("sqltec"));
	this->sqltem = (sqltem_t)::GetProcAddress((HMODULE)m_hLibrary, "sqltem");	SALibraryFuncionAssert(this->sqltem != NULL, _TSA("sqltem"));
	this->sqltio = (sqltio_t)::GetProcAddress((HMODULE)m_hLibrary, "sqltio");	SALibraryFuncionAssert(this->sqltio != NULL, _TSA("sqltio"));
	this->sqlunl = (sqlunl_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlunl");	SALibraryFuncionAssert(this->sqlunl != NULL, _TSA("sqlunl"));
	this->sqlurs = (sqlurs_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlurs");	SALibraryFuncionAssert(this->sqlurs != NULL, _TSA("sqlurs"));
	this->sqlwdc = (sqlwdc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlwdc");	SALibraryFuncionAssert(this->sqlwdc != NULL, _TSA("sqlwdc"));
	this->sqlwlo = (sqlwlo_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlwlo");	SALibraryFuncionAssert(this->sqlwlo != NULL, _TSA("sqlwlo"));
	this->sqlxad = (sqlxad_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxad");	SALibraryFuncionAssert(this->sqlxad != NULL, _TSA("sqlxad"));
	this->sqlxcn = (sqlxcn_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxcn");	SALibraryFuncionAssert(this->sqlxcn != NULL, _TSA("sqlxcn"));
	this->sqlxda = (sqlxda_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxda");	SALibraryFuncionAssert(this->sqlxda != NULL, _TSA("sqlxda"));
	this->sqlxdp = (sqlxdp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxdp");	SALibraryFuncionAssert(this->sqlxdp != NULL, _TSA("sqlxdp"));
	this->sqlxdv = (sqlxdv_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxdv");	SALibraryFuncionAssert(this->sqlxdv != NULL, _TSA("sqlxdv"));
	this->sqlxer = (sqlxer_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxer");	SALibraryFuncionAssert(this->sqlxer != NULL, _TSA("sqlxer"));
	this->sqlxml = (sqlxml_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxml");	SALibraryFuncionAssert(this->sqlxml != NULL, _TSA("sqlxml"));
	this->sqlxnp = (sqlxnp_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxnp");	SALibraryFuncionAssert(this->sqlxnp != NULL, _TSA("sqlxnp"));
	this->sqlxpd = (sqlxpd_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxpd");	SALibraryFuncionAssert(this->sqlxpd != NULL, _TSA("sqlxpd"));
	this->sqlxsb = (sqlxsb_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlxsb");	SALibraryFuncionAssert(this->sqlxsb != NULL, _TSA("sqlxsb"));

	// load version 7 specific
	if (HIWORD(m_nSBDLLVersionLoaded) >= 7)
	{
		this->sqlcch = (sqlcch_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlcch");	SALibraryFuncionAssert(this->sqlcch != NULL, _TSA("sqlcch"));
		this->sqldch = (sqldch_t)::GetProcAddress((HMODULE)m_hLibrary, "sqldch");	SALibraryFuncionAssert(this->sqldch != NULL, _TSA("sqldch"));
		this->sqlopc = (sqlopc_t)::GetProcAddress((HMODULE)m_hLibrary, "sqlopc");	SALibraryFuncionAssert(this->sqlopc != NULL, _TSA("sqlopc"));
	}
}

// detects if version 7 or higher is available
bool sbAPI::CanBeLoadedSB7()
{
	return (HIWORD(m_nSBDLLVersionLoaded) >= 7);
}

/*virtual */
void sbAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		// load SQLBase API library
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("SQLBASE.LIBS"));
		if (sLibsList.IsEmpty())
			sLibsList = g_sSBDLLNames;

		m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName);
		if (!m_hLibrary)
			throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

		long nVersion;
		try
		{
			nVersion = ::SAGetFileVersionFromString(sLibName);

			if (HIWORD(nVersion) >= 6)
			{
				m_nSBDLLVersionLoaded = nVersion;
				LoadAPI();
			}
			else
				throw SAException(SA_Library_Error, SA_Library_Error_ClienVersionOld, -1, IDS_CLIENT_VERSION_OLD, HIWORD(nVersion), LOWORD(nVersion));

			this->sqlini((SQLTPFP)(0));
		}
		catch (SAException &)
		{
			// clean up
			::FreeLibrary((HMODULE)m_hLibrary);
			m_hLibrary = NULL;
			throw;
		}
	}
}

/*virtual */
void sbAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	this->sqldon();

	m_nSBDLLVersionLoaded = 0;
	ResetAPI();

	::FreeLibrary((HMODULE)m_hLibrary);
	m_hLibrary = NULL;
}

// pgAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <pgAPI.h>

static const char *g_sPostgreSQLDLLNames =
#if defined(SQLAPI_OSX)
	"libpq" SHARED_OBJ_EXT ":libpq.5" SHARED_OBJ_EXT;
#else
	"libpq" SHARED_OBJ_EXT ":libpq" SHARED_OBJ_EXT ".5:libpq" SHARED_OBJ_EXT ".4:libpq" SHARED_OBJ_EXT ".3";
#endif

/*virtual */
void pgAPI::LoadAPI()
{
	this->PQconnectStart = (PQconnectStart_t)::dlsym(m_hLibrary, "PQconnectStart"); // SALibraryFuncionAssert(this->PQconnectStart != NULL, _TSA("PQconnectStart"));
	this->PQconnectPoll = (PQconnectPoll_t)::dlsym(m_hLibrary, "PQconnectPoll"); // SALibraryFuncionAssert(this->PQconnectPoll != NULL, _TSA("PQconnectPoll"));
	this->PQconnectdb = (PQconnectdb_t)::dlsym(m_hLibrary, "PQconnectdb"); SALibraryFuncionAssert(this->PQconnectdb != NULL, _TSA("PQconnectdb"));
	this->PQsetdbLogin = (PQsetdbLogin_t)::dlsym(m_hLibrary, "PQsetdbLogin"); SALibraryFuncionAssert(this->PQsetdbLogin != NULL, _TSA("PQsetdbLogin"));
	this->PQfinish = (PQfinish_t)::dlsym(m_hLibrary, "PQfinish"); SALibraryFuncionAssert(this->PQfinish != NULL, _TSA("PQfinish"));
	this->PQconndefaults = (PQconndefaults_t)::dlsym(m_hLibrary, "PQconndefaults"); SALibraryFuncionAssert(this->PQconndefaults != NULL, _TSA("PQconndefaults"));
	this->PQconninfoFree = (PQconninfoFree_t)::dlsym(m_hLibrary, "PQconninfoFree"); SALibraryFuncionAssert(this->PQconninfoFree != NULL, _TSA("PQconninfoFree"));
	this->PQresetStart = (PQresetStart_t)::dlsym(m_hLibrary, "PQresetStart"); // SALibraryFuncionAssert(this->PQresetStart != NULL, _TSA("PQresetStart"));
	this->PQresetPoll = (PQresetPoll_t)::dlsym(m_hLibrary, "PQresetPoll"); // SALibraryFuncionAssert(this->PQresetPoll != NULL, _TSA("PQresetPoll"));
	this->PQreset = (PQreset_t)::dlsym(m_hLibrary, "PQreset"); SALibraryFuncionAssert(this->PQreset != NULL, _TSA("PQreset"));
	this->PQrequestCancel = (PQrequestCancel_t)::dlsym(m_hLibrary, "PQrequestCancel"); SALibraryFuncionAssert(this->PQrequestCancel != NULL, _TSA("PQrequestCancel"));
	this->PQgetCancel = (PQgetCancel_t)::dlsym(m_hLibrary, "PQgetCancel");
	this->PQfreeCancel = (PQfreeCancel_t)::dlsym(m_hLibrary, "PQfreeCancel");
	this->PQcancel = (PQcancel_t)::dlsym(m_hLibrary, "PQcancel");
	this->PQserverVersion = (PQserverVersion_t)::dlsym(m_hLibrary, "PQserverVersion");
	this->PQdb = (PQdb_t)::dlsym(m_hLibrary, "PQdb"); SALibraryFuncionAssert(this->PQdb != NULL, _TSA("PQdb"));
	this->PQuser = (PQuser_t)::dlsym(m_hLibrary, "PQuser"); SALibraryFuncionAssert(this->PQuser != NULL, _TSA("PQuser"));
	this->PQpass = (PQpass_t)::dlsym(m_hLibrary, "PQpass"); SALibraryFuncionAssert(this->PQpass != NULL, _TSA("PQpass"));
	this->PQhost = (PQhost_t)::dlsym(m_hLibrary, "PQhost"); SALibraryFuncionAssert(this->PQhost != NULL, _TSA("PQhost"));
	this->PQport = (PQport_t)::dlsym(m_hLibrary, "PQport"); SALibraryFuncionAssert(this->PQport != NULL, _TSA("PQport"));
	this->PQtty = (PQtty_t)::dlsym(m_hLibrary, "PQtty"); SALibraryFuncionAssert(this->PQtty != NULL, _TSA("PQtty"));
	this->PQoptions = (PQoptions_t)::dlsym(m_hLibrary, "PQoptions"); SALibraryFuncionAssert(this->PQoptions != NULL, _TSA("PQoptions"));
	this->PQstatus = (PQstatus_t)::dlsym(m_hLibrary, "PQstatus"); SALibraryFuncionAssert(this->PQstatus != NULL, _TSA("PQstatus"));
	this->PQerrorMessage = (PQerrorMessage_t)::dlsym(m_hLibrary, "PQerrorMessage"); SALibraryFuncionAssert(this->PQerrorMessage != NULL, _TSA("PQerrorMessage"));
	this->PQsocket = (PQsocket_t)::dlsym(m_hLibrary, "PQsocket"); SALibraryFuncionAssert(this->PQsocket != NULL, _TSA("PQsocket"));
	this->PQbackendPID = (PQbackendPID_t)::dlsym(m_hLibrary, "PQbackendPID"); SALibraryFuncionAssert(this->PQbackendPID != NULL, _TSA("PQbackendPID"));
	this->PQclientEncoding = (PQclientEncoding_t)::dlsym(m_hLibrary, "PQclientEncoding"); SALibraryFuncionAssert(this->PQclientEncoding != NULL, _TSA("PQclientEncoding"));
	this->PQsetClientEncoding = (PQsetClientEncoding_t)::dlsym(m_hLibrary, "PQsetClientEncoding"); // SALibraryFuncionAssert(this->PQsetClientEncoding != NULL, _TSA("PQsetClientEncoding"));
#ifdef USE_SSL
	this->PQgetssl = (PQgetssl_t)::dlsym(m_hLibrary, "PQgetssl"); SALibraryFuncionAssert(this->PQgetssl != NULL, _TSA("PQgetssl"));
#endif
	this->PQtrace = (PQtrace_t)::dlsym(m_hLibrary, "PQtrace"); SALibraryFuncionAssert(this->PQtrace != NULL, _TSA("PQtrace"));
	this->PQuntrace = (PQuntrace_t)::dlsym(m_hLibrary, "PQuntrace"); SALibraryFuncionAssert(this->PQuntrace != NULL, _TSA("PQuntrace"));
	this->PQsetNoticeProcessor = (PQsetNoticeProcessor_t)::dlsym(m_hLibrary, "PQsetNoticeProcessor"); SALibraryFuncionAssert(this->PQsetNoticeProcessor != NULL, _TSA("PQsetNoticeProcessor"));
	this->PQexec = (PQexec_t)::dlsym(m_hLibrary, "PQexec"); SALibraryFuncionAssert(this->PQexec != NULL, _TSA("PQexec"));
	this->PQnotifies = (PQnotifies_t)::dlsym(m_hLibrary, "PQnotifies"); SALibraryFuncionAssert(this->PQnotifies != NULL, _TSA("PQnotifies"));
	this->PQsendQuery = (PQsendQuery_t)::dlsym(m_hLibrary, "PQsendQuery"); SALibraryFuncionAssert(this->PQsendQuery != NULL, _TSA("PQsendQuery"));
	this->PQgetResult = (PQgetResult_t)::dlsym(m_hLibrary, "PQgetResult"); SALibraryFuncionAssert(this->PQgetResult != NULL, _TSA("PQgetResult"));
	this->PQisBusy = (PQisBusy_t)::dlsym(m_hLibrary, "PQisBusy"); SALibraryFuncionAssert(this->PQisBusy != NULL, _TSA("PQisBusy"));
	this->PQconsumeInput = (PQconsumeInput_t)::dlsym(m_hLibrary, "PQconsumeInput"); SALibraryFuncionAssert(this->PQconsumeInput != NULL, _TSA("PQconsumeInput"));
	this->PQgetline = (PQgetline_t)::dlsym(m_hLibrary, "PQgetline"); SALibraryFuncionAssert(this->PQgetline != NULL, _TSA("PQgetline"));
	this->PQputline = (PQputline_t)::dlsym(m_hLibrary, "PQputline"); SALibraryFuncionAssert(this->PQputline != NULL, _TSA("PQputline"));
	this->PQgetlineAsync = (PQgetlineAsync_t)::dlsym(m_hLibrary, "PQgetlineAsync"); SALibraryFuncionAssert(this->PQgetlineAsync != NULL, _TSA("PQgetlineAsync"));
	this->PQputnbytes = (PQputnbytes_t)::dlsym(m_hLibrary, "PQputnbytes"); SALibraryFuncionAssert(this->PQputnbytes != NULL, _TSA("PQputnbytes"));
	this->PQendcopy = (PQendcopy_t)::dlsym(m_hLibrary, "PQendcopy"); SALibraryFuncionAssert(this->PQendcopy != NULL, _TSA("PQendcopy"));
	this->PQsetnonblocking = (PQsetnonblocking_t)::dlsym(m_hLibrary, "PQsetnonblocking"); // SALibraryFuncionAssert(this->PQsetnonblocking != NULL, _TSA("PQsetnonblocking"));
	this->PQisnonblocking = (PQisnonblocking_t)::dlsym(m_hLibrary, "PQisnonblocking"); // SALibraryFuncionAssert(this->PQisnonblocking != NULL, _TSA("PQisnonblocking"));
	this->PQflush = (PQflush_t)::dlsym(m_hLibrary, "PQflush"); // SALibraryFuncionAssert(this->PQflush != NULL, _TSA("PQflush"));
	this->PQfn = (PQfn_t)::dlsym(m_hLibrary, "PQfn"); SALibraryFuncionAssert(this->PQfn != NULL, _TSA("PQfn"));
	this->PQresultStatus = (PQresultStatus_t)::dlsym(m_hLibrary, "PQresultStatus"); SALibraryFuncionAssert(this->PQresultStatus != NULL, _TSA("PQresultStatus"));
	this->PQresStatus = (PQresStatus_t)::dlsym(m_hLibrary, "PQresStatus"); SALibraryFuncionAssert(this->PQresStatus != NULL, _TSA("PQresStatus"));
	this->PQresultErrorMessage = (PQresultErrorMessage_t)::dlsym(m_hLibrary, "PQresultErrorMessage"); SALibraryFuncionAssert(this->PQresultErrorMessage != NULL, _TSA("PQresultErrorMessage"));
	this->PQntuples = (PQntuples_t)::dlsym(m_hLibrary, "PQntuples"); SALibraryFuncionAssert(this->PQntuples != NULL, _TSA("PQntuples"));
	this->PQnfields = (PQnfields_t)::dlsym(m_hLibrary, "PQnfields"); SALibraryFuncionAssert(this->PQnfields != NULL, _TSA("PQnfields"));
	this->PQbinaryTuples = (PQbinaryTuples_t)::dlsym(m_hLibrary, "PQbinaryTuples"); SALibraryFuncionAssert(this->PQbinaryTuples != NULL, _TSA("PQbinaryTuples"));
	this->PQfname = (PQfname_t)::dlsym(m_hLibrary, "PQfname"); SALibraryFuncionAssert(this->PQfname != NULL, _TSA("PQfname"));
	this->PQfnumber = (PQfnumber_t)::dlsym(m_hLibrary, "PQfnumber"); SALibraryFuncionAssert(this->PQfnumber != NULL, _TSA("PQfnumber"));
	this->PQfformat = (PQfformat_t)::dlsym(m_hLibrary, "PQfformat"); // SALibraryFuncionAssert(this->PQfformat != NULL, _TSA("PQfformat"));
	this->PQftype = (PQftype_t)::dlsym(m_hLibrary, "PQftype"); SALibraryFuncionAssert(this->PQftype != NULL, _TSA("PQftype"));
	this->PQfsize = (PQfsize_t)::dlsym(m_hLibrary, "PQfsize"); SALibraryFuncionAssert(this->PQfsize != NULL, _TSA("PQfsize"));
	this->PQfmod = (PQfmod_t)::dlsym(m_hLibrary, "PQfmod"); SALibraryFuncionAssert(this->PQfmod != NULL, _TSA("PQfmod"));
	this->PQcmdStatus = (PQcmdStatus_t)::dlsym(m_hLibrary, "PQcmdStatus"); SALibraryFuncionAssert(this->PQcmdStatus != NULL, _TSA("PQcmdStatus"));
	this->PQoidStatus = (PQoidStatus_t)::dlsym(m_hLibrary, "PQoidStatus"); SALibraryFuncionAssert(this->PQoidStatus != NULL, _TSA("PQoidStatus"));
	this->PQoidValue = (PQoidValue_t)::dlsym(m_hLibrary, "PQoidValue"); SALibraryFuncionAssert(this->PQoidValue != NULL, _TSA("PQoidValue"));
	this->PQcmdTuples = (PQcmdTuples_t)::dlsym(m_hLibrary, "PQcmdTuples"); SALibraryFuncionAssert(this->PQcmdTuples != NULL, _TSA("PQcmdTuples"));
	this->PQgetvalue = (PQgetvalue_t)::dlsym(m_hLibrary, "PQgetvalue"); SALibraryFuncionAssert(this->PQgetvalue != NULL, _TSA("PQgetvalue"));
	this->PQgetlength = (PQgetlength_t)::dlsym(m_hLibrary, "PQgetlength"); SALibraryFuncionAssert(this->PQgetlength != NULL, _TSA("PQgetlength"));
	this->PQgetisnull = (PQgetisnull_t)::dlsym(m_hLibrary, "PQgetisnull"); SALibraryFuncionAssert(this->PQgetisnull != NULL, _TSA("PQgetisnull"));
	this->PQclear = (PQclear_t)::dlsym(m_hLibrary, "PQclear"); SALibraryFuncionAssert(this->PQclear != NULL, _TSA("PQclear"));
	this->PQmakeEmptyPGresult = (PQmakeEmptyPGresult_t)::dlsym(m_hLibrary, "PQmakeEmptyPGresult"); SALibraryFuncionAssert(this->PQmakeEmptyPGresult != NULL, _TSA("PQmakeEmptyPGresult"));
	this->PQprint = (PQprint_t)::dlsym(m_hLibrary, "PQprint"); SALibraryFuncionAssert(this->PQprint != NULL, _TSA("PQprint"));
	this->PQdisplayTuples = (PQdisplayTuples_t)::dlsym(m_hLibrary, "PQdisplayTuples"); SALibraryFuncionAssert(this->PQdisplayTuples != NULL, _TSA("PQdisplayTuples"));
	this->PQprintTuples = (PQprintTuples_t)::dlsym(m_hLibrary, "PQprintTuples"); SALibraryFuncionAssert(this->PQprintTuples != NULL, _TSA("PQprintTuples"));
	this->lo_open = (lo_open_t)::dlsym(m_hLibrary, "lo_open"); SALibraryFuncionAssert(this->lo_open != NULL, _TSA("lo_open"));
	this->lo_close = (lo_close_t)::dlsym(m_hLibrary, "lo_close"); SALibraryFuncionAssert(this->lo_close != NULL, _TSA("lo_close"));
	this->lo_read = (lo_read_t)::dlsym(m_hLibrary, "lo_read"); SALibraryFuncionAssert(this->lo_read != NULL, _TSA("lo_read"));
	this->lo_write = (lo_write_t)::dlsym(m_hLibrary, "lo_write"); SALibraryFuncionAssert(this->lo_write != NULL, _TSA("lo_write"));
	this->lo_lseek = (lo_lseek_t)::dlsym(m_hLibrary, "lo_lseek"); SALibraryFuncionAssert(this->lo_lseek != NULL, _TSA("lo_lseek"));
	this->lo_creat = (lo_creat_t)::dlsym(m_hLibrary, "lo_creat"); SALibraryFuncionAssert(this->lo_creat != NULL, _TSA("lo_creat"));
	this->lo_tell = (lo_tell_t)::dlsym(m_hLibrary, "lo_tell"); SALibraryFuncionAssert(this->lo_tell != NULL, _TSA("lo_tell"));
	this->lo_unlink = (lo_unlink_t)::dlsym(m_hLibrary, "lo_unlink"); SALibraryFuncionAssert(this->lo_unlink != NULL, _TSA("lo_unlink"));
	this->lo_import = (lo_import_t)::dlsym(m_hLibrary, "lo_import"); SALibraryFuncionAssert(this->lo_import != NULL, _TSA("lo_import"));
	this->lo_export = (lo_export_t)::dlsym(m_hLibrary, "lo_export"); SALibraryFuncionAssert(this->lo_export != NULL, _TSA("lo_export"));
	this->PQmblen = (PQmblen_t)::dlsym(m_hLibrary, "PQmblen"); SALibraryFuncionAssert(this->PQmblen != NULL, _TSA("PQmblen"));
	this->PQenv2encoding = (PQenv2encoding_t)::dlsym(m_hLibrary, "PQenv2encoding"); SALibraryFuncionAssert(this->PQenv2encoding != NULL, _TSA("PQenv2encoding"));

	// new 3.7.12
	this->PQsetErrorVerbosity = (PQsetErrorVerbosity_t)::dlsym(m_hLibrary, "PQsetErrorVerbosity"); //SALibraryFuncionAssert(this->PQsetErrorVerbosity != NULL, _TSA("PQsetErrorVerbosity"));
	this->PQresultErrorField = (PQresultErrorField_t)::dlsym(m_hLibrary, "PQresultErrorField"); //SALibraryFuncionAssert(this->PQresultErrorField != NULL, _TSA("PQresultErrorField"));

	//escape
	this->PQescapeStringConn = (PQescapeStringConn_t)::dlsym(m_hLibrary, "PQescapeStringConn");
	this->PQescapeByteaConn = (PQescapeByteaConn_t)::dlsym(m_hLibrary, "PQescapeByteaConn");
	this->PQunescapeBytea = (PQunescapeBytea_t)::dlsym(m_hLibrary, "PQunescapeBytea");

	// These forms are deprecated!
	this->PQescapeString = (PQescapeString_t)::dlsym(m_hLibrary, "PQescapeString");
	this->PQescapeBytea = (PQescapeBytea_t)::dlsym(m_hLibrary, "PQescapeBytea");

	this->PQfreemem = (PQfreemem_t)::dlsym(m_hLibrary, "PQfreemem");

	this->PQputCopyData = (PQputCopyData_t)::dlsym(m_hLibrary, "PQputCopyData");;
	this->PQputCopyEnd = (PQputCopyEnd_t)::dlsym(m_hLibrary, "PQputCopyEnd");;
	this->PQgetCopyData = (PQgetCopyData_t)::dlsym(m_hLibrary, "PQgetCopyData");

	this->PQping = (PQping_t)::dlsym(m_hLibrary, "PQping");
	this->PQpingParams = (PQpingParams_t)::dlsym(m_hLibrary, "PQpingParams");

	this->pg_encoding_to_char = (pg_encoding_to_char_t)::dlsym(m_hLibrary, "pg_encoding_to_char");
}

/* virtual */
void pgAPI::InitializeClient(const SAOptions *pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("LIBPQ.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sPostgreSQLDLLNames;

			// load libmysqlclinet library
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

			LoadAPI();
		}
	}
}


/*virtual */
void pgAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		::dlclose(m_hLibrary);
		m_hLibrary = NULL;
	}
}

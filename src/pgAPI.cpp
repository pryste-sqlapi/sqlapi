// pgAPI.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <pgAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar *g_sPostgreSQLDLLNames = _TSA("libpq.dll;pq.dll");
#else
static const char* g_sPostgreSQLDLLNames =
#if defined(SQLAPI_OSX)
"libpq" SHARED_OBJ_EXT ":libpq.5" SHARED_OBJ_EXT;
#else
"libpq" SHARED_OBJ_EXT ":libpq" SHARED_OBJ_EXT ".5:libpq" SHARED_OBJ_EXT ".4:libpq" SHARED_OBJ_EXT ".3";
#endif
#endif


//////////////////////////////////////////////////////////////////////
// pgConnectionHandles Class
//////////////////////////////////////////////////////////////////////
pgConnectionHandles::pgConnectionHandles()
{
	conn = NULL;
}

//////////////////////////////////////////////////////////////////////
// pgCommandHandles Class
//////////////////////////////////////////////////////////////////////
pgCommandHandles::pgCommandHandles()
{
	res = NULL;
}

//////////////////////////////////////////////////////////////////////
// pgAPI Class
//////////////////////////////////////////////////////////////////////

/*virtual */
void pgAPI::LoadAPI()
{
	this->PQconnectStart = (PQconnectStart_t)SALoadLibraryFunction(m_hLibrary, "PQconnectStart");
	this->PQconnectPoll = (PQconnectPoll_t)SALoadLibraryFunction(m_hLibrary, "PQconnectPoll");
	this->PQconnectdb = (PQconnectdb_t)SALoadLibraryFunction(m_hLibrary, "PQconnectdb"); SALibraryFunctionAssert(this->PQconnectdb != NULL, _TSA("PQconnectdb"));
	this->PQsetdbLogin = (PQsetdbLogin_t)SALoadLibraryFunction(m_hLibrary, "PQsetdbLogin"); SALibraryFunctionAssert(this->PQsetdbLogin != NULL, _TSA("PQsetdbLogin"));
	this->PQfinish = (PQfinish_t)SALoadLibraryFunction(m_hLibrary, "PQfinish"); SALibraryFunctionAssert(this->PQfinish != NULL, _TSA("PQfinish"));
	this->PQconndefaults = (PQconndefaults_t)SALoadLibraryFunction(m_hLibrary, "PQconndefaults"); SALibraryFunctionAssert(this->PQconndefaults != NULL, _TSA("PQconndefaults"));
	this->PQconninfoFree = (PQconninfoFree_t)SALoadLibraryFunction(m_hLibrary, "PQconninfoFree"); SALibraryFunctionAssert(this->PQconninfoFree != NULL, _TSA("PQconninfoFree"));
	this->PQresetStart = (PQresetStart_t)SALoadLibraryFunction(m_hLibrary, "PQresetStart");
	this->PQresetPoll = (PQresetPoll_t)SALoadLibraryFunction(m_hLibrary, "PQresetPoll");
	this->PQreset = (PQreset_t)SALoadLibraryFunction(m_hLibrary, "PQreset"); SALibraryFunctionAssert(this->PQreset != NULL, _TSA("PQreset"));
	this->PQrequestCancel = (PQrequestCancel_t)SALoadLibraryFunction(m_hLibrary, "PQrequestCancel"); SALibraryFunctionAssert(this->PQrequestCancel != NULL, _TSA("PQrequestCancel"));
	this->PQgetCancel = (PQgetCancel_t)SALoadLibraryFunction(m_hLibrary, "PQgetCancel");
	this->PQfreeCancel = (PQfreeCancel_t)SALoadLibraryFunction(m_hLibrary, "PQfreeCancel");
	this->PQcancel = (PQcancel_t)SALoadLibraryFunction(m_hLibrary, "PQcancel");
	this->PQserverVersion = (PQserverVersion_t)SALoadLibraryFunction(m_hLibrary, "PQserverVersion");
	this->PQdb = (PQdb_t)SALoadLibraryFunction(m_hLibrary, "PQdb"); SALibraryFunctionAssert(this->PQdb != NULL, _TSA("PQdb"));
	this->PQuser = (PQuser_t)SALoadLibraryFunction(m_hLibrary, "PQuser"); SALibraryFunctionAssert(this->PQuser != NULL, _TSA("PQuser"));
	this->PQpass = (PQpass_t)SALoadLibraryFunction(m_hLibrary, "PQpass"); SALibraryFunctionAssert(this->PQpass != NULL, _TSA("PQpass"));
	this->PQhost = (PQhost_t)SALoadLibraryFunction(m_hLibrary, "PQhost"); SALibraryFunctionAssert(this->PQhost != NULL, _TSA("PQhost"));
	this->PQport = (PQport_t)SALoadLibraryFunction(m_hLibrary, "PQport"); SALibraryFunctionAssert(this->PQport != NULL, _TSA("PQport"));
	this->PQtty = (PQtty_t)SALoadLibraryFunction(m_hLibrary, "PQtty"); SALibraryFunctionAssert(this->PQtty != NULL, _TSA("PQtty"));
	this->PQoptions = (PQoptions_t)SALoadLibraryFunction(m_hLibrary, "PQoptions"); SALibraryFunctionAssert(this->PQoptions != NULL, _TSA("PQoptions"));
	this->PQstatus = (PQstatus_t)SALoadLibraryFunction(m_hLibrary, "PQstatus"); SALibraryFunctionAssert(this->PQstatus != NULL, _TSA("PQstatus"));
	this->PQerrorMessage = (PQerrorMessage_t)SALoadLibraryFunction(m_hLibrary, "PQerrorMessage"); SALibraryFunctionAssert(this->PQerrorMessage != NULL, _TSA("PQerrorMessage"));
	this->PQsocket = (PQsocket_t)SALoadLibraryFunction(m_hLibrary, "PQsocket"); SALibraryFunctionAssert(this->PQsocket != NULL, _TSA("PQsocket"));
	this->PQbackendPID = (PQbackendPID_t)SALoadLibraryFunction(m_hLibrary, "PQbackendPID"); SALibraryFunctionAssert(this->PQbackendPID != NULL, _TSA("PQbackendPID"));
	this->PQclientEncoding = (PQclientEncoding_t)SALoadLibraryFunction(m_hLibrary, "PQclientEncoding"); SALibraryFunctionAssert(this->PQclientEncoding != NULL, _TSA("PQclientEncoding"));
	this->PQsetClientEncoding = (PQsetClientEncoding_t)SALoadLibraryFunction(m_hLibrary, "PQsetClientEncoding");
#ifdef USE_SSL
	this->PQgetssl = (PQgetssl_t)SALoadLibraryFunction(m_hLibrary, "PQgetssl"); SALibraryFunctionAssert(this->PQgetssl != NULL, _TSA("PQgetssl"));
#endif
	this->PQtrace = (PQtrace_t)SALoadLibraryFunction(m_hLibrary, "PQtrace"); SALibraryFunctionAssert(this->PQtrace != NULL, _TSA("PQtrace"));
	this->PQuntrace = (PQuntrace_t)SALoadLibraryFunction(m_hLibrary, "PQuntrace"); SALibraryFunctionAssert(this->PQuntrace != NULL, _TSA("PQuntrace"));
	this->PQsetNoticeProcessor = (PQsetNoticeProcessor_t)SALoadLibraryFunction(m_hLibrary, "PQsetNoticeProcessor"); SALibraryFunctionAssert(this->PQsetNoticeProcessor != NULL, _TSA("PQsetNoticeProcessor"));
	this->PQexec = (PQexec_t)SALoadLibraryFunction(m_hLibrary, "PQexec"); SALibraryFunctionAssert(this->PQexec != NULL, _TSA("PQexec"));
	this->PQexecParams = (PQexecParams_t)SALoadLibraryFunction(m_hLibrary, "PQexecParams");
	this->PQprepare = (PQprepare_t)SALoadLibraryFunction(m_hLibrary, "PQprepare");
	this->PQexecPrepared = (PQexecPrepared_t)SALoadLibraryFunction(m_hLibrary, "PQexecPrepared");
	this->PQnotifies = (PQnotifies_t)SALoadLibraryFunction(m_hLibrary, "PQnotifies"); SALibraryFunctionAssert(this->PQnotifies != NULL, _TSA("PQnotifies"));
	this->PQsendQuery = (PQsendQuery_t)SALoadLibraryFunction(m_hLibrary, "PQsendQuery"); SALibraryFunctionAssert(this->PQsendQuery != NULL, _TSA("PQsendQuery"));
	this->PQgetResult = (PQgetResult_t)SALoadLibraryFunction(m_hLibrary, "PQgetResult"); SALibraryFunctionAssert(this->PQgetResult != NULL, _TSA("PQgetResult"));
	this->PQisBusy = (PQisBusy_t)SALoadLibraryFunction(m_hLibrary, "PQisBusy"); SALibraryFunctionAssert(this->PQisBusy != NULL, _TSA("PQisBusy"));
	this->PQconsumeInput = (PQconsumeInput_t)SALoadLibraryFunction(m_hLibrary, "PQconsumeInput"); SALibraryFunctionAssert(this->PQconsumeInput != NULL, _TSA("PQconsumeInput"));
	this->PQgetline = (PQgetline_t)SALoadLibraryFunction(m_hLibrary, "PQgetline"); SALibraryFunctionAssert(this->PQgetline != NULL, _TSA("PQgetline"));
	this->PQputline = (PQputline_t)SALoadLibraryFunction(m_hLibrary, "PQputline"); SALibraryFunctionAssert(this->PQputline != NULL, _TSA("PQputline"));
	this->PQgetlineAsync = (PQgetlineAsync_t)SALoadLibraryFunction(m_hLibrary, "PQgetlineAsync"); SALibraryFunctionAssert(this->PQgetlineAsync != NULL, _TSA("PQgetlineAsync"));
	this->PQputnbytes = (PQputnbytes_t)SALoadLibraryFunction(m_hLibrary, "PQputnbytes"); SALibraryFunctionAssert(this->PQputnbytes != NULL, _TSA("PQputnbytes"));
	this->PQendcopy = (PQendcopy_t)SALoadLibraryFunction(m_hLibrary, "PQendcopy"); SALibraryFunctionAssert(this->PQendcopy != NULL, _TSA("PQendcopy"));
	this->PQsetnonblocking = (PQsetnonblocking_t)SALoadLibraryFunction(m_hLibrary, "PQsetnonblocking");
	this->PQisnonblocking = (PQisnonblocking_t)SALoadLibraryFunction(m_hLibrary, "PQisnonblocking");
	this->PQflush = (PQflush_t)SALoadLibraryFunction(m_hLibrary, "PQflush");
	this->PQfn = (PQfn_t)SALoadLibraryFunction(m_hLibrary, "PQfn"); SALibraryFunctionAssert(this->PQfn != NULL, _TSA("PQfn"));
	this->PQresultStatus = (PQresultStatus_t)SALoadLibraryFunction(m_hLibrary, "PQresultStatus"); SALibraryFunctionAssert(this->PQresultStatus != NULL, _TSA("PQresultStatus"));
	this->PQresStatus = (PQresStatus_t)SALoadLibraryFunction(m_hLibrary, "PQresStatus"); SALibraryFunctionAssert(this->PQresStatus != NULL, _TSA("PQresStatus"));
	this->PQresultErrorMessage = (PQresultErrorMessage_t)SALoadLibraryFunction(m_hLibrary, "PQresultErrorMessage"); SALibraryFunctionAssert(this->PQresultErrorMessage != NULL, _TSA("PQresultErrorMessage"));
	this->PQntuples = (PQntuples_t)SALoadLibraryFunction(m_hLibrary, "PQntuples"); SALibraryFunctionAssert(this->PQntuples != NULL, _TSA("PQntuples"));
	this->PQnfields = (PQnfields_t)SALoadLibraryFunction(m_hLibrary, "PQnfields"); SALibraryFunctionAssert(this->PQnfields != NULL, _TSA("PQnfields"));
	this->PQbinaryTuples = (PQbinaryTuples_t)SALoadLibraryFunction(m_hLibrary, "PQbinaryTuples"); SALibraryFunctionAssert(this->PQbinaryTuples != NULL, _TSA("PQbinaryTuples"));
	this->PQfname = (PQfname_t)SALoadLibraryFunction(m_hLibrary, "PQfname"); SALibraryFunctionAssert(this->PQfname != NULL, _TSA("PQfname"));
	this->PQfnumber = (PQfnumber_t)SALoadLibraryFunction(m_hLibrary, "PQfnumber"); SALibraryFunctionAssert(this->PQfnumber != NULL, _TSA("PQfnumber"));
	this->PQfformat = (PQfformat_t)SALoadLibraryFunction(m_hLibrary, "PQfformat");
	this->PQftype = (PQftype_t)SALoadLibraryFunction(m_hLibrary, "PQftype"); SALibraryFunctionAssert(this->PQftype != NULL, _TSA("PQftype"));
	this->PQfsize = (PQfsize_t)SALoadLibraryFunction(m_hLibrary, "PQfsize"); SALibraryFunctionAssert(this->PQfsize != NULL, _TSA("PQfsize"));
	this->PQfmod = (PQfmod_t)SALoadLibraryFunction(m_hLibrary, "PQfmod"); SALibraryFunctionAssert(this->PQfmod != NULL, _TSA("PQfmod"));
	this->PQcmdStatus = (PQcmdStatus_t)SALoadLibraryFunction(m_hLibrary, "PQcmdStatus"); SALibraryFunctionAssert(this->PQcmdStatus != NULL, _TSA("PQcmdStatus"));
	this->PQoidStatus = (PQoidStatus_t)SALoadLibraryFunction(m_hLibrary, "PQoidStatus"); SALibraryFunctionAssert(this->PQoidStatus != NULL, _TSA("PQoidStatus"));
	this->PQoidValue = (PQoidValue_t)SALoadLibraryFunction(m_hLibrary, "PQoidValue"); SALibraryFunctionAssert(this->PQoidValue != NULL, _TSA("PQoidValue"));
	this->PQcmdTuples = (PQcmdTuples_t)SALoadLibraryFunction(m_hLibrary, "PQcmdTuples"); SALibraryFunctionAssert(this->PQcmdTuples != NULL, _TSA("PQcmdTuples"));
	this->PQgetvalue = (PQgetvalue_t)SALoadLibraryFunction(m_hLibrary, "PQgetvalue"); SALibraryFunctionAssert(this->PQgetvalue != NULL, _TSA("PQgetvalue"));
	this->PQgetlength = (PQgetlength_t)SALoadLibraryFunction(m_hLibrary, "PQgetlength"); SALibraryFunctionAssert(this->PQgetlength != NULL, _TSA("PQgetlength"));
	this->PQgetisnull = (PQgetisnull_t)SALoadLibraryFunction(m_hLibrary, "PQgetisnull"); SALibraryFunctionAssert(this->PQgetisnull != NULL, _TSA("PQgetisnull"));
	this->PQclear = (PQclear_t)SALoadLibraryFunction(m_hLibrary, "PQclear"); SALibraryFunctionAssert(this->PQclear != NULL, _TSA("PQclear"));
	this->PQmakeEmptyPGresult = (PQmakeEmptyPGresult_t)SALoadLibraryFunction(m_hLibrary, "PQmakeEmptyPGresult"); SALibraryFunctionAssert(this->PQmakeEmptyPGresult != NULL, _TSA("PQmakeEmptyPGresult"));
	this->PQprint = (PQprint_t)SALoadLibraryFunction(m_hLibrary, "PQprint"); SALibraryFunctionAssert(this->PQprint != NULL, _TSA("PQprint"));
	this->PQdisplayTuples = (PQdisplayTuples_t)SALoadLibraryFunction(m_hLibrary, "PQdisplayTuples"); SALibraryFunctionAssert(this->PQdisplayTuples != NULL, _TSA("PQdisplayTuples"));
	this->PQprintTuples = (PQprintTuples_t)SALoadLibraryFunction(m_hLibrary, "PQprintTuples"); SALibraryFunctionAssert(this->PQprintTuples != NULL, _TSA("PQprintTuples"));
	this->lo_open = (lo_open_t)SALoadLibraryFunction(m_hLibrary, "lo_open"); SALibraryFunctionAssert(this->lo_open != NULL, _TSA("lo_open"));
	this->lo_close = (lo_close_t)SALoadLibraryFunction(m_hLibrary, "lo_close"); SALibraryFunctionAssert(this->lo_close != NULL, _TSA("lo_close"));
	this->lo_read = (lo_read_t)SALoadLibraryFunction(m_hLibrary, "lo_read"); SALibraryFunctionAssert(this->lo_read != NULL, _TSA("lo_read"));
	this->lo_write = (lo_write_t)SALoadLibraryFunction(m_hLibrary, "lo_write"); SALibraryFunctionAssert(this->lo_write != NULL, _TSA("lo_write"));
	this->lo_lseek = (lo_lseek_t)SALoadLibraryFunction(m_hLibrary, "lo_lseek"); SALibraryFunctionAssert(this->lo_lseek != NULL, _TSA("lo_lseek"));
	this->lo_creat = (lo_creat_t)SALoadLibraryFunction(m_hLibrary, "lo_creat"); SALibraryFunctionAssert(this->lo_creat != NULL, _TSA("lo_creat"));
	this->lo_tell = (lo_tell_t)SALoadLibraryFunction(m_hLibrary, "lo_tell"); SALibraryFunctionAssert(this->lo_tell != NULL, _TSA("lo_tell"));
	this->lo_unlink = (lo_unlink_t)SALoadLibraryFunction(m_hLibrary, "lo_unlink"); SALibraryFunctionAssert(this->lo_unlink != NULL, _TSA("lo_unlink"));
	this->lo_import = (lo_import_t)SALoadLibraryFunction(m_hLibrary, "lo_import"); SALibraryFunctionAssert(this->lo_import != NULL, _TSA("lo_import"));
	this->lo_export = (lo_export_t)SALoadLibraryFunction(m_hLibrary, "lo_export"); SALibraryFunctionAssert(this->lo_export != NULL, _TSA("lo_export"));
	this->PQmblen = (PQmblen_t)SALoadLibraryFunction(m_hLibrary, "PQmblen"); SALibraryFunctionAssert(this->PQmblen != NULL, _TSA("PQmblen"));
	this->PQenv2encoding = (PQenv2encoding_t)SALoadLibraryFunction(m_hLibrary, "PQenv2encoding"); SALibraryFunctionAssert(this->PQenv2encoding != NULL, _TSA("PQenv2encoding"));

	// new 3.7.12
	this->PQsetErrorVerbosity = (PQsetErrorVerbosity_t)SALoadLibraryFunction(m_hLibrary, "PQsetErrorVerbosity");
	this->PQresultErrorField = (PQresultErrorField_t)SALoadLibraryFunction(m_hLibrary, "PQresultErrorField");

	//escape
	this->PQescapeStringConn = (PQescapeStringConn_t)SALoadLibraryFunction(m_hLibrary, "PQescapeStringConn");
	this->PQescapeByteaConn = (PQescapeByteaConn_t)SALoadLibraryFunction(m_hLibrary, "PQescapeByteaConn");
	this->PQunescapeBytea = (PQunescapeBytea_t)SALoadLibraryFunction(m_hLibrary, "PQunescapeBytea");

	// These forms are deprecated!
	this->PQescapeString = (PQescapeString_t)SALoadLibraryFunction(m_hLibrary, "PQescapeString");
	this->PQescapeBytea = (PQescapeBytea_t)SALoadLibraryFunction(m_hLibrary, "PQescapeBytea");

	this->PQfreemem = (PQfreemem_t)SALoadLibraryFunction(m_hLibrary, "PQfreemem");

	this->PQputCopyData = (PQputCopyData_t)SALoadLibraryFunction(m_hLibrary, "PQputCopyData");
	this->PQputCopyEnd = (PQputCopyEnd_t)SALoadLibraryFunction(m_hLibrary, "PQputCopyEnd");
	this->PQgetCopyData = (PQgetCopyData_t)SALoadLibraryFunction(m_hLibrary, "PQgetCopyData");

	this->PQping = (PQping_t)SALoadLibraryFunction(m_hLibrary, "PQping");
	this->PQpingParams = (PQpingParams_t)SALoadLibraryFunction(m_hLibrary, "PQpingParams");

	this->pg_encoding_to_char = (pg_encoding_to_char_t)SALoadLibraryFunction(m_hLibrary, "pg_encoding_to_char");

	this->PQtransactionStatus = (PQtransactionStatus_t)SALoadLibraryFunction(m_hLibrary, "PQtransactionStatus");

	this->PQcancelCreate = (PQcancelCreate_t)SALoadLibraryFunction(m_hLibrary, "PQcancelCreate");
	this->PQcancelBlocking = (PQcancelBlocking_t)SALoadLibraryFunction(m_hLibrary, "PQcancelBlocking");
	this->PQcancelErrorMessage = (PQcancelErrorMessage_t)SALoadLibraryFunction(m_hLibrary, "PQcancelErrorMessage");
	this->PQcancelFinish = (PQcancelFinish_t)SALoadLibraryFunction(m_hLibrary, "PQcancelFinish");
}

/*virtual */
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

			// load LIBPQ library
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName, RTLD_LAZY);
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

			LoadAPI();

#ifdef SQLAPI_WINDOWS
			try
			{
				m_nDLLVersionLoaded = ::SAGetFileVersionFromString(sLibName);
			}
			catch (SAException &)
			{
				m_nDLLVersionLoaded = 0l;	// No resources found in the DLL
			}
#endif
		}
	}
}

/*virtual */
void pgAPI::UnInitializeClient(const SAPI *pSAPI, const SAOptions* /*pOptions*/)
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

pgAPI::pgAPI()
{
	m_hLibrary = NULL;

	ResetAPI();
}

/*virtual */
int pgAPI::GetClientVersion() const
{
	return m_nDLLVersionLoaded;
}

void pgAPI::Check(PGresult* res)
{
	Check(SAString(), res);
}

void pgAPI::Check(const SAString& sCommandText, PGresult* res)
{
	int nErr = this->PQresultStatus(res);

	if (!(nErr == PGRES_COMMAND_OK || nErr == PGRES_TUPLES_OK ||
		nErr == PGRES_SINGLE_TUPLE || nErr == PGRES_NONFATAL_ERROR))
	{
		SAString sMsg, sCod(_TSA("???"));
		if (res)
		{
#ifdef SA_UNICODE_WITH_UTF8
			sMsg.SetUTF8Chars(this->PQresultErrorMessage(res));
			if (NULL != this->PQresultErrorField)
				sCod.SetUTF8Chars(this->PQresultErrorField(res, PG_DIAG_SQLSTATE));
#else
			sMsg = SAString(this->PQresultErrorMessage(res));
			if (NULL != this->PQresultErrorField)
				sCod = SAString(this->PQresultErrorField(res, PG_DIAG_SQLSTATE));
#endif
		}
		else
			sMsg.Format(_TSA("Unknown error(%d) occurred"), nErr);

		throw SAException(SA_DBMS_API_Error, nErr, sCommandText, -1, _TSA("%") SA_FMT_STR _TSA(" %") SA_FMT_STR,
			(const SAChar*)sCod, (const SAChar*)sMsg);
	}
}

void pgAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_PGSQL
	this->PQconnectStart = ::PQconnectStart;
	this->PQconnectPoll = ::PQconnectPoll;
	this->PQconnectdb = ::PQconnectdb;
	this->PQsetdbLogin = ::PQsetdbLogin;
	this->PQfinish = ::PQfinish;
	this->PQconndefaults = ::PQconndefaults;
	this->PQconninfoFree = ::PQconninfoFree;
	this->PQresetStart = ::PQresetStart;
	this->PQresetPoll = ::PQresetPoll;
	this->PQreset = ::PQreset;
	this->PQrequestCancel = ::PQrequestCancel;
	this->PQgetCancel = ::PQgetCancel;
	this->PQfreeCancel = ::PQfreeCancel;
	this->PQcancel = ::PQcancel;
	this->PQserverVersion = ::PQserverVersion;
	this->PQdb = ::PQdb;
	this->PQuser = ::PQuser;
	this->PQpass = ::PQpass;
	this->PQhost = ::PQhost;
	this->PQport = ::PQport;
	this->PQtty = ::PQtty;
	this->PQoptions = ::PQoptions;
	this->PQstatus = ::PQstatus;
	this->PQerrorMessage = ::PQerrorMessage;
	this->PQsocket = ::PQsocket;
	this->PQbackendPID = ::PQbackendPID;
	this->PQclientEncoding = ::PQclientEncoding;
	this->PQsetClientEncoding = ::PQsetClientEncoding;
#ifdef USE_SSL
	this->PQgetssl = ::PQgetssl;
#endif
	this->PQtrace = ::PQtrace;
	this->PQuntrace = ::PQuntrace;
	this->PQsetNoticeProcessor = ::PQsetNoticeProcessor;
	this->PQexec = ::PQexec;
	this->PQexecParams = ::PQexecParams;
	this->PQprepare = ::PQprepare;
	this->PQexecPrepared = ::PQexecPrepared;
	this->PQnotifies = ::PQnotifies;
	this->PQsendQuery = ::PQsendQuery;
	this->PQgetResult = ::PQgetResult;
	this->PQisBusy = ::PQisBusy;
	this->PQconsumeInput = ::PQconsumeInput;
	this->PQgetline = ::PQgetline;
	this->PQputline = ::PQputline;
	this->PQgetlineAsync = ::PQgetlineAsync;
	this->PQputnbytes = ::PQputnbytes;
	this->PQendcopy = ::PQendcopy;
	this->PQsetnonblocking = ::PQsetnonblocking;
	this->PQisnonblocking = ::PQisnonblocking;
	this->PQflush = ::PQflush;
	this->PQfn = ::PQfn;
	this->PQresultStatus = ::PQresultStatus;
	this->PQresStatus = ::PQresStatus;
	this->PQresultErrorMessage = ::PQresultErrorMessage;
	this->PQntuples = ::PQntuples;
	this->PQnfields = ::PQnfields;
	this->PQbinaryTuples = ::PQbinaryTuples;
	this->PQfname = ::PQfname;
	this->PQfnumber = ::PQfnumber;
	this->PQfformat = ::PQfformat;
	this->PQftype = ::PQftype;
	this->PQfsize = ::PQfsize;
	this->PQfmod = ::PQfmod;
	this->PQcmdStatus = ::PQcmdStatus;
	this->PQoidStatus = ::PQoidStatus;
	this->PQoidValue = ::PQoidValue;
	this->PQcmdTuples = ::PQcmdTuples;
	this->PQgetvalue = ::PQgetvalue;
	this->PQgetlength = ::PQgetlength;
	this->PQgetisnull = ::PQgetisnull;
	this->PQclear = ::PQclear;
	this->PQmakeEmptyPGresult = ::PQmakeEmptyPGresult;
	this->PQprint = ::PQprint;
	this->PQdisplayTuples = ::PQdisplayTuples;
	this->PQprintTuples = ::PQprintTuples;
	this->lo_open = ::lo_open;
	this->lo_close = ::lo_close;
	this->lo_read = ::lo_read;
	this->lo_write = ::lo_write;
	this->lo_lseek = ::lo_lseek;
	this->lo_creat = ::lo_creat;
	this->lo_tell = ::lo_tell;
	this->lo_unlink = ::lo_unlink;
	this->lo_import = ::lo_import;
	this->lo_export = ::lo_export;
	this->PQmblen = ::PQmblen;
	this->PQenv2encoding = ::PQenv2encoding;

	// new 3.7.12
	this->PQsetErrorVerbosity = ::PQsetErrorVerbosity;
	this->PQresultErrorField = ::PQresultErrorField;

	//escape
	this->PQescapeStringConn = ::PQescapeStringConn;
	this->PQescapeByteaConn = ::PQescapeByteaConn;
	this->PQunescapeBytea = ::PQunescapeBytea;

	// These forms are deprecated!
	this->PQescapeString = ::PQescapeString;
	this->PQescapeBytea = ::PQescapeBytea;

	this->PQfreemem = ::PQfreemem;

	this->PQputCopyData = ::PQputCopyData;
	this->PQputCopyEnd = ::PQputCopyEnd;
	this->PQgetCopyData = ::PQgetCopyData;

	this->PQping = ::PQping;
	this->PQpingParams = ::PQpingParams;

	this->pg_encoding_to_char = ::pg_encoding_to_char;

	this->PQtransactionStatus = ::PQtransactionStatus;

	this->PQcancelCreate = ::PQcancelCreate;
	this->PQcancelBlocking = ::PQcancelBlocking;
	this->PQcancelErrorMessage = ::PQcancelErrorMessage;
	this->PQcancelFinish = ::PQcancelFinish;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_PGSQL
}

void pgAPI::InitEnv(const SAConnection* /*pCon*/)
{
}

void pgAPI::UnInitEnv()
{
}

void pgAPI::ResetAPI()
{
	m_nDLLVersionLoaded = 0l;

	this->PQconnectStart = NULL;
	this->PQconnectPoll = NULL;
	this->PQconnectdb = NULL;
	this->PQsetdbLogin = NULL;
	this->PQfinish = NULL;
	this->PQconndefaults = NULL;
	this->PQconninfoFree = NULL;
	this->PQresetStart = NULL;
	this->PQresetPoll = NULL;
	this->PQreset = NULL;
	this->PQrequestCancel = NULL;
	this->PQgetCancel = NULL;
	this->PQfreeCancel = NULL;
	this->PQcancel = NULL;
	this->PQserverVersion = NULL;
	this->PQdb = NULL;
	this->PQuser = NULL;
	this->PQpass = NULL;
	this->PQhost = NULL;
	this->PQport = NULL;
	this->PQtty = NULL;
	this->PQoptions = NULL;
	this->PQstatus = NULL;
	this->PQerrorMessage = NULL;
	this->PQsocket = NULL;
	this->PQbackendPID = NULL;
	this->PQclientEncoding = NULL;
	this->PQsetClientEncoding = NULL;
#ifdef USE_SSL
	this->PQgetssl = NULL;
#endif
	this->PQtrace = NULL;
	this->PQuntrace = NULL;
	this->PQsetNoticeProcessor = NULL;
	this->PQexec = NULL;
	this->PQexecParams = NULL;
	this->PQprepare = NULL;
	this->PQexecPrepared = NULL;
	this->PQnotifies = NULL;
	this->PQsendQuery = NULL;
	this->PQgetResult = NULL;
	this->PQisBusy = NULL;
	this->PQconsumeInput = NULL;
	this->PQgetline = NULL;
	this->PQputline = NULL;
	this->PQgetlineAsync = NULL;
	this->PQputnbytes = NULL;
	this->PQendcopy = NULL;
	this->PQsetnonblocking = NULL;
	this->PQisnonblocking = NULL;
	this->PQflush = NULL;
	this->PQfn = NULL;
	this->PQresultStatus = NULL;
	this->PQresStatus = NULL;
	this->PQresultErrorMessage = NULL;
	this->PQntuples = NULL;
	this->PQnfields = NULL;
	this->PQbinaryTuples = NULL;
	this->PQfname = NULL;
	this->PQfnumber = NULL;
	this->PQfformat = NULL;
	this->PQftype = NULL;
	this->PQfsize = NULL;
	this->PQfmod = NULL;
	this->PQcmdStatus = NULL;
	this->PQoidStatus = NULL;
	this->PQoidValue = NULL;
	this->PQcmdTuples = NULL;
	this->PQgetvalue = NULL;
	this->PQgetlength = NULL;
	this->PQgetisnull = NULL;
	this->PQclear = NULL;
	this->PQmakeEmptyPGresult = NULL;
	this->PQprint = NULL;
	this->PQdisplayTuples = NULL;
	this->PQprintTuples = NULL;
	this->lo_open = NULL;
	this->lo_close = NULL;
	this->lo_read = NULL;
	this->lo_write = NULL;
	this->lo_lseek = NULL;
	this->lo_creat = NULL;
	this->lo_tell = NULL;
	this->lo_unlink = NULL;
	this->lo_import = NULL;
	this->lo_export = NULL;
	this->PQmblen = NULL;
	this->PQenv2encoding = NULL;

	// new
	this->PQsetErrorVerbosity = NULL;
	this->PQresultErrorField = NULL;

	//escape
	this->PQescapeStringConn = NULL;
	this->PQescapeByteaConn = NULL;
	this->PQunescapeBytea = NULL;

	// These forms are deprecated
	this->PQescapeString = NULL;
	this->PQescapeBytea = NULL;

	this->PQfreemem = NULL;

	this->PQputCopyData = NULL;
	this->PQputCopyEnd = NULL;
	this->PQgetCopyData = NULL;

	this->PQping = NULL;
	this->PQpingParams = NULL;

	this->pg_encoding_to_char = NULL;

	this->PQtransactionStatus = NULL;

	this->PQcancelCreate = NULL;
	this->PQcancelBlocking = NULL;
	this->PQcancelErrorMessage = NULL;
	this->PQcancelFinish = NULL;
}

#define VAL(CH)			((CH) - '0')
#define DIG(VAL)		((VAL) + '0')

void* pgAPI::string2byte(const char* szInputText, size_t& nOutBufLen)
{
	if (NULL != this->PQunescapeBytea)
	{
		const unsigned char* szFrom = (const unsigned char*)szInputText;
		unsigned char* rval = this->PQunescapeBytea(szFrom, &nOutBufLen);
		return rval;
	}

	char* tp = (char*)szInputText;

	for (nOutBufLen = 0; *tp != '\0'; nOutBufLen++)
	{
		if (*tp++ == '\\')
		{
			if (*tp == '\\')
				tp++;
			else if (!isdigit((unsigned char)*tp++)
				|| !isdigit((unsigned char)*tp++)
				|| !isdigit((unsigned char)*tp++))
				throw SAException(SA_Library_Error, -1, -1, _TSA("Bad input string for type bytea"));
		}
	}

	tp = (char*)szInputText;
	void* result = sa_malloc(nOutBufLen);
	char* rp = (char*)result;
	int byte;

	while (*tp != '\0')
	{
		if (*tp != '\\' || *++tp == '\\')
			*rp++ = *tp++;
		else
		{
			byte = VAL(*tp++);
			byte <<= 3;
			byte += VAL(*tp++);
			byte <<= 3;
			*rp++ = (char)(byte + VAL(*tp++));
		}
	}

	return result;
}


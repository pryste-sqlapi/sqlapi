#include "osdep.h"
#include "ISAClient.h"
#include <locale.h>

#ifdef SQLAPI_odbcClient
#include "odbcClient.h"
static IodbcClient odbcClient;	// ODBC client
#endif
#ifdef SQLAPI_oraClient
#include "oraClient.h"
static IoraClient oraClient;	// Oracle client
#endif
#ifdef SQLAPI_ssClient
#include "ssClient.h"
static IssClient ssClient;		// Microsoft SQL Server client
#endif
#ifdef SQLAPI_ibClient
#include "ibClient.h"
static IibClient ibClient;		// InterBase client
#endif
#ifdef SQLAPI_sbClient
#include "sbClient.h"
static IsbClient sbClient;		// Centura SqlBase client
#endif
#ifdef SQLAPI_db2Client
#include "db2Client.h"
static Idb2Client db2Client;	// DB2 client
#endif
#ifdef SQLAPI_infClient
#include "infClient.h"
static IinfClient infClient;	// Informix client
#endif
#ifdef SQLAPI_sybClient
#include "sybClient.h"
static IsybClient sybClient;	// Sybase client
#endif
#ifdef SQLAPI_myClient
#include "myClient.h"
static ImyClient myClient;	// MySQL client
#endif
#ifdef SQLAPI_pgClient
#include "pgClient.h"
static IpgClient pgClient;	// PostgreSQL client
#endif
#ifdef SQLAPI_slClient
#include "sl3Client.h"
static Isl3Client slClient;	// SQLite client
#endif
#ifdef SQLAPI_asaClient
#include "asaClient.h"
static IasaClient asaClient;	// SQL Anywhere client
#endif
#ifdef SQLAPI_cubeSqlClient
#include "cubeSqlClient.h"
static IcubeSqlClient cubeSqlClient;	// CubeSQL client
#endif
#ifdef SQLAPI_duckdbClient
#include "duckdbClient.h"
static IduckdbClient duckdbClient;	// duckdb client
#endif
#ifdef SQLAPI_mdbClient
#include "mdbClient.h"
static ImdbClient mdbClient;	// MariaDB client
#endif
#ifdef SQLAPI_oledbClient
#include "oledbClient.h"
static IoledbClient oledbClient;	// OLEDB client
#endif

static ISAClient* stat_SAClients[] =
{
	NULL,
#ifdef SQLAPI_odbcClient
	& odbcClient,
#else
	NULL,
#endif
#ifdef SQLAPI_oraClient
	& oraClient,
#else
	NULL,
#endif
#ifdef SQLAPI_ssClient
	& ssClient,
#else
	NULL,
#endif
#ifdef SQLAPI_ibClient
	& ibClient,
#else
	NULL,
#endif
#ifdef SQLAPI_sbClient
	& sbClient,
#else
	NULL,
#endif
#ifdef SQLAPI_db2Client
	& db2Client,
#else
	NULL,
#endif
#ifdef SQLAPI_infClient
	& infClient,
#else
	NULL,
#endif
#ifdef SQLAPI_sybClient
	& sybClient,
#else
	NULL,
#endif
#ifdef SQLAPI_myClient
	& myClient,
#else
	NULL,
#endif
#ifdef SQLAPI_pgClient
	& pgClient,
#else
	NULL,
#endif
#ifdef SQLAPI_slClient
	& slClient,
#else
	NULL,
#endif
#ifdef SQLAPI_asaClient
	& asaClient,
#else
	NULL,
#endif
#ifdef SQLAPI_cubeSqlClient
	& cubeSqlClient,
#else
	NULL,
#endif
	#ifdef SQLAPI_duckdbClient
	& duckdbClient,
#else
	NULL,
#endif
#ifdef SQLAPI_mdbClient
	& mdbClient,
#else
	NULL,
#endif
#ifdef SQLAPI_oledbClient
	& oledbClient,
#else
	NULL,
#endif
};

struct sa_Connections
{
	SAConnection* pConnection;
	ISAConnection* pISAConnection;
	sa_Connections* Next;
};

struct sa_Commands
{
	SACommand* pCommand;
	ISACursor* pISACursor;
	sa_Commands* Next;
};

#if !defined(SA_NO_TRIAL)

const SAChar* sTrialText =
_TSA("Thank you for trying SQLAPI++ Library.\n")
_TSA("\n")
_TSA("This version is for evaluation purpose only.\n")
_TSA("You can register SQLAPI++ using online registration service.\n")
_TSA("\n")
_TSA("For additional information visit:\n")
_TSA("    SQLAPI++ Home (http://www.sqlapi.com)\n")
_TSA("For help on using the Library e-mail to:\n")
_TSA("    howto@sqlapi.com");

const SAChar* sTrialCaption =
_TSA("SQLAPI++ Registration Reminder");

static void CheckTrial()
{
#ifdef SA_TIME_LIMITED_TRIAL
	SADateTime dtValid(2002, 4, 4, 0, 0, 0);
	time_t valid = mktime(&dtValid.operator tm & ());

	time_t now;
	time(&now);

	if (now < valid)
		return;
#endif

	static bool bCheckedTrial = false;
	if (!bCheckedTrial)
	{
#ifdef SQLAPI_WINDOWS
		::MessageBox(NULL,
			sTrialText,
			sTrialCaption, 0);
		bCheckedTrial = true;
#else	// never set bCheckedTrial = true; in Linux/Unix
		srand((unsigned)time(NULL));
		int nRand = rand();
		if (nRand % 5 == 0)
			SAException::throwUserException(-1, _TSA("Trial version exception:\n%") SA_FMT_STR, sTrialText);
		SAString s(sTrialText);
		sa_tprintf(_TSA("%") SA_FMT_STR _TSA("\n\n"), (const SAChar*)s);
#endif	// SQLAPI_WINDOWS
	}
}

#endif	// !defined(SA_NO_TRIAL)

//////////////////////////////////////////////////////////////////////
// SAGlobals Class
//////////////////////////////////////////////////////////////////////

/*! \class SAGlobals
We use class to avoid namespace using
*/

/*!
This function sets the way the Library resources freed.

\remarks
No any Library resources is unallocated automatically (related to global and
hidden SAPI objects) at once this function is called.

SAGlobals::UnInitialize method should be called then.

\see SAGlobals::UnInitialize
*/
void SAGlobals::Initialize()
{
	for (int i = SA_Client_NotSpecified; i <= SA_Client_Last; ++i)
	{
		ISAClient* pClient = stat_SAClients[i];
		if (NULL != pClient)
		{
			pClient->Initialize();
		}
	}
}

/*!
This function releases all Library global resources.

\remarks
It unititializes all DBMS clients, connections, commands an related resources.

The Library does this also when all global objects destroyed but you cannot control the time this happens.
In the end some shared resources can be freed before DBMS client library (used by the Library) is released.
This leads to crashes and errors at the application exit.
The typical situation - when the application uses exit() syscall.

\see SAGlobals::Initialize
*/
void SAGlobals::UnInitialize()
{
	for (int i = SA_Client_NotSpecified; i <= SA_Client_Last; ++i)
	{
		ISAClient* pClient = stat_SAClients[i];
		if (NULL != pClient)
		{
			pClient->UnInitialize();
		}
	}
}

/*!
Executes LIBC setlocale function with passed parameters.

\remarks
Setting current locale for an application process can be important for LIBC using when LIBC function uses "C" locale by default.
SQLAPI++ also uses LIBC functions and without locale setup SQLAPI++ routines will use "C" locale (for example SAString
multi-byte to wide string conversion functions will use ASCII character set).
*/
char* SQLAPI_CALLBACK SAGlobals::setlocale(int category, const char* locale)
{
	return ::setlocale(category, locale);
}

/*static */
int SAGlobals::GetVersionMajor()
{
	return SQLAPI_VER_MAJOR;
}

/*static */
int SAGlobals::GetVersionMinor()
{
	return SQLAPI_VER_MINOR;
}

/*static */
int SAGlobals::GetVersionBuild()
{
	return SQLAPI_VER_BUILD;
}

/*static */
int SAGlobals::GetVersionRevision()
{
	return SQLAPI_VER_REVISION;
}

static struct SA_C2S {
	SAClient_t eSAClient;
	const SAChar* szClientName;
} saC2S[] = {
	{ SA_Client_NotSpecified, _TSA("Unknown") },
	{ SA_ODBC_Client, _TSA("ODBC") },
	{ SA_Oracle_Client, _TSA("Oracle") },
	{ SA_SQLServer_Client, _TSA("SQLServer") },
	{ SA_InterBase_Client, _TSA("InterBase") },
	{ SA_SQLBase_Client, _TSA("SQLBase") },
	{ SA_DB2_Client, _TSA("DB2") },
	{ SA_Informix_Client, _TSA("Informix") },
	{ SA_Sybase_Client, _TSA("Sybase") },
	{ SA_MySQL_Client, _TSA("MySQL") },
	{ SA_PostgreSQL_Client, _TSA("PostgreSQL") },
	{ SA_SQLite_Client, _TSA("SQLite") },
	{ SA_SQLAnywhere_Client, _TSA("SQLAnywhere") },
	{ SA_CubeSQL_Client, _TSA("CubeSQL") },
	{ SA_DuckDB_Client, _TSA("DuckDB") },
	{ SA_MariaDB_Client, _TSA("MariaDB") },
};

/*static */
const SAChar* SAGlobals::ClientToString(SAClient_t eSAClient)
{
	if (eSAClient >= SA_Client_NotSpecified && eSAClient <= SA_Client_Last)
		return saC2S[eSAClient].szClientName;
	return _TSA("Unknown");
}

/*static */
SAClient_t SAGlobals::StringToClient(const SAChar* szClientName)
{
	SAString sClientName(szClientName);
	for (int i = SA_Client_NotSpecified; i <= SA_MariaDB_Client; ++i)
	{
		if (0 == sClientName.CompareNoCase(saC2S[i].szClientName))
			return saC2S[i].eSAClient;
	}
	return SA_Client_NotSpecified;
}

/*static */
void SAGlobals::SetTraceFunction(
	SATraceInfo_t traceInfo,
	SATraceFunction_t traceFunc, void* pData)
{
	saTraceInfo = traceInfo;
	saTraceFunc = traceFunc;
	saTraceData = pData;
}

static int DEFAULT_DOUBLE_CONVERT_PRECISION = 15;

/*static */
int& SAGlobals::doubleConvertPrecision()
{
	return DEFAULT_DOUBLE_CONVERT_PRECISION;
}

static size_t MIN_DATA_BUFFER_SIZE = 0x100000;

/*static */
size_t& SAGlobals::minDataBufferSize()
{
	return MIN_DATA_BUFFER_SIZE;
}

//////////////////////////////////////////////////////////////////////
// saOptionsStorage Class
//////////////////////////////////////////////////////////////////////
class saOptionsStorage
{
#ifdef SA_USE_STL
	SA_STL_MAP<std::string, SAParam*>* m_pOptions;
#else
	int		m_nOptionCount;
	SAParam** m_ppOptions;
#endif

private:
	// disable copy constructor
	saOptionsStorage(const saOptionsStorage&);
	// disable assignment operator
	saOptionsStorage& operator = (const saOptionsStorage&);

public:
	saOptionsStorage();
	virtual ~saOptionsStorage();

	SAString& set(const SAString& sOptionName);
	SAString get(const SAString& sOptionName) const;
	int size() const;
	SAString getAt(int nIndex) const;
	SAString getNameAt(int nIndex) const;
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

saOptionsStorage::saOptionsStorage()
{
#ifdef SA_USE_STL
	m_pOptions = new SA_STL_MAP<std::string, SAParam*>();
#else
	m_nOptionCount = 0;
	m_ppOptions = NULL;
#endif
}

/*virtual */
saOptionsStorage::~saOptionsStorage()
{
#ifdef SA_USE_STL
	for (SA_STL_MAP<std::string, SAParam*>::iterator i = m_pOptions->begin(); i != m_pOptions->end(); ++i)
		if (NULL != i->second)
			delete i->second;
	delete m_pOptions;
#else
	while (m_nOptionCount)
		delete m_ppOptions[--m_nOptionCount];
	if (m_ppOptions)
	{
		::free(m_ppOptions);
		m_ppOptions = NULL;
	}
#endif
}

SAString& saOptionsStorage::set(const SAString& sOptionName)
{
	SAParam* pRef = NULL;

#ifdef SA_USE_STL
	std::string key = sOptionName.GetMultiByteChars();
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);
	SA_STL_MAP<std::string, SAParam*>::iterator i = m_pOptions->find(key);
	if (i != m_pOptions->end())
		pRef = i->second;
#else
	// check if option already exists
	for (int i = 0; i < m_nOptionCount; i++)
		if (m_ppOptions[i]->Name().CompareNoCase(sOptionName) == 0)
		{
			pRef = m_ppOptions[i];
			break;
		}
#endif

	if (!pRef)	// create new option
	{
		pRef = new SAParam(NULL, sOptionName, SA_dtString, -1, 0, -1, -1, SA_ParamInputOutput);

#ifdef SA_USE_STL
		(*m_pOptions)[key] = pRef;
#else
		sa_realloc((void**)&m_ppOptions, (m_nOptionCount + 1) * sizeof(SAParam*));
		m_ppOptions[m_nOptionCount] = pRef;
		++m_nOptionCount;
#endif
	}

	return pRef->setAsString();
}

SAString saOptionsStorage::get(const SAString& sOptionName) const
{
	SAString s;

#ifdef SA_USE_STL
	std::string key = sOptionName.GetMultiByteChars();
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);
	SA_STL_MAP<std::string, SAParam*>::iterator i = m_pOptions->find(key);
	if (i != m_pOptions->end())
		s = i->second->asString();
#else
	for (int i = 0; i < m_nOptionCount; i++)
		if (m_ppOptions[i]->Name().CompareNoCase(sOptionName) == 0)
		{
			s = m_ppOptions[i]->asString();
			break;
		}
#endif

	return s;
}

int saOptionsStorage::size() const
{
#ifdef SA_USE_STL
	return (int)m_pOptions->size();
#else
	return m_nOptionCount;
#endif
}

SAString saOptionsStorage::getAt(int nIndex) const
{
	SAString s;

#ifdef SA_USE_STL
	if (nIndex >= 0 && nIndex < (int)m_pOptions->size())
	{
		SA_STL_MAP<std::string, SAParam*>::iterator i = m_pOptions->begin();
		for (int n = 0; n < nIndex; ++n)
			++i;
		s = i->second->asString();
	}
#else
	if (nIndex >= 0 && nIndex < m_nOptionCount)
		s = m_ppOptions[nIndex]->asString();
#endif

	return s;
}

SAString saOptionsStorage::getNameAt(int nIndex) const
{
	SAString s;

#ifdef SA_USE_STL
	if (nIndex >= 0 && nIndex < (int)m_pOptions->size())
	{
		SA_STL_MAP<std::string, SAParam*>::iterator i = m_pOptions->begin();
		for (int n = 0; n < nIndex; ++n)
			++i;
		s = i->second->Name();
	}
#else
	if (nIndex >= 0 && nIndex < m_nOptionCount)
		s = m_ppOptions[nIndex]->Name();
#endif

	return s;
}

//////////////////////////////////////////////////////////////////////
// IsaOptions Class
//////////////////////////////////////////////////////////////////////

SAOptions::SAOptions()
{
	m_pOptions = new saOptionsStorage();
}

/*virtual */
SAOptions::~SAOptions()
{
	delete m_pOptions;
}


/*!
\param sOptionName
A string key of the option.
\remarks
Call this method to set value(s) of server specific API, connection, command, parameter o field options.
See [Server Specific Guides](./servers) for available options description.\n
If an option is not specified in SQLAPI object, the Library takes the default option value.\n
setOption method is safe to use in cross-server applications.
An option related to a particular server does not affect others.
*/
SAString& SAOptions::setOption(const SAString& sOptionName)
{
	SAString& s = m_pOptions->set(sOptionName);
	return s;
}

SAString SAOptions::Option(const SAString& sOptionName) const
{
	SAString s = m_pOptions->get(sOptionName);
	return s;
}

int SAOptions::TotalOptions() const
{
	return m_pOptions->size();
}

SAString SAOptions::OptionName(int nIndex) const
{
	return m_pOptions->getNameAt(nIndex);
}

bool SAOptions::getOptionValue(const SAString& sOption, bool bDefault) const
{
	SAString sValue = Option(sOption);
	if (sValue.IsEmpty())
		return bDefault;
	return (0 == sValue.CompareNoCase(_TSA("TRUE"))
		|| 0 == sValue.CompareNoCase(_TSA("1")) ? true : false);
}

int SAOptions::getOptionValue(const SAString& sOption, int nDefault) const
{
	SAString sValue = Option(sOption);
	if (sValue.IsEmpty())
		return nDefault;
	return sa_tstoi((const SAChar*)sValue);
}

SAString SAOptions::getOptionValue(const SAString& sOption, const SAChar* szDefault) const
{
	SAString sValue = Option(sOption);
	if (sValue.IsEmpty())
		sValue = szDefault;
	return sValue;
}

//////////////////////////////////////////////////////////////////////
// saParams / saFields
//////////////////////////////////////////////////////////////////////

saParams::saParams()
{
#ifdef SA_USE_STL
	m_pParamIndex = new SA_STL_MAP<int, SAParam*>();
#ifdef SA_UNICODE
	m_pParams = new SA_STL_MAP<std::wstring, SAParam*>();
#else
	m_pParams = new SA_STL_MAP<std::string, SAParam*>();
#endif
#else
	m_nParamCount = 0;
	m_ppParams = NULL;
#endif
	m_nMaxParamID = 0;
	m_ppParamsID = NULL;
	m_pReturnParam = NULL;
}

/*virtual */
saParams::~saParams()
{
	clear();

#ifdef SA_USE_STL
	delete m_pParams;
	delete m_pParamIndex;
#endif
}

void saParams::clear()
{
#ifdef SA_USE_STL
	m_pParamIndex->clear();
#ifdef SA_UNICODE
	SA_STL_MAP<std::wstring, SAParam*>::iterator i;
#else
	SA_STL_MAP<std::string, SAParam*>::iterator i;
#endif
	for (i = m_pParams->begin(); i != m_pParams->end(); ++i)
		if (NULL != i->second)
			delete i->second;
	m_pParams->clear();
#else
	while (m_nParamCount)
		delete m_ppParams[--m_nParamCount];
	if (m_ppParams)
	{
		::free(m_ppParams);
		m_ppParams = NULL;
	}
#endif
	if (m_ppParamsID)
	{
		::free(m_ppParamsID);
		m_ppParamsID = NULL;
	}
	m_nMaxParamID = 0;
	m_pReturnParam = NULL;
}

SAParam* saParams::find(const SAString& sName) const
{
	SAParam* pParam = NULL;

#ifdef SA_USE_STL
#ifdef SA_UNICODE
	std::wstring
#else
	std::string
#endif
		key = (const SAChar*)sName;
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);
#endif

	// check that numeric parameter used
	if (sa_istdigit(((const SAChar*)sName)[0]))
	{
		int nID = (int)sa_tcstol((const SAChar*)sName, NULL, 10);
		if (nID > 0 && nID <= m_nMaxParamID)
		{
			pParam = m_ppParamsID[nID - 1];
		}
	}

	if (NULL == pParam)
	{
		// see if param with given name already exist
#ifdef SA_USE_STL
#ifdef SA_UNICODE
		SA_STL_MAP<std::wstring, SAParam*>::iterator
#else
		SA_STL_MAP<std::string, SAParam*>::iterator
#endif
			i = m_pParams->find(key);
		if (i != m_pParams->end())
			pParam = i->second;
#else
		for (int i = 0; i < m_nParamCount; ++i)
		{
			if (SACommand::CompareIdentifier(m_ppParams[i]->m_sName, sName) == 0)
			{
				pParam = m_ppParams[i];
				break;
			}
		}
#endif
	}

	return pParam;
}

void saParams::add(const SAString& sName, SAParam* pParam)
{
#ifdef SA_USE_STL
#ifdef SA_UNICODE
	std::wstring
#else
	std::string
#endif
		key = (const SAChar*)sName;
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);
	(*m_pParamIndex)[(int)m_pParamIndex->size()] = pParam;
	(*m_pParams)[key] = pParam;
#else
	sa_realloc((void**)&m_ppParams, (m_nParamCount + 1) * sizeof(SAParam*));
	m_ppParams[m_nParamCount] = pParam;
	++m_nParamCount;
#endif

	if (sa_istdigit(((const SAChar*)sName)[0]))
	{
		int nID = (int)sa_tcstol((const SAChar*)sName, NULL, 10);
		if (nID > m_nMaxParamID)
		{
			sa_realloc((void**)&m_ppParamsID, nID * sizeof(SAParam*));
			for (; nID > m_nMaxParamID; ++m_nMaxParamID)
				m_ppParamsID[m_nMaxParamID] = NULL;
		}
		if (nID > 0 && nID <= m_nMaxParamID)
			m_ppParamsID[nID - 1] = pParam;
	}

	// save for special special case
	if (pParam->ParamDirType() == SA_ParamReturn) {
		m_pReturnParam = pParam;
	}
}

SAParam* saParams::ParamByIndex(int nIndex) const
{
#ifdef SA_USE_STL
	assert(m_pParamIndex->find(nIndex) != m_pParamIndex->end());
	return m_pParamIndex->at(nIndex);
#else
	assert(nIndex >= 0 && nIndex < m_nParamCount);
	return m_ppParams[nIndex];
#endif
}

SAParam* saParams::Param(const SAString& sParamByName) const
{
	SAParam* pParam = find(sParamByName);

	if (NULL == pParam && 0 == SACommand::CompareIdentifier(_TSA("RETURN_VALUE"), sParamByName))
	{
		pParam = m_pReturnParam;
	}

	return pParam;
}

int saParams::size() const
{
#ifdef SA_USE_STL
	return (int)m_pParams->size();
#else
	return m_nParamCount;
#endif
}

SAParam* saParams::Param(int nParamByID) const
{
	SAParam* pParam = NULL;

	if (nParamByID > 0 && nParamByID <= m_nMaxParamID)
	{
		pParam = m_ppParamsID[nParamByID - 1];
	}

	return pParam;
}

saFields::saFields()
{
#ifdef SA_USE_STL
#ifdef SA_UNICODE
	m_pNames = new SA_STL_MAP<std::wstring, int>();
#else
	m_pNames = new SA_STL_MAP<std::string, int>();
#endif
#endif
	m_nFieldCount = 0;
	m_ppFields = NULL;
}

/*virtual */
saFields::~saFields()
{
	clear();

#ifdef SA_USE_STL	
	delete m_pNames;
#endif
}

void saFields::clear()
{
#ifdef SA_USE_STL	
	m_pNames->clear();
#endif
	while (m_nFieldCount)
		delete m_ppFields[--m_nFieldCount];
	if (m_ppFields)
	{
		::free(m_ppFields);
		m_ppFields = NULL;
	}
}

void saFields::add(SAField* pField, int nTotalFieldCount)
{
#ifdef SA_USE_STL
#ifdef SA_UNICODE
	std::wstring
#else
	std::string
#endif
		key = (const SAChar*)pField->Name();
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);
	if (!m_pNames->insert(std::make_pair(key, m_nFieldCount)).second)
	{
		SAString sMsg; sMsg.Format(_TSA("DUPLICATED RESULT SET FIELD NAME %") SA_FMT_STR, key.c_str());
		SATrace(SA_Trace_None, NULL, pField->m_pCommand, sMsg);
	}
#endif
	pField->m_nPos = m_nFieldCount + 1;
	if (nTotalFieldCount < 0 || m_nFieldCount + 1 > nTotalFieldCount)
	{
		sa_realloc((void**)&m_ppFields, (m_nFieldCount + 1) * sizeof(SAField*));
	}
	else if (NULL == m_ppFields)
	{
		sa_realloc((void**)&m_ppFields, nTotalFieldCount * sizeof(SAField*));
	}
	m_ppFields[m_nFieldCount] = pField;
	++m_nFieldCount;
}

SAField* saFields::ByIndex(int nIndex) const
{
	assert(nIndex >= 0 && nIndex < m_nFieldCount);
	return m_ppFields[nIndex];
}

SAField* saFields::ByName(const SAString& sName) const
{
#ifdef	SA_USE_STL
#ifdef SA_UNICODE
	std::wstring
#else
	std::string
#endif
		key = (const SAChar*)sName;
	std::transform(key.begin(), key.end(), key.begin(), ::toupper);

#ifdef SA_UNICODE
	SA_STL_MAP<std::wstring, int>::iterator
#else
	SA_STL_MAP<std::string, int>::iterator
#endif
		iter = m_pNames->find(key);
	if (iter != m_pNames->end())
		return ByIndex(iter->second);
#else	
	for (int i = 0; i < m_nFieldCount; i++)
	{
		if (SACommand::CompareIdentifier(m_ppFields[i]->Name(), sName) == 0)
			return m_ppFields[i];
	}
#endif

	for (int i = 0; i < m_nFieldCount; i++)
	{
		size_t nPos = m_ppFields[i]->Name().Find(_TSA('.'));
		if (nPos != SIZE_MAX)
		{
			if (SACommand::CompareIdentifier(m_ppFields[i]->Name().Mid(nPos + 1), sName) == 0)
				return ByIndex(i);
		}
	}

	return NULL;
}

int saFields::size() const
{
	return m_nFieldCount;
}

//////////////////////////////////////////////////////////////////////
// SAPos Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAPos::SAPos(int nByID)
{
	m_sName.Format(_TSA("%d"), nByID);
}

SAPos::SAPos(const SAString& sByName) :
	m_sName(sByName)
{}

//////////////////////////////////////////////////////////////////////
// SAPI Class
//////////////////////////////////////////////////////////////////////
/*! \class SAPI
The SAPI class represents a database API. You may need to have a DBMS API initialized
before you can operate on the database - furthermore the SAConnection needs to be connected.
It is important to note that DBMS API objects are not initialized during construction -
it is up to the user to explicitly call SAPI::setClient method for the object after it is created
and before it is used. DBMS API connection object is normally shared by the other objects
those require a DBMS aceccing (e.g. SAConnection object).
*/

/*!
*/
SAPI::SAPI(bool unloadAPI/*! */)
{
	m_autoUnset = false;
	m_unloadAPI = unloadAPI;
	m_pConnectionsMutex = new SAMutex;
	m_pISAPI = NULL;
	m_eSAClient = SA_Client_NotSpecified;
	m_pConnections = NULL;
}

/*!
*/
SAPI::SAPI(SAClient_t eSAClient, bool unloadAPI/* = false*/)
{
	m_autoUnset = false;
	m_unloadAPI = unloadAPI;
	m_pConnectionsMutex = new SAMutex;
	m_pISAPI = NULL;
	m_eSAClient = SA_Client_NotSpecified;
	m_pConnections = NULL;

	setClient(eSAClient);
}

/*!
Implicitly closes and deassosiates all linked SAConnection. Uninitializes DBMS API library.
*/
SAPI::~SAPI()
{
	{
		SACriticalSectionScope scope(m_pConnectionsMutex);

		// Destroy and unlink all related SAConnection and SACommand
		sa_Connections** pp = NULL;
		do
		{
			pp = &m_pConnections;

			if (*pp) {
				SAConnection* pConnection = (*pp)->pConnection;
				assert(pConnection);

				// SAConnection::setAPI uses SAConnection::Disconnect so it can throw SAException
				// To prevent SAException we destroy the SAConnection
				pConnection->Destroy();

				pConnection->setAPI(NULL);
			}
		} while (*pp);
	}

	try
	{
		setClient(SA_Client_NotSpecified);
	}
	catch (SAException&)
	{
	}

	delete m_pConnectionsMutex;
}

/*!
\param eSAClient
One of the following values from SAClient_t enum.
\throw SAException
\remarks
You can set a client in constructor, in this case you don't need to use setClient method.
The main destination of this method is to initialize DBMS API (for example, to check a client availability and version).\n
If you are calling setClient method when the related connection is set to another client the previous
connection will be disconnected and new client will be set.
*/
void SAPI::setClient(SAClient_t eSAClient) SQLAPI_THROW(SAException)
{
	setClientWithOptions(eSAClient, this);
}

void SAPI::setClientWithOptions(SAClient_t eSAClient, SAOptions* pOptions)
{
	SACriticalSectionScope scope(m_pConnectionsMutex);

	// nothing to do
	if (eSAClient == m_eSAClient)
		return;

	// dispose previous connection and release client interface
	if (m_eSAClient != SA_Client_NotSpecified)
	{
		// walk through registered connection and unregister them
		sa_Connections** pp = &m_pConnections;
		while (*pp)
		{
			SAConnection* pConnection = (*pp)->pConnection;
			assert(pConnection);

			pConnection->Destroy();
			delete (*pp)->pISAConnection;
			(*pp)->pISAConnection = NULL;

			pp = &(*pp)->Next;
		}

		assert(NULL != m_pISAPI);
		m_pISAPI->UnInitializeClient(this, pOptions);
		delete m_pISAPI;
		m_pISAPI = NULL;
		m_eSAClient = SA_Client_NotSpecified;
	}

	// set new client interface
	if (eSAClient != SA_Client_NotSpecified)
	{
		ISAClient* pISAClient = stat_SAClients[eSAClient];
		if (!pISAClient)
			throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSupported, -1, IDS_CLIENT_NOT_SUPPORTED);

		IsaAPI* pISAPI = pISAClient->QueryAPIInterface(pOptions);
		if (!pISAPI)
			throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSupported, -1, IDS_CLIENT_NOT_SUPPORTED);

		// initialize SAPI if necessary
		try
		{
			pISAPI->InitializeClient(pOptions);
		}
		catch (SAException&)	// clean up on error
		{
			delete pISAPI;
			throw;
		}

		m_pISAPI = pISAPI;
		m_eSAClient = eSAClient;

		sa_Connections** pp = &m_pConnections;
		// walk through registered connection and reregister them
		while (*pp)
		{
			SAConnection* pConnection = (*pp)->pConnection;
			assert(pConnection);

			// Create linked ISAConnection
			(*pp)->pISAConnection = m_pISAPI->NewConnection(pConnection);

			// update API relation (to affect existing SACommand-s)
			pConnection->setAPI(this);

			pp = &(*pp)->Next;
		}
	}
}

SAClient_t SAPI::Client() const
{
	return m_eSAClient;
}

/*!
\return
The int number of a client API version.
\throw SAException
\remarks
The higher word contains the major client version (the XX value in the XX.YY version number);
the lower word contains the minor client version (the YY value in the XX.YY version number).\n
If an DBMS client was not set calling ClientVersion method will throw an exception.
*/
int SAPI::ClientVersion() const SQLAPI_THROW(SAException)
{
	if (!m_pISAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return m_pISAPI->GetClientVersion();
}

void SAPI::RegisterConnection(SAConnection* pConnection)
{
	SACriticalSectionScope scope(m_pConnectionsMutex);
	sa_Connections** pp = &m_pConnections;
	while (*pp)
	{
		assert((*pp)->pConnection != pConnection);
		pp = &(*pp)->Next;
	}

	*pp = new sa_Connections;
	(*pp)->pConnection = pConnection;
	(*pp)->pISAConnection = m_pISAPI ? m_pISAPI->NewConnection(pConnection) : NULL;
	(*pp)->Next = NULL;
}

void SAPI::UnRegisterConnection(SAConnection* pConnection)
{
	SACriticalSectionScope scope(m_pConnectionsMutex);

	sa_Connections** pp = &m_pConnections;
	while (*pp)
	{
		if ((*pp)->pConnection == pConnection)
		{
			sa_Connections* pNext = (*pp)->Next;
			delete (*pp)->pISAConnection;
			delete* pp;
			*pp = pNext;
			break;
		}
		pp = &(*pp)->Next;
	}

	if (NULL == m_pConnections && m_autoUnset)
	{
		setClientWithOptions(SA_Client_NotSpecified, pConnection);
	}
}

ISAConnection* SAPI::GetISAConnection(const SAConnection* pConnection)
{
	SACriticalSectionScope scope(m_pConnectionsMutex);
	sa_Connections* p = m_pConnections;
	while (p)
	{
		if (p->pConnection == pConnection)
			return p->pISAConnection;
		p = p->Next;
	}

	return NULL;
}

/*!
\return
A pointer to a base class ISAPI from which a family of DBMS implementation-specific classes are derived.
\remarks
Use this method if you want to call client specific API functions
which are not directly supported by the Library. The method returns
a pointer to the set of native API functions available for an DBMS client
you currently use. To use the database API directly you have to downcast this
ISAPI pointer to the appropriate type and use its implementation-specific members.

See [Server Specific Guides](./servers) section to know what
type cast you have to make and what additional header file you have to include
to work with specific DBMS client API. Note that for some DBMS using appropriate
type casting depends on an API version (that generally mean that you have to
explicitly check client version before casting, see SAPI::ClientVersion method).\n
To get more information about DBMS API functions see this DBMS specific documentation.\n
Please be aware of the complications associated with making direct API calls,
as the internal logic of the SQLAPI++ Library is not used. Besides, making
direct API calls reduces an application's portability.
*/
IsaAPI* SAPI::NativeAPI() const SQLAPI_THROW(SAException)
{
	if (NULL == m_pISAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return m_pISAPI;
}

/*!
*/
bool SAPI::isUnloadAPI() const
{
	return m_unloadAPI;
}

/*!
When this flag is set DBMS API is uninitialized just the latest linked SAConnection unregistered.
*/
void SAPI::setAutoUnInitialize(bool bVal)
{
	m_autoUnset = bVal;
}

/*!
\throw SAException
\remarks
This method must be called within each application thread to initialize thread-specific resources.

This method prepares DBMS API for using with an application thread if it's needed.
For MySQL, MariaDB it calls mysql_thread_init function.
For SQL Server(OLEDB) it initializes OLE/COM subsystem.
\see SAPI::ThreadEnd
*/
void SAPI::ThreadInit() SQLAPI_THROW(SAException)
{
	if (!m_pISAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	m_pISAPI->ThreadInit();
}

/*!
\throw SAException
\remarks
Call this function as necessary before an application thread exits to free memory allocated by SAPI::ThreadInit.
\see SAPI::ThreadInit
*/
void SAPI::ThreadEnd() SQLAPI_THROW(SAException)
{
	if (!m_pISAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	m_pISAPI->ThreadEnd();
}

//////////////////////////////////////////////////////////////////////
// SAConnection Class
//////////////////////////////////////////////////////////////////////

/*! \class SAConnection
*
* With the methods of a SAConnection object you can do the following:
*   - Connect to data source with the SAConnection::Connect method.
*   - Manage transactions on the open connection by SAConnection::Commit and SAConnection::Rollback methods.
*   - Break the physical connection to the data source with the  SAConnection::Disconnect method.
*   - Check whether the cursor is connected using SAConnection::isConnected method.
*   - Check whether the database is online using SAConnection::isAlive method.
*
* \remarks
* To set up DBMS API use SAConnection constructor method or specify a client directly in SAConnection::Connect method.
* To get information about Client and Server use SAConnection::ClientVersion, SAConnection::ServerVersion
* and SAConnection::ServerVersionString methods.
*
* There are two methods to managing transactions on the open connection. SAConnection::Commit method
* saves any changes and ends the current transaction. SAConnection::Rollback method cancels any changes
* made during the current transaction and ends the transaction.
*
* To disconnect cursor and break the physical connection to the data source use SAConnection::Disconnect method.
*
* \see
* SACommand
*/

/*!
Initializes SAConenction object without associated SAPI one. You have to specify related DBMS API when SAConnection::Connect method called.
*/
SAConnection::SAConnection() : nReserved(0)
{
	m_pSAPI = NULL;
	m_pCommandsMutex = new SAMutex();
	m_pCommands = NULL;

	m_eIsolationLevel = SA_LevelUnknown;
	m_eAutoCommit = SA_AutoCommitUnknown;
}

/*!
The SAConnection class represents a database connection. You must have a connection before
you can operate on the database - furthermore the connection needs to be connected.
It is important to note that connection objects are not connected during construction -
it is up to the user to explicitly call SAConnection::Connect method for the object after
it is created and before it is used. Once connected, a connection object is normally shared
by the other objects that require a connection (e.g. SACommand object).

\param pAPI A pointer to the SAPI object to be associated with the SAConnection object.
*/
SAConnection::SAConnection(SAPI* pAPI)
{
	m_pSAPI = NULL;
	m_pCommandsMutex = new SAMutex;
	m_pCommands = NULL;

	m_eIsolationLevel = SA_LevelUnknown;
	m_eAutoCommit = SA_AutoCommitUnknown;

	setAPI(pAPI);
}

/*!
Implicitly closes and deassosiates all linked SACommand. Releases DBMS specific
connection resources and unlinks used SAPI.
*/
SAConnection::~SAConnection()
{
	{
		// walk through registered commands and unregister them
		SACriticalSectionScope scope(m_pCommandsMutex);

		sa_Commands* pIter = m_pCommands;
		while (pIter)
		{
			SACommand* pCommand = pIter->pCommand;
			assert(pCommand);

			// we are in destructor, so no exception throwing
			try
			{
				pCommand->setConnection(NULL);
			}
			catch (SAException&)
			{
				pCommand->m_pConnection = NULL;
				m_pCommands = pIter->Next;
				delete pIter;
			}

			pIter = m_pCommands;
		}

		m_pCommands = NULL;
	}

	// we are in destructor, so no exception throwing
	try
	{
		setAPI(NULL);
	}
	catch (SAException&)
	{
		Destroy();
	}

	try
	{
		// UnRegisterConnection can throw SAException too!
		if (m_pSAPI)
			m_pSAPI->UnRegisterConnection(this);
	}
	catch (SAException&)
	{
		// DO NOTHING
	}

	delete m_pCommandsMutex;
}

SAPI* SAConnection::API() const
{
	return m_pSAPI;
}

/*!
If SAConnection object already connected with previously associated SAPI object then SAConnection object is disconnected first.

\throws SAException
*/
void SAConnection::setAPI(SAPI* pAPI)
{
	SACriticalSectionScope scope(m_pCommandsMutex);

	if (m_pSAPI && pAPI != m_pSAPI)
	{
		if (isConnected())
			Disconnect();
		m_pSAPI->UnRegisterConnection(this);
	}

	if (pAPI != m_pSAPI)
	{
		m_pSAPI = pAPI;
		if (m_pSAPI)
			m_pSAPI->RegisterConnection(this);
	}

	// walk through registered commands and reregister them
	ISAConnection* pISAConnection = NULL == m_pSAPI ? NULL : m_pSAPI->GetISAConnection(this);

	sa_Commands** pp = &m_pCommands;
	while (*pp)
	{
		SACommand* pCommand = (*pp)->pCommand;
		assert(pCommand);

		if ((*pp)->pISACursor)
		{
			pCommand->Close();
			delete (*pp)->pISACursor;
		}
		(*pp)->pISACursor = pISAConnection ? pISAConnection->NewCursor(pCommand) : NULL;
		pp = &(*pp)->Next;
	}
}

SACommand* SAConnection::GetNextCommand(sa_Commands*& pCmds)
{
	SACriticalSectionScope scope(m_pCommandsMutex);

	if (NULL == m_pCommands)
		return NULL;

	if (NULL == pCmds) {
		pCmds = m_pCommands;
	}
	else
	{
		pCmds = pCmds->Next;
	}

	return NULL == pCmds ? NULL : pCmds->pCommand;
}

void SAConnection::EnumCursors(EnumCursors_t fn, void* pAddlData)
{
	SACriticalSectionScope scope(m_pCommandsMutex);
	sa_Commands* p = m_pCommands;
	while (p)
	{
		fn(p->pISACursor, pAddlData);
		p = p->Next;
	}
}

void SAConnection::RegisterCommand(SACommand* pCommand)
{
	SACriticalSectionScope scope(m_pCommandsMutex);
	sa_Commands** pp = &m_pCommands;
	while (*pp)
	{
		assert((*pp)->pCommand != pCommand);
		pp = &(*pp)->Next;
	}

	ISAConnection* pISAConnection = NULL == m_pSAPI ? NULL : m_pSAPI->GetISAConnection(this);

	*pp = new sa_Commands;
	(*pp)->pCommand = pCommand;
	(*pp)->pISACursor = NULL == pISAConnection ? NULL : pISAConnection->NewCursor(pCommand);
	(*pp)->Next = NULL;
}

void SAConnection::UnRegisterCommand(const SACommand* pCommand)
{
	SACriticalSectionScope scope(m_pCommandsMutex);
	sa_Commands** pp = &m_pCommands;
	while (*pp)
	{
		if ((*pp)->pCommand == pCommand)
		{
			sa_Commands* pNext = (*pp)->Next;
			delete (*pp)->pISACursor;
			delete* pp;
			*pp = pNext;
			return;
		}
		pp = &(*pp)->Next;
	}

	assert(false);
}

ISACursor* SAConnection::GetISACursor(const SACommand* pCommand)
{
	SACriticalSectionScope scope(m_pCommandsMutex);
	sa_Commands* p = m_pCommands;
	while (p)
	{
		if (p->pCommand == pCommand)
			return p->pISACursor;
		p = p->Next;
	}

	assert(false);
	return NULL;
}

ISAConnection* SAConnection::GetISAConnection()
{
	return NULL == m_pSAPI ? NULL : m_pSAPI->GetISAConnection(this);
}

/*!
\param eSAClient
One of the following values from SAClient_t enum.
\throw SAException
\remarks
Reinitializes assosiated DBMS API. Requests the DBMS default SAPI instance if there is no already assosiated one.
\see SAPI::setClient
*/
void SAConnection::setClient(SAClient_t eSAClient) SQLAPI_THROW(SAException)
{
	if (eSAClient != SA_Client_NotSpecified && (NULL == m_pSAPI || m_pSAPI->Client() != SA_Client_NotSpecified))
	{
		ISAClient* pISAClient = stat_SAClients[eSAClient];
		if (!pISAClient)
			throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSupported, -1, IDS_CLIENT_NOT_SUPPORTED);

		SAPI* pSAPI = pISAClient->QueryGlobalAPI(this);
		if (!pSAPI)
			throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSupported, -1, IDS_CLIENT_NOT_SUPPORTED);

		pSAPI->setClientWithOptions(eSAClient, this);

		setAPI(pSAPI);
	}

	if (eSAClient != SA_Client_NotSpecified && eSAClient != m_pSAPI->Client())
		m_pSAPI->setClientWithOptions(eSAClient, this);
}

SAClient_t SAConnection::Client() const
{
	return NULL == m_pSAPI ? SA_Client_NotSpecified : m_pSAPI->Client();
}

/*!
\return
The int number of a client API version.
\throw SAException
\remarks
The method executes assosiated SAPI::ClientVersion method.
*/
int SAConnection::ClientVersion() const SQLAPI_THROW(SAException)
{
	const ISAConnection* pISAConection = NULL == m_pSAPI ? NULL : m_pSAPI->GetISAConnection(this);
	if (NULL != pISAConection)
		return pISAConection->GetClientVersion();

	if (!m_pSAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);
	return m_pSAPI->ClientVersion();
}

/*!
\return
The int number of the currently connected server version.
Remarks
\remarks
The higher word contains the major server version (the XX value in the XX.YY version number);
the lower word contains the minor server version (the YY value in the XX.YY version number).
\throws SAException
*/
int SAConnection::ServerVersion() const SQLAPI_THROW(SAException)
{
	const ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return isConnected() ? pISAConnection->GetServerVersion() : 0l;
}

/*!
\return
A SAString object representing the currently connected server version string.
\remarks
A server version string may contain some useful information about server brand, configuration and so on.
It is a good idea to display this information in all your SQLAPI++ based applications.
\throws SAException
*/
SAString SAConnection::ServerVersionString() const SQLAPI_THROW(SAException)
{
	const ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return isConnected() ? pISAConnection->GetServerVersionString() : SAString();
}

/*!
\return
True if connected; otherwise false.
\see SAConnection::isAlive
*/
bool SAConnection::isConnected() const
{
	const ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return false;

	return pISAConnection->IsConnected();
}

/*!
\return
True if the database server is active and accessible; otherwise false.
\remarks
This method uses the safe query execution for most supported DBMS-es. The query uses the well known
database table or procedure. If the query fails the method returns false.\n
But when it's possible the special DBMS API function used to check the connection status.
For example mysql_ping function is called with MySQL.\n
Often the actual connection status available only after any error occurrs becasue of connection problems.
So the correct place to check the connection status - the SAException catching code block.
\see SAConnection::isConnected
*/
bool SAConnection::isAlive() const {
	if (!isConnected())
		return false;

	const ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return false;

	return pISAConnection->IsAlive();
}

/*!
Using the method on a SAConnection object establishes the physical connection to a data
source. After this method successfully completes, the connection is live and you can
issue commands against it and process the results.
To check whether a connection established use SAConnection::isConnected method. To check
whether a connection is brocken or not use SAConnection::isAlive method.
See [Server Specific Guides](./servers) to find the description
of the connection string parameter for target DBMS.
\remarks
Default SAPI object for the specified DBMS API client type is used when
SAConnection object is not associated with SAPI one or DBMS API client type differs.
\throws SAException
*/
void SAConnection::Connect(
	const SAString& sDBString, //!< The database specific connection string.
	const SAString& sUserID, //!< A string containing a user name to use when establishing the connection.
	const SAString& sPassword, //!< A string containing a password to use when establishing the connection.
	SAClient_t eSAClient, //!< One of the following values from SAClient_t enum.
	saConnectionHandler_t fHandler //!< Optional. Allows to define connection process callback function.
) SQLAPI_THROW(SAException)
{
	setClient(eSAClient);

	if (NULL == m_pSAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	ISAConnection* pISAConnection = m_pSAPI->GetISAConnection(this);
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	// Initialize DBMS API (should does nothing if API already initialized)
	m_pSAPI->NativeAPI()->InitializeClient(this);

	// now actually connect
	pISAConnection->Connect(sDBString, sUserID, sPassword, fHandler);

#if !defined(SA_NO_TRIAL)
	CheckTrial();
#endif	// !defined(SA_NO_TRIAL)
}

/*!
\throws SAException
*/
void SAConnection::Disconnect() SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	// walk through all commands and close them
	{
		SACriticalSectionScope scope(m_pCommandsMutex);
		sa_Commands* p = m_pCommands;
		while (p)
		{
			SACommand* pCommand = p->pCommand;
			assert(pCommand);
			pCommand->Close();
			p = p->Next;
		}
	}

	// now actually disconnect
	pISAConnection->Disconnect();

	m_eAutoCommit = SA_AutoCommitUnknown;
	m_eIsolationLevel = SA_LevelUnknown;
}

/*!
Tries to close the connecion and to release all related resources. Doesn't throw any exception.
Usually this method should be used when the connection is broken and SAConnection::Disconnect throws SAException.
\see SAConnection::Disconnect
*/
void SAConnection::Destroy()
{
	if (!isConnected())
		return;

	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return;

	// walk through all commands and close them
	{
		SACriticalSectionScope scope(m_pCommandsMutex);
		sa_Commands* p = m_pCommands;
		while (p)
		{
			SACommand* pCommand = p->pCommand;
			assert(pCommand);

			if (pCommand->isOpened())
				pCommand->Destroy();

			p = p->Next;
		}
	}

	// now actually disconnect
	pISAConnection->Destroy();

	m_eAutoCommit = SA_AutoCommitUnknown;
	m_eIsolationLevel = SA_LevelUnknown;
}

/*!
\remark
Mostly for Unix fork/exec based applications.
*/
void SAConnection::Reset()
{
	if (!isConnected())
		return;

	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return;

	// walk through all commands and close them
	{
		SACriticalSectionScope scope(m_pCommandsMutex);
		sa_Commands* p = m_pCommands;
		while (p)
		{
			SACommand* pCommand = p->pCommand;
			assert(pCommand);
			pCommand->Reset();
			p = p->Next;
		}
	}

	// now actually disconnect
	pISAConnection->Reset();
}

/*!
Saves any changes and ends the current transaction.
\remarks
Use the method to write transaction changes permanently to a database.
It commits the work of all commands that associated with that connection.\n
All changes to the database since the last commit are made permanent and cannot be undone.
Before a commit, all changes made since the start of the transaction can be
rolled back using SAConnection::Rollback method.
\throws SAException
*/
void SAConnection::Commit() SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return;	// client not set, ignore commit request

	if (pISAConnection->IsConnected())
		pISAConnection->Commit();
}

/*!
Cancels any changes made during the current transaction and ends the transaction.
\remarks
The method rolls back the database to the state it was in at the completion
of the last commit operation. All uncommitted work is undone.\n
The method rolls back the work of all commands that associated with that connection.\n
To commit all changes made since the start of the transaction use SAConnection::Commit method.
\throws SAException
*/
void SAConnection::Rollback() SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		return;	// client not set, ignore rollback request

	if (pISAConnection->IsConnected())
		pISAConnection->Rollback();
}

/*!
\remarks
SQL-92 defines four isolation levels, all of which are supported by SQLAPI++:
\li Read uncommitted (the lowest level where transactions are isolated just enough to ensure that physically corrupt data is not read)
\li Read committed
\li Repeatable read
\li Serializable (the highest level, where transactions are completely isolated from one another)
See [Server Specific Guides](./servers) for information about how SQLAPI++
maps different isolation levels on a specified DBMS.\n
Note that if you change isolation level it causes implicit commit for this connection.
\throws SAException
*/
void SAConnection::setIsolationLevel(
	SAIsolationLevel_t eIsolationLevel //!< One of the following values from SAIsolationLevel_t enum
) SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!isConnected())
		throw SAException(SA_Library_Error, SA_Library_Error_ConnectionRequired, -1, IDS_CONNECTION_REQUIRED);

	if (eIsolationLevel == m_eIsolationLevel)
		return;
	if (eIsolationLevel == SA_LevelUnknown)
		return;

	pISAConnection->setIsolationLevel(eIsolationLevel);
	m_eIsolationLevel = eIsolationLevel;
}

/*!
\remarks
Function returns isolation level that was previously set by SAConnection::setIsolationLevel.
Returns SA_LevelUnknown if no isolation level was set. In that case see DBMS specific documentation for default isolation level used.
See [Server Specific Guides](./servers) for information about how SQLAPI++
maps different isolation levels on a specified DBMS.
*/
SAIsolationLevel_t SAConnection::IsolationLevel() const
{
	return m_eIsolationLevel;
}

/*!
Enables or disables autocommit for the current connection, that is, automatic commit of every SQL command.
\remarks
If autocommit is on, the database is committed automatically after each SQL command.
Otherwise, transaction is committed only after SAConnection::Commit calling.\n
To get current autocommit option state use SAConnection::AutoCommit method.
\throws SAException
*/
void SAConnection::setAutoCommit(SAAutoCommit_t eAutoCommit) SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);
	if (!isConnected())
		throw SAException(SA_Library_Error, SA_Library_Error_ConnectionRequired, -1, IDS_CONNECTION_REQUIRED);

	if (eAutoCommit == m_eAutoCommit)
		return;
	if (eAutoCommit == SA_AutoCommitUnknown)
		return;

	pISAConnection->setAutoCommit(eAutoCommit);
	m_eAutoCommit = eAutoCommit;

	// notify commands
	SACriticalSectionScope scope(m_pCommandsMutex);
	sa_Commands* p = m_pCommands;
	while (p)
	{
		p->pISACursor->OnConnectionAutoCommitChanged();
		p = p->Next;
	}
}

/*!
Checks whether autocommit is enabled or disabled for the current connection.
\return One of the following values from SAAutoCommit_t enum.
\remarks
Function returns autocommit option state that was previously set by SAConnection::setAutoCommit.
Returns SA_AutoCommitUnknown if no autocommit mode was set. In that case see
[Server Specific Guides](./servers) for default autocommit option used.\n
To change current autocommit option state use SAConnection::setAutoCommit method.
*/
SAAutoCommit_t SAConnection::AutoCommit() const
{
	return m_eAutoCommit;
}

/*virual */
SAString SAConnection::Option(const SAString& sOptionName) const
{
	SAString s = m_pOptions->get(sOptionName);
	return s.IsEmpty() && m_pSAPI ? m_pSAPI->Option(sOptionName) : s;
}

/*!
\return
A pointer to a base class ISAPI from which a family of DBMS implementation-specific classes are derived.
\see SAPI::NativeAPI
\throws SAException
*/
IsaAPI* SAConnection::NativeAPI() const SQLAPI_THROW(SAException)
{
	if (NULL == m_pSAPI)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return m_pSAPI->NativeAPI();
}

/*!
Returns a set of connection related handles of native DBMS client API.
\return
A pointer to a base class saConnectionHandles from which a family of
DBMS implementation-specific classes are derived.
\remarks
You have to use native API handles when you want to call DBMS specific API
functions which are not directly supported by the Library. API functions
usually need to receive one or more active handles as a parameter(s).
This method returns a pointer to the set of native API connection related handles.
To use API handles directly you have to downcast saConnectionHandles pointer
to the appropriate type and use its implementation-specific members.
If you need to use command related handles see SACommand::NativeHandles method.

See [Server Specific Guides](./servers) to know what
type cast you have to make and what additional header file you have to include
to work with specific DBMS client API. Note that for some DBMS using appropriate
type casting depends on an API version (that generally mean that you have to explicitly
check client version before casting, see SAPI::ClientVersion method).\n
To get more information about DBMS API functions and handles see this DBMS specific documentation.\n
Please be aware of the complications associated with making direct API calls, as the internal
logic of the SQLAPI++ Library is not used.
Besides, making direct API calls reduces an application's portability.
\throws SAException
*/
saConnectionHandles* SAConnection::NativeHandles() SQLAPI_THROW(SAException)
{
	ISAConnection* pISAConnection = m_pSAPI ? m_pSAPI->GetISAConnection(this) : NULL;
	if (NULL == pISAConnection)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	return pISAConnection->NativeHandles();
}

//////////////////////////////////////////////////////////////////////
// SACommand Class
//////////////////////////////////////////////////////////////////////

/*! \class SACommand
*
* A SACommand object may be used to query a database and return records,
* insert or update data, to manipulate the structure of a database, or
* to run a stored procedure.
*
* With the methods of a SACommand object you can do the following:
*   - Associate an opened connection with a SACommand object by using its SACommand::setConnection method.
*   - Define the executable text of the command (for example, a SELECT statement or
*		a stored procedure name) and the command type with the SACommand::setCommandText method.
*   - Bind query input variables assigning SAParam object(s) returning by SACommand::Param and
*		SACommand::ParamByIndex methods, or bind input variables using stream operator <<.
*   - Execute a command using Execute method.
*   - Check whether a result set exists using SACommand::isResultSet method, and fetch row
*		by row from it with the SACommand::FetchNext method. Get SAField objects with Field method and
*		access their descriptions and values.
*   - Receive output variables and access their values using SACommand::Param and SACommand::ParamByIndex methods.
*
* \remarks
* You can construct command based on the given connection, or with no associated SAConnection
* object using appropriate SACommand constructor. If you create new command with no connection,
* you need to use setConnection method before executing any other SACommand methods.
*
* To set command text use SACommand::setCommandText method. If the command has parameters, a set of
* SAParam objects creates implicitly. You can get the number of parameters with SACommand::ParamCount
* method and look them through (and assign) with SACommand::Param and SACommand::ParamByIndex methods. Values for
* the input parameters can also be supplied by operator <<.
*
* To prepare a command use Prepare method. If you will not prepare a command it will be
* prepared implicitly before execution. If needed a command will be implicitly opened.
* If, for some reason, you want to open a command explicitly use SACommand::Open method. To execute
* a command use SACommand::Execute method. A command will be implicitly closed in destructor. If, for some
* reason, you want to close a command explicitly use SACommand::Close method. To test whether a command
* is opened use SACommand::isOpened method.
*
* A command (an SQL statement or procedure) can have a result set after executing.
* To check whether a result set exists use SACommand::isResultSet method. If result set exists, a set
* of SAField objects created implicitly. SAField object contains full information about
* a field (name, type, size, etc.) and a field's value after fetching a row (SACommand::FetchNext method).
* You can get the number of fields with SACommand::FieldCount method and look them through with SACommand::Field
* method or operator [] .
*
* If command has output parameters, you can get them after a command execution using
* SACommand::Param and SACommand::ParamByIndex methods.
*
* \see
* SAConnection
*/

void SACommand::Init()
{
	m_pConnection = NULL;

	m_eCmdType = SA_CmdUnknown;
	m_bPrepared = false;
	m_bExecuted = false;
	m_bFieldsDescribed = false;
	m_bSelectBuffersSet = false;

	m_bParamsKnown = false;
	m_nPlaceHolderCount = 0;
	m_ppPlaceHolders = NULL;

	m_pParams = new saParams();
	m_nCurParamID = 0;

	m_pFields = new saFields();
}

/*!
\returns
A reference to a SAParam object.

\remarks
Normally you should not create parameters by yourself. The Library automatically
detects whether the command has parameters in terms of the command text and
implicitly creates a set of SAParam objects.

Nevertheless, if you call SACommand::CreateParam explicitly you have to delete
all SAParam objects created automatically by the Library before. Use
SACommand::DestroyParams method before the first call of SACommand::CreateParam method.

\see SACommand::DestroyParams SACommand::CommandText SACommand::setCommandText SACommand::CommandType SAParam
*/
SAParam& SACommand::CreateParam(
	const SAString& sName,
	SADataType_t eParamType,
	SAParamDirType_t eDirType/* = SA_ParamInput*/)
{
	return CreateParam(sName, eParamType, INT_MAX, 0, -1, -1, eDirType);
}

/*!
\returns
A reference to a SAParam object.

\remarks
Normally you should not create parameters by yourself. The Library automatically
detects whether the command has parameters in terms of the command text and
implicitly creates a set of SAParam objects.

Nevertheless, if you call SACommand::CreateParam explicitly you have to delete
all SAParam objects created automatically by the Library before. Use
SACommand::DestroyParams method before the first call of SACommand::CreateParam method.

\see SACommand::DestroyParams SACommand::CommandText SACommand::setCommandText SACommand::CommandType SAParam
*/
SAParam& SACommand::CreateParam(
	const SAString& sName,
	SADataType_t eParamType,
	int nNativeType,
	size_t nParamSize,
	int	nParamPrecision,
	int	nParamScale,
	SAParamDirType_t eDirType)
{
	return CreateParam(sName, eParamType, nNativeType,
		nParamSize, nParamPrecision, nParamScale, eDirType, sName, SIZE_MAX, SIZE_MAX);
}

SAParam& SACommand::CreateParam(
	const SAString& sName,
	SADataType_t eParamType,
	int nNativeType,
	size_t nParamSize,
	int	nParamPrecision,
	int	nParamScale,
	SAParamDirType_t eDirType,
	const SAString& sFullName,
	size_t nStart,	// param position in SQL statement
	size_t nEnd)	// param end position in SQL statemen
{
	m_bParamsKnown = true;

	SAParam* pRef = m_pParams->find(sName);

	if (!pRef)	// create param
	{
		pRef = new SAParam(this, sName, eParamType, nNativeType, nParamSize, nParamPrecision, nParamScale, eDirType);

		m_pParams->add(sName, pRef);
	}

	// create place holder
	sa_realloc((void**)&m_ppPlaceHolders, (m_nPlaceHolderCount + 1) * sizeof(saPlaceHolder*));
	m_ppPlaceHolders[m_nPlaceHolderCount] = new saPlaceHolder(sFullName, nStart, nEnd, pRef);
	++m_nPlaceHolderCount;

	return *pRef;
}

void SACommand::CreateField(
	const SAString& sName,
	SADataType_t eFieldType,
	int nNativeType,
	size_t nFieldSize,
	int nFieldPrecision,
	int nFieldScale,
	bool bFieldRequired,
	int nTotalFieldCount)
{
	SAField* pField = new SAField(this, m_pFields->size() + 1, sName,
		eFieldType, nNativeType, nFieldSize, nFieldPrecision, nFieldScale, bFieldRequired);
	m_pFields->add(pField, nTotalFieldCount);
}

void SACommand::UnDescribeParams()
{
	DestroyParams();
	m_bParamsKnown = false;
}

/*!
\remarks
The method destroys all parameters either created automatically by the Library or by user.

Normally you should not create and delete parameters by yourself. The Library
automatically detects whether the command has parameters, implicitly creates a set
of SAParam objects and then deletes them in SACommand destructor.

\see SACommand::CreateParam SAParam
*/
void SACommand::DestroyParams()
{
	while (m_nPlaceHolderCount)
		delete m_ppPlaceHolders[--m_nPlaceHolderCount];
	if (m_ppPlaceHolders)
	{
		::free(m_ppPlaceHolders);
		m_ppPlaceHolders = NULL;
	}
	m_pParams->clear();
}

void SACommand::DestroyFields()
{
	m_pFields->clear();

	m_bFieldsDescribed = false;
	m_bSelectBuffersSet = false;
}

// construct command with no associated connection
SACommand::SACommand() : nReserved(0)
{
	Init();

	// Try to omit unnecessary data initialization
	//setConnection(NULL);
	//setCommandText(_TSA(""));
}

// construct command based on the given connection
SACommand::SACommand(
	SAConnection* pConnection,
	const SAString& sSQL,
	SACommandType_t eCmdType)
{
	Init();

	setConnection(pConnection);
	setCommandText(sSQL, eCmdType);
}

/*!
Implicitly releases DBMS specific command resources and unlinks used SAConnection.
*/
SACommand::~SACommand()
{
	// we are in destructor, so no exception throwing
	try
	{
		setConnection(NULL);
	}
	catch (SAException&)
	{
		if (m_pConnection)
			m_pConnection->UnRegisterCommand(this);
	}

	UnDescribeParams();
	DestroyFields();

	delete m_pParams;
	delete m_pFields;
}

/*!
Indicates to which SAConnection object the specified SACommand object currently belongs.

\remarks
Use the Connection method to determine the SAConnection object associated whith the specified SACommand object.

To associate connection with the command call SACommand::setConnection method. Connection can also be associated in SACommand object constructor.

If you attempt to call any method on a SACommand object that requires database access with no valid connection, an error occurs.

\see SACommand::setConnection SAConnection
*/
SAConnection* SACommand::Connection() const
{
	return m_pConnection;
}

/*!
\remarks
Use the setConnection method to associate SACommand and SAConnection objects.
Only one connection can be associated with a command.

Connection for the command can also be set in a SACommand constructor.

To get associated SAConnection object use Connection method.

When you call setConnection method on SACommand object that already has associated
connection, the previous association will be correctly discarded (with closing
opened command if needed) and new connection will be set.

If you attempt to call any method on a SACommand object that requires database
access with no valid connection, an error occurs.

\see SAConnection
*/
void SACommand::setConnection(SAConnection* pConnection)
{
	if (m_pConnection)
	{
		if (isOpened())
			Close();
		m_pConnection->UnRegisterCommand(this);
	}

	m_pConnection = pConnection;
	if (m_pConnection)
		m_pConnection->RegisterCommand(this);
}

/*!
Opens the specified SACommand object.

\remarks
Use the method to open the command explicitly.

A command will be implicitly opened by any method that needs an open command,
therefore you don't have to call it explicitly.

To test whether a command is opened use SACommand::isOpened method.

\throws SAException

\see SACommand::isOpened SACommand::Close
*/
void SACommand::Open() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (m_pConnection && !m_pConnection->isConnected())
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	pISACursor->Open();
}

/*!
Tests whether the specified SACommand object is opened.

\returns
Returns true if the SACommand object is opened; otherwise false.

\see SACommand::Open SACommand::Close
*/
bool SACommand::isOpened()
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		return false;

	return pISACursor->IsOpened();
}

/*!
Closes the specified SACommand object.

\remarks
Use the method to close the command explicitly.

A command will be implicitly closed in destructor, so you don't have to call Close method explicitly.

\throws SAException

\see SACommand::isOpened SACommand::Open
*/
void SACommand::Close() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!pISACursor->IsOpened())
		return;

	UnPrepare();

	pISACursor->Close();
}

/*!
Closes the specified SACommand object without throwing SAException

\remarks
The method closes the command explicitly like SACommand::Close but doesn't throw SAException.

\see SACommand::isOpened SACommand::Open SACommand::Close
*/
void SACommand::Destroy()
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor || !pISACursor->IsOpened())
		return;

	try
	{
		UnPrepare();
	}
	catch (SAException&)
	{
	}

	pISACursor->Destroy();

	m_bPrepared = false;
	m_bExecuted = false;
}

/*!
Clears all DBMS related handles and sturctures but doesn't destroy them.

\remarks
Useful for Unix fork/exec based applications. Just the object is reset the copy
(and databases resources) can be used by the child process.
*/
void SACommand::Reset()
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		return;

	pISACursor->Reset();

	DestroyFields();
	UnDescribeParams();
}

void SACommand::ParseInputMarkers(
	SAString& sCmd,
	bool* pbSpacesInCmd)
{
	// remove all existing placeholders
	while (m_nPlaceHolderCount)
		delete m_ppPlaceHolders[--m_nPlaceHolderCount];
	if (m_ppPlaceHolders)
	{
		::free(m_ppPlaceHolders);
		m_ppPlaceHolders = NULL;
	}

	SAString sName, sFullName;

	const SAChar Literals[] = { '\'', '"', '`', 0 };
	const SAChar NameDelimiters[] = { '=', ' ', ',', ';', ')', '(', '[', ']', '\r', '\n', '\t', '+', '-', '*', '/', '>', '<', 0 };

	const SAChar* Value, * CurPos, * StartPos;
	SAChar CurChar;
	SAChar Literal = 0;
	bool EmbeddedLiteral = false;

	Value = sCmd;
	CurPos = Value;

	// simple test for StoredProc - no spaces
	if (pbSpacesInCmd)
		*pbSpacesInCmd = false;

	do
	{
		CurChar = *CurPos;
		// check that this command can not be a stored procedure
		if (pbSpacesInCmd)
		{
			if (!*pbSpacesInCmd && sa_istspace(CurChar) && !Literal)
				*pbSpacesInCmd = true;
		}
		if ((CurChar == _TSA('[')) && !Literal)
		{
			do
			{
				++CurPos;
				CurChar = *CurPos;
			} while ((CurChar != 0) && (CurChar != _TSA(']')));
		}
		if ((CurChar == _TSA('-')) && !Literal && (*(CurPos + 1) == _TSA('-'))) // -- comment till end of line
		{
			do
			{
				++CurPos;
				CurChar = *CurPos;
			} while ((CurChar != 0) && (CurChar != _TSA('\n')));
		}
		if ((CurChar == _TSA('/')) && !Literal && (*(CurPos + 1) == _TSA('*'))) // /* comment, last till */ 
		{
			do
			{
				++CurPos;
				CurChar = *CurPos;
			} while ((CurChar != 0) && !((CurChar == _TSA('/')) && (*(CurPos - 1) == _TSA('*'))));
		}
		if ((_TSA(':') == CurChar) && !Literal && (CurPos == Value || sa_tcschr(NameDelimiters, *(CurPos - 1))) &&
			(sa_istalpha((*(CurPos + 1))) || sa_istdigit((*(CurPos + 1))) || _TSA('_') == (*(CurPos + 1)) || sa_tcschr(Literals, *(CurPos + 1))))
		{
			if (CurPos != Value && _TSA('\\') == (*(CurPos - 1))) // check for escaped ':'
			{
				int nPos = (int)(CurPos - Value - 1);
				sCmd.Delete(nPos, 1);
				Value = sCmd;
				CurPos = Value + nPos;
			}
			else
			{
				StartPos = CurPos;
				while ((CurChar != 0) && (Literal || !sa_tcschr(NameDelimiters, CurChar)))
				{
					++CurPos;
					CurChar = *CurPos;
					if (CurChar && sa_tcschr(Literals, CurChar))
					{
						if (CurPos == StartPos + 1)
						{
							EmbeddedLiteral = true;
							Literal = !Literal;
						}
						else if (Literal)
						{
							Literal = 0;
							++CurPos;
							CurChar = *CurPos;
							break;
						}
					}
				}
				if (EmbeddedLiteral)
				{
					const SAChar* sTemp = StartPos + 1;
					const SAChar* sTempLast = CurPos - 1;
					if (*sTemp && sa_tcschr(Literals, *sTemp))
						++sTemp;
					if (*sTempLast && sa_tcschr(Literals, *sTempLast))
						--sTempLast;
					sName = SAString(sTemp, (int)(sTempLast - sTemp + 1));

					EmbeddedLiteral = false;
				}
				else
					sName = SAString(StartPos + 1, (int)(CurPos - StartPos - 1));

				sFullName = SAString(StartPos + 1, (int)(CurPos - StartPos - 1));

				CreateParam(
					sName,
					SA_dtUnknown,
					INT_MAX,	// native data type
					0, -1, -1,	// size, precision, scale
					SA_ParamInput,
					sFullName, (int)(StartPos - Value), (int)(CurPos - 1 - Value));
			}
		}
		else if (CurChar && sa_tcschr(Literals, CurChar))
		{
			if (!Literal)
				Literal = CurChar;
			else if (CurChar == Literal)
				Literal = 0;
		}
		++CurPos;
	} while (CurChar != 0);
}

void SACommand::ParseCmd(
	const SAString& sCmd,
	SACommandType_t eCmdType)
{
	UnDescribeParams();
	m_sCmd = sCmd;
	m_eCmdType = eCmdType;
	m_nCurParamID = 1;

	if (eCmdType == SA_CmdStoredProc)
		return;	// no parsing required if this is stored proc namare

	if (eCmdType == SA_CmdSQLStmtRaw)
	{
		m_bParamsKnown = true;
		return; // no parsing required if this is raw query
	}

	bool bSpacesInCmd;
	ParseInputMarkers(m_sCmd, &bSpacesInCmd);

	if (m_pParams->size() > 0)
	{
		if (m_eCmdType == SA_CmdUnknown)
			m_eCmdType = SA_CmdSQLStmt;
	}

	// still unknown
	if (m_eCmdType == SA_CmdUnknown)
	{
		if (bSpacesInCmd || sCmd.IsEmpty())
			m_eCmdType = SA_CmdSQLStmt;
		else
			m_eCmdType = SA_CmdStoredProc;
	}

	if (m_eCmdType == SA_CmdSQLStmt && !m_bParamsKnown)
		m_bParamsKnown = true;

	assert(m_eCmdType != SA_CmdUnknown);
}

void SACommand::UnSetCommandText()
{
	UnPrepare();

	UnDescribeParams();
	m_eCmdType = SA_CmdUnknown;
	m_sCmd.Empty();
}

/*!
\returns
The SAString object represents the command text.

\remarks
Use the method to return the command text declared in SACommand constructor or
setCommandText method.

\see SACommand::setCommandText SACommand::CommandType SAString
*/
SAString SACommand::CommandText() const
{
	return m_sCmd;
}

/*! Gets the command type currently associated with the SACommand object.
*
* \returns
* One of the following values from SACommandType_t enum.
*
* The CommandType method returns the command type value that was specified
* in SACommand constructor or setCommandText method. If you declared the command
* type value as SA_CmdUnknown (the default value) then command type is detected
* by the Library and the CommandType method returns this detected value.
*
* \remarks
* The command type can be explicitly set in SACommand constructor and setCommandText
* method, but it's not necessary to do it.
*
* \see
* SACommandType_t | CommandText
*/
SACommandType_t SACommand::CommandType() const
{
	return m_eCmdType;
}

void SACommand::UnExecute() SQLAPI_THROW(SAException)
{
	// notify DBMS client API
	// that it can release resources from previous execution
	if (m_bExecuted)
	{
		ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
		if (!pISACursor)
			throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

		pISACursor->UnExecute();
	}

	DestroyFields();
	m_nCurParamID = 1;

	m_bExecuted = false;
}

void SACommand::UnPrepare()
{
	UnExecute();

	m_bPrepared = false;
}

/*!
\remarks
Use the method to set the command text. Command text can also be set in
SACommand constructor.

It's not necessary to set a command type explicitly, because it is defined
automatically in terms of command text string. But if you still have any reason
to do it, use one of the SACommandType_t constants. To get command type use
CommandType method.

If the command is an SQL statement and it has parameters, a set of
SAParam objects creates implicitly.

\see SACommand::CommandType SAString SAParam SACommandType_t
*/
void SACommand::setCommandText(
	const SAString& sCmd,
	SACommandType_t eCmdType)
{
	UnSetCommandText();	// clean up
	ParseCmd(sCmd, eCmdType);
}

/*!
\remarks
The method compiles the command, but does not execute it. The method detects
syntax errors in command text and verifies the existence of database objects.

Execute method calls SACommand::Prepare method implicitly if needed,
therefore you don't have to call it explicitly.

\see SACommand::Execute
*/
void SACommand::Prepare() SQLAPI_THROW(SAException)
{
	if (m_bPrepared)
		return;

	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	UnPrepare();

	if (!isOpened())
		Open();

	pISACursor->Prepare(
		m_sCmd,
		m_eCmdType,
		m_nPlaceHolderCount, m_ppPlaceHolders);
	m_bPrepared = true;
}

/*!
\remarks
Use the method to execute the query or stored procedure specified in the command
text. Execute method calls SACommand::Prepare method implicitly if needed.
If the command has input parameters, they should be bound before calling
SACommand::Execute method. Input parameters represented by SAParam object.
To bind input variables assign a value to SAParam object returning by
SACommand::Param or SACommand::ParamByIndex methods or bind input variables
using stream operator <<.

A command (an SQL statement or procedure) can have a result set after executing.
To check whether a result set exists use SACommand::isResultSet method. If result
set exists, a set of SAField objects is created after command execution. Rows from
the result set can be fetched one by one using SACommand::FetchNext method. To
get field description or value use Field method.

Output parameters represented by SAParam objects. They are available after command
execution. To get parameter description or value use SACommand::Param or
SACommand::ParamByIndex methods.

\see SACommand::setCommandText SACommand::Prepare SACommand::RowsAffected
SACommand::isResultSet SACommand::FetchNext SAParam SAField
*/
void SACommand::Execute() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	UnExecute();

	// if not yet
	Prepare();

	// if not yet
	if (!m_bParamsKnown)
	{
		assert(m_eCmdType == SA_CmdStoredProc);
		GetParamsSP();
	}

	pISACursor->Execute(m_nPlaceHolderCount, m_ppPlaceHolders);
	m_bExecuted = true;
}

bool SACommand::isExecuted()
{
	return m_bExecuted;
}

/*!
Attempts to cancel the pending result set, or current statement execution.
The exact definition is vendor-dependent.

\remarks
The method can cancel the following types of processing on a statement:

A function running asynchronously on the statement.
A function running on the statement on another thread.
After an application calls a function asynchronously, it checks repeatedly to
determine whether it has finished processing. While the function is processing,
an application can call SACommand::Cancel to cancel the function.

In a multithread application, the application can cancel a function that is
running synchronously on a statement.

\see [Server Specific Guides](./servers)
*/
void SACommand::Cancel() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	pISACursor->Cancel();
}

/*!
\returns
True if the result set exists; otherwise false.

\see SACommand::Execute SACommand::FieldCount SACommand::Field SAField
*/
bool SACommand::isResultSet() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bExecuted)	// no need to disturb native API
		return false;

	return pISACursor->ResultSetExists();
}

/*!
\returns
True if the next row was fetched; otherwise false.

\remarks
Use the method to fetch row by row from the result set.

Each column of fetched row is represented by SAField object. If a result set exists
after the last command execution, a set of SAField objects is created implicitly.
To check whether a result set exists use isResultSet method. The method updates
value parts of SAField objects.

To get field description or value use SACommand::Field method.

\see SACommand::isResultSet SACommand::Field SACommand::FieldCount SAField
*/
bool SACommand::FetchNext() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bFieldsDescribed)
		DescribeFields();

	if (!m_bSelectBuffersSet)
	{
		pISACursor->SetSelectBuffers();
		m_bSelectBuffersSet = true;
	}

	bool bFetch = pISACursor->FetchNext();
	if (!bFetch)
	{
		if (!pISACursor->isSetScrollable() && pISACursor->ResultSetExists())	// new result set available?
		{
			DestroyFields();
			DescribeFields();
		}
	}
	return bFetch;
}

/*!
\returns
True if the row was fetched; otherwise false.

\remarks
Use the method to fetch the previous row from the result set.

Fething the previous result set row is possible only for the scrollable result set.
The related SACommand option should be set before the command executed if it's
mentioned in the [Server Specific Guides](./servers)

\see SACommand::isResultSet SACommand::Field SACommand::FieldCount SAField
*/
bool SACommand::FetchPrior() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bFieldsDescribed)
		DescribeFields();

	if (!m_bSelectBuffersSet)
	{
		pISACursor->SetSelectBuffers();
		m_bSelectBuffersSet = true;
	}

	return pISACursor->FetchPrior();
}

/*!
\returns
True if the row was fetched; otherwise false.

\remarks
Use the method to fetch the first row from the result set.

Fething the previous result set row is possible only for the scrollable result set.
The related SACommand option should be set before the command executed if it's
mentioned in the [Server Specific Guides](./servers)

\see SACommand::isResultSet SACommand::Field SACommand::FieldCount SAField
*/
bool SACommand::FetchFirst() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bFieldsDescribed)
		DescribeFields();

	if (!m_bSelectBuffersSet)
	{
		pISACursor->SetSelectBuffers();
		m_bSelectBuffersSet = true;
	}

	return pISACursor->FetchFirst();
}

/*!
\returns
True if the row was fetched; otherwise false.

\remarks
Use the method to fetch the last row from the result set.

Fething the previous result set row is possible only for the scrollable result set.
The related SACommand option should be set before the command executed if it's
mentioned in the [Server Specific Guides](./servers)

\see SACommand::isResultSet SACommand::Field SACommand::FieldCount SAField
*/
bool SACommand::FetchLast() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bFieldsDescribed)
		DescribeFields();

	if (!m_bSelectBuffersSet)
	{
		pISACursor->SetSelectBuffers();
		m_bSelectBuffersSet = true;
	}

	return pISACursor->FetchLast();
}

/*!
\returns
True if the row was fetched; otherwise false.

\remarks
Use the method to fetch the row from the specified result set position.

Fething the previous result set row is possible only for the scrollable result set.
The related SACommand option should be set before the command executed if it's
mentioned in the [Server Specific Guides](./servers)

\see SACommand::isResultSet SACommand::Field SACommand::FieldCount SAField
*/
bool SACommand::FetchPos(int offset, bool Relative/* = false*/) SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bFieldsDescribed)
		DescribeFields();

	if (!m_bSelectBuffersSet)
	{
		pISACursor->SetSelectBuffers();
		m_bSelectBuffersSet = true;
	}

	return pISACursor->FetchPos(offset, Relative);
}

/*!
Returns the number of rows affected by the last insert/update/delete command execution.

\remarks
Can also return the result set rows count, usually when the result set is cached at the client side.
*/
sa_uint64_t SACommand::RowsAffected() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!m_bExecuted)	// no need to disturb native API
		return sa_uint64_t(-1);

	return pISACursor->GetRowsAffected();
}

void SACommand::GetParamsSP()
{
	assert(m_bParamsKnown == false);
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!isOpened())
		Open();

	pISACursor->DescribeParamSP();
	m_bParamsKnown = true;
}
/*!
\remarks
The method returns the number of parameters created explicitly by using
SACommand::CreateParam method or (if parameters were not created before) creates
them implicitly (can query native API if needed and therefore can throw exception
on error) and returns the number of created parameters.

Command parameter is represented by SAParam object. You can look SAParam objects
through and assign their values with SACommand::Param and SACommand::ParamByIndex methods.
Values for the input parameters can also be supplied by operator << .

\see SACommand::setCommandText SACommand::CreateParam SACommand::Param SACommand::ParamByIndex SAParam
*/
int SACommand::ParamCount()
{
	if (!m_bParamsKnown)
	{
		assert(m_eCmdType == SA_CmdStoredProc);
		GetParamsSP();
	}
	return m_pParams->size();
}

/*!
\param i
A zero-based index of the requested parameter in the array of SAParam objects. It must be greater
than or equal to 0 and 1 less than the value returned by SACommand::ParamCount method.

\returns
A reference to a SAParam object.

\remarks
Normally you should use SACommand::Param method to access a parameter by its name or position
(in SQL statement). SACommand::ParamByIndex method can be used if, for example, you want to
walk through all the parameters.

If parameters were not created before calling SACommand::ParamParamByIndex method the Library
creates them implicitly (can query native API if needed and therefore can throw exception
on error) and then returns the specified parameter.

Passing a negative value of index or a value greater or equal than the value returned by
SACommand::ParamParamCount method will result in a failed assertion.

SAParam object contains full information about a parameter: name, type, size, etc. Values
for the input parameters can be assigned to SAParam object or supplied by operator << .

\see SACommand::CreateParam SACommand::Param SACommand::ParamCount SAParam
*/
SAParam& SACommand::ParamByIndex(int i)	// zero based index of C array
{
	if (!m_bParamsKnown)
	{
		assert(m_eCmdType == SA_CmdStoredProc);
		GetParamsSP();
	}
	return *m_pParams->ParamByIndex(i);
}

/*!
\returns
The command parameter specified by its position.

\param nParamByID
A position of parameter specified in the command text. Normally position is
a number stated in the command text after a colon (for example, 1 for :1, 5 for :5).

\returns
A reference to a SAParam object.

\remarks
Use the method to access a parameter by its position (in SQL statement). If,
for example, you want to walk through all the parameters use SACommand::ParamByIndex method.

If parameters were not created before calling SACommand::Param method the Library creates
them implicitly (can query native API if needed and therefore can throw exception on error)
and then returns the specified parameter.

Passing a value of name or position which does not specified in the command text will
throw an exception.

SAParam object contains full information about a parameter: name, type, size, etc. Values
for the input parameters can be assigned to SAParam object or supplied by operator << .

\see SACommand::CreateParam SACommand::ParamByIndex SACommand::ParamCount SAParam
*/
SAParam& SACommand::Param(int nParamByID)	// id in SQL statement, not in C array
{
	SAParam* pParam = m_pParams->Param(nParamByID);

	if (NULL == pParam)
	{
		SAString sParamByName; sParamByName.Format(_TSA("%d"), nParamByID);
		throw SAException(SA_Library_Error, SA_Library_Error_BindVarNotFound, m_sCmd, -1, IDS_BIND_VAR_NOT_FOUND, (const SAChar*)sParamByName);
	}

	return *pParam;
}

/*!
\returns
The command parameter specified by its name.

\param sParamByName
A string that represents a name of the requested parameter. Normally name
is a string stated in the command text after a colon (for example, 'city' for
:city, 'my city' for :"my city") or a parameter name in a stored procedure or function.

\returns
A reference to a SAParam object.

\remarks
Use the method to access a parameter by its name (in SQL statement). If,
for example, you want to walk through all the parameters use SACommand::ParamByIndex method.

If parameters were not created before calling SACommand::Param method the Library creates
them implicitly (can query native API if needed and therefore can throw exception on error)
and then returns the specified parameter.

Passing a value of name or position which does not specified in the command text will
throw an exception.

SAParam object contains full information about a parameter: name, type, size, etc. Values
for the input parameters can be assigned to SAParam object or supplied by operator << .

\see SACommand::CreateParam SACommand::ParamByIndex SACommand::ParamCount SAParam
*/
SAParam& SACommand::Param(const SAString& sParamByName)
{
	if (!m_bParamsKnown)
	{
		assert(m_eCmdType == SA_CmdStoredProc);
		GetParamsSP();
	}

	SAParam* pParam = m_pParams->Param(sParamByName);
	if (NULL == pParam && m_eCmdType == SA_CmdStoredProc)
		pParam = m_pParams->Param(SAString(_TSA("@")) + sParamByName);

	if (NULL == pParam)
	{
		throw SAException(SA_Library_Error, SA_Library_Error_BindVarNotFound, m_sCmd, -1, IDS_BIND_VAR_NOT_FOUND, (const SAChar*)sParamByName);
	}

	return *pParam;
}

/*!
\param pos
A reference to the SAPos object which represents the position
(by number or name) of input parameter in the command.

\remarks
This operator is used for associating data objects to the command object. Every
command object maintains an internal heterogeneous array of parameter objects -
this operator assigns values to parameter objects from this array.

Because of the operator returns a reference to a SACommand object you can chain
the operator e.g. cmd << 3 << 2.5 << "Istanbul";
*/
SACommand& SACommand::operator << (const SAPos& pos)
{
	m_sCurParamName = pos.m_sName;
	m_nCurParamID = sa_tstoi(m_sCurParamName);

	return *this;
}

/*!
\param null
If you want to assign null value to an input variable you have to include
SANull object in the chain of bind operators in place of null value.
*/
SACommand& SACommand::operator << (const SANull& /*null*/)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsNull();
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (bool Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsBool() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (short Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsShort() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (unsigned short Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsUShort() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (sa_int32_t Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsInt32() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (sa_uint32_t Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsUInt32() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (double Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsDouble() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SANumeric& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsNumeric() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (sa_int64_t Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsInt64() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (sa_uint64_t Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsUInt64() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SADateTime& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsDateTime() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.

The special overload for string constants
*/
SACommand& SACommand::operator << (const SAChar* Value)
{
	return operator << (SAString(Value));
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SAString& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsString() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SABytes& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsBytes() = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SALongBinary& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsLongBinary(
		Value.m_fnWriter,
		Value.m_nWriterPieceSize,
		Value.m_pAddlData) = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SALongChar& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsLongChar(
		Value.m_fnWriter,
		Value.m_nWriterPieceSize,
		Value.m_pAddlData) = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SABLob& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;


	param.setAsBLob(
		Value.m_fnWriter,
		Value.m_nWriterPieceSize,
		Value.m_pAddlData) = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SACLob& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsCLob(
		Value.m_fnWriter,
		Value.m_nWriterPieceSize,
		Value.m_pAddlData) = Value;
	return *this;
}

/*!
\param Value
A value of an input variable.
*/
SACommand& SACommand::operator << (const SAValueRead& Value)
{
	SAParam& param =
		m_nCurParamID >= 1 ? Param(m_nCurParamID) : Param(m_sCurParamName);
	m_nCurParamID++;

	param.setAsValueRead() = Value;
	return *this;
}

void SACommand::DescribeFields() SQLAPI_THROW(SAException)
{
	assert(m_bFieldsDescribed == false);

	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	DestroyFields();

	pISACursor->DescribeFields(&SACommand::CreateField);
	m_bFieldsDescribed = true;
}

/*!
\remarks
The method returns the number of fields created implicitly after the command
execution if a result set exists.

A field is represented by SAField object. You can get field value and description
using Field method or operator [ ] .

\see SACommand::Field SAField
*/
int SACommand::FieldCount() SQLAPI_THROW(SAException)
{
	if (!m_bFieldsDescribed)
		DescribeFields();

	return m_pFields->size();
}

/*!
\param nField
A one-based field number in a result set.

\returns
A reference to a SAField object.

\remarks
Use the method to access a field by its position in the result set.

Using nField value smaller than 1 and greater then the value returned by
SACommand::FieldCount method will result in a failed assertion.

A set of SAField objects creates implicitly after the command execution if
the result set exists. SAField object contains full information about a column:
name, type, size, value. SAField object can also be gotten by operator [ ] .

\see SACommand::FieldCount SAField
*/
SAField& SACommand::Field(int nField) SQLAPI_THROW(SAException) // 1-based field number in result set
{
	if (m_bExecuted && !m_bFieldsDescribed)
		DescribeFields();

	if (nField < 1 || nField > FieldCount())
		throw SAException(SA_Library_Error, SA_Library_Error_FieldNotFound, m_sCmd, -1, IDS_FIELD_WRONG_NUMBER, nField);

	return *m_pFields->ByIndex(nField - 1);
}

/*!
\param sField
A string that represents a name of the requested field.

\returns
A reference to a SAField object.

\remarks
Use the method to access a field by its name in the result set.

Using a non-existent field name will throw an exception.

A set of SAField objects creates implicitly after the command execution if
the result set exists. SAField object contains full information about a column:
name, type, size, value. SAField object can also be gotten by operator [ ] .

\see SAField
*/
SAField& SACommand::Field(const SAString& sField) SQLAPI_THROW(SAException)
{
	if (m_bExecuted && !m_bFieldsDescribed)
		DescribeFields();

	SAField* pField = m_pFields->ByName(sField);

	if (NULL == pField)
	{
		throw SAException(SA_Library_Error, SA_Library_Error_FieldNotFound, m_sCmd, -1, IDS_FIELD_NOT_FOUND, (const SAChar*)sField);
	}

	return *pField;
}

bool SACommand::FieldExists(const SAString& sField)
{
	if (m_bExecuted && !m_bFieldsDescribed)
		DescribeFields();

	return NULL != m_pFields->ByName(sField);
}

/*!
\param nField
A one-based field number in a result set.

\returns
A reference to a SAField object.

\remarks
Use the method to access a field by its position in the result set.

\see SACommand::Field
*/
SAField& SACommand::operator[](int nField) SQLAPI_THROW(SAException)	// 1-based field number in result set
{
	return Field(nField);
}

/*!
\param sField
A string that represents a name of the requested field.

\returns
A reference to a SAField object.

\remarks
Use the method to access a field by its name in the result set.

\see SACommand::Field
*/
SAField& SACommand::operator[](const SAString& sField) SQLAPI_THROW(SAException)
{
	return Field(sField);
}

/*virtual */
SAString SACommand::Option(const SAString& sOptionName) const
{
	SAString s = m_pOptions->get(sOptionName);
	return s.IsEmpty() && m_pConnection ? m_pConnection->Option(sOptionName) : s;
}

/*virtual */
SAString SAParam::Option(const SAString& sOptionName) const
{
	SAString s = m_pOptions->get(sOptionName);
	return s.IsEmpty() && m_pCommand ? m_pCommand->Option(sOptionName) : s;
}

/*virtual */
SAString SAField::Option(const SAString& sOptionName) const
{
	SAString s = m_pOptions->get(sOptionName);
	return s.IsEmpty() && m_pCommand ? m_pCommand->Option(sOptionName) : s;
}

/*!
\returns
A pointer to a base class saCommandHandles from which a family of DBMS
implementation-specific classes are derived.

\remarks
You have to use native API handles when you want to call DBMS specific API
functions which are not directly supported by the Library. API functions usually
need to receive one or more active handles as a parameter(s). The method returns
a pointer to the set of native API command related handles. To use API handles
directly you have to downcast saCommandHandles pointer to the appropriate type
and use its implementation-specific members. If you need to use connection related
handles see SAConnection::NativeHandles method.

See [Server Specific Guides](./servers) section to know what type cast you have to
make and what additional header file you have to include to work with specific DBMS
client API. Note that for some DBMS using appropriate type casting depends on an API
version (that generally mean that you have to explicitly check client version before
casting, see SAConnection::ClientVersion method).

To get more information about DBMS API functions and handles see this DBMS specific documentation.

Please be aware of the complications associated with making direct API calls, as the
internal logic of the SQLAPI++ Library is not used. Besides, making direct API calls
reduces an application's portability.
*/
saCommandHandles* SACommand::NativeHandles() SQLAPI_THROW(SAException)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	if (!isOpened())
		Open();

	return pISACursor->NativeHandles();
}

void SACommand::setBatchExceptionPreHandler(PreHandleException_t fnHandler, void* pAddlData)
{
	ISACursor* pISACursor = m_pConnection ? m_pConnection->GetISACursor(this) : NULL;
	if (!pISACursor)
		throw SAException(SA_Library_Error, SA_Library_Error_ClientNotSet, -1, IDS_CLIENT_NOT_SET);

	pISACursor->setBatchExceptionPreHandler(fnHandler, pAddlData);
}

/*private static */
int SACommand::CompareIdentifier(
	const SAString& sIdentifier1,
	const SAString& sIdentifier2)
{
#ifdef ID_CASE_SENSITIVE
	return sIdentifier1.Compare(sIdentifier2);
#else
	return sIdentifier1.CompareNoCase(sIdentifier2);
#endif
}

//////////////////////////////////////////////////////////////////////
// SAException Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAException::SAException(
	SAException* pNested,
	SAErrorClass_t eError,
	int nNativeError,
	const SAString& sCommandText,
	int nErrPos,
	const SAString& sMsg) :
	m_sMsg(sMsg),
	m_sCommandText(sCommandText),
	m_pErrText(NULL),
	nReserved(0)
{
	m_nErrPos = nErrPos;
	m_nNativeError = nNativeError;
	m_eErrorClass = eError;
	m_pNested = pNested;
}

SAException::SAException(
	SAException* pNested,
	SAErrorClass_t eError,
	int nNativeError,
	int nErrPos,
	const SAString& sMsg) :
	m_sMsg(sMsg),
	m_pErrText(NULL),
	nReserved(0)
{
	m_nErrPos = nErrPos;
	m_nNativeError = nNativeError;
	m_eErrorClass = eError;
	m_pNested = pNested;
}

SAException::SAException(
	SAException* pNested,
	SAErrorClass_t eError,
	int nNativeError,
	int nErrPos,
	const SAChar* lpszFormat, ...) :
	m_pErrText(NULL),
	nReserved(0)
{
	m_nErrPos = nErrPos;
	m_nNativeError = nNativeError;
	m_eErrorClass = eError;
	m_pNested = pNested;

	va_list argList;
	va_start(argList, lpszFormat);
	m_sMsg.FormatV(lpszFormat, argList);
	va_end(argList);
}

SAException::SAException(
	SAErrorClass_t eError,
	int nNativeError,
	int nErrPos,
	const SAString& sMsg) :
	m_sMsg(sMsg),
	m_pErrText(NULL),
	m_pNested(NULL),
	nReserved(0)
{
	m_nErrPos = nErrPos;
	m_nNativeError = nNativeError;
	m_eErrorClass = eError;
}

SAException::SAException(
	SAErrorClass_t eError,
	int nNativeError,
	const SAString& sCommandText,
	int nErrPos,
	const SAString& sMsg) :
	m_sMsg(sMsg),
	m_sCommandText(sCommandText),
	m_pErrText(NULL),
	m_pNested(NULL),
	nReserved(0)
{
	m_nErrPos = nErrPos;
	m_nNativeError = nNativeError;
	m_eErrorClass = eError;
}

SAException::SAException(
	SAErrorClass_t eError,
	int nNativeError,
	int nErrPos,
	const SAChar* lpszFormat, ...) :
	m_eErrorClass(eError),
	m_nNativeError(nNativeError),
	m_nErrPos(nErrPos),
	m_pErrText(NULL),
	m_pNested(NULL),
	nReserved(0)
{
	va_list argList;
	va_start(argList, lpszFormat);
	m_sMsg.FormatV(lpszFormat, argList);
	va_end(argList);
}

SAException::SAException(
	SAErrorClass_t eError,
	int nNativeError,
	const SAString& sCommandText,
	int nErrPos,
	const SAChar* lpszFormat, ...) :
	m_eErrorClass(eError),
	m_nNativeError(nNativeError),
	m_nErrPos(nErrPos),
	m_sCommandText(sCommandText),
	m_pErrText(NULL),
	m_pNested(NULL),
	nReserved(0)
{
	va_list argList;
	va_start(argList, lpszFormat);
	m_sMsg.FormatV(lpszFormat, argList);
	va_end(argList);
}

SAException::SAException(const SAException& other) : m_sMsg(other.m_sMsg), m_sCommandText(other.m_sCommandText), nReserved(0)
{
	m_nErrPos = other.m_nErrPos;
	m_nNativeError = other.m_nNativeError;
	m_eErrorClass = other.m_eErrorClass;

	m_pNested = NULL == other.m_pNested ? NULL : new SAException(*other.m_pNested);
	m_pErrText = NULL;
}

SAException& SAException::operator=(const SAException& other)
{
	if (this != &other)
	{
		nReserved = other.nReserved;
		m_eErrorClass = other.m_eErrorClass;
		m_nNativeError = other.m_nNativeError;
		m_nErrPos = other.m_nErrPos;
		m_sMsg = other.m_sMsg;
		m_sCommandText = other.m_sCommandText;
		if (NULL != m_pNested)
			delete m_pNested;
		m_pNested = NULL == other.m_pNested ? NULL : new SAException(*other.m_pNested);
	}

	return *this;
}

/*virtual */
SAException::~SAException()
{
	if (NULL != m_pNested)
		delete m_pNested;

	if (NULL != m_pErrText)
		delete m_pErrText;
}

/*!
\remarks
Call SAException::throwUserException method to use the throw/catch exception mechanism for application-specific exceptions
and to write formatted data to error text in the same way that sprintf formats data into a C-style character array.

SAException::throwUserException method throws an exception of SAUserException class derived from SQLAPI++ SAException class.
That's why user exception can be handled by usual SAException handler.
*/
void SQLAPI_CALLBACK SAException::throwUserException(
	int nUserCode, //!< An integer value of user-defined error code.
	const SAChar* lpszFormat, //!< A format-control string.
	...)
{
	va_list argList;
	va_start(argList, lpszFormat);
	SAString sMsg;
	sMsg.FormatV(lpszFormat, argList);
	va_end(argList);

	throw SAUserException(nUserCode, sMsg);
}

/*!
A SAException object handles the next error classes:

- User - generated errors
- Library errors
- DBMS API errors

The Library errors are generated by the Library itself. It can be like detecting some mistake in passing arguments to the
function or referencing the parameter with an inappropriate name. To get a Library - defined error text call ErrText method.

The DBMS API errors come to the Library from the DBMS Client or Server. In this case the Library returns an error code and
text Client - or Server - defined.To get error code and error text returned by the server call ErrNativeCode and ErrText methods.

The User - generated exception is "SQLAPI++ compatible" exception thrown by the user. To throw user exception use
SAException::throwUserException method.
*/
SAErrorClass_t SAException::ErrClass() const
{
	return m_eErrorClass;
}

/*!
\return
An integer value represents a native code associated with current error.

A native error code depends on a class of error.

If error class is DBMS API error the SAException::ErrNativeCode method returns error code received from DBMS Server or Client.
If error class is User-defined error the SAException::ErrNativeCode method returns an error code specified by user
(see SAException::throwUserException method). If error class is Library error the SAException::ErrNativeCode method
returns -1 or any special code defined in SALibraryErrorType_t enum.

\see
SAException::ErrClass
*/
int SAException::ErrNativeCode() const
{
	return m_nNativeError;
}

/*!
\returns
An integer value representing error position.

If a command object's associated SQL statement contains any syntax errors, an exception will be
thrown when you try to compile. ErrPos method returns the error position within the command string.

Not all DBMS servers allow to get error position. See Server specific notes to get detailed
information about returned value.

#### Server specific notes

DBMS server | SAException::ErrPos method returned value
------------|-----------------------------
Oracle      | Parse error offset.
SQL Server  | The number of line within SQL statement where error occurred.
Sybase      | The number of line within SQL statement where error occurred.
DB2         | -1. DB2 does not support this function.
Informix    | -1. Informix does not support this function.
InterBase   | -1. InterBase does not support this function.
SQLBase     | Character position of the syntax error within an SQL statement. The first character is position 0.
MySQL       | -1. MySQL does not support this function.
PostgreSQL  | -1. PostgreSQL does not support this function.
ODBC        | -1. ODBC does not support this function.
SQLite      | -1. SQLite does not support this function.
*/
int SAException::ErrPos() const
{
	return m_nErrPos;
}

/*!
\returns
A string of the single error description. To get the whole problem text call SAException::ErrText method.

\remarks
A error text depends on a class of error. If error class is Library error the SAException::ErrMessage method
returns Library-defined error text. If error class is DBMS API error the SAException::ErrMessage method returns
an error text gotten from DBMS Server or Client. If error class is User-defined error the SAException::ErrMessage
method returns an error text specified by user (see SAException::throwUserException method).
*/
const SAString& SAException::ErrMessage() const
{
	return m_sMsg;
}

/*!
\returns
Related SQL command text or empty string.

\remarks
When an error occured during a command execution the actual SQL command is saved inot SAException objects.
*/
const SAString& SAException::CommandText() const
{
	return m_sCommandText;
}

/*!
\returns
A string of the exception description. Includes descriptions for all exception related errors (all nested exception error messages).

\remarks
To get the single exception message call SAException::ErrMessage method.
*/
const SAString& SAException::ErrText() const
{
	const SAException* pNested = NestedException();
	if (NULL != pNested)
	{
		if (NULL == m_pErrText)
			m_pErrText = new SAString(ErrMessage());
		else
			*m_pErrText = ErrMessage();

		do
		{
			*m_pErrText += _TSA("\n") + pNested->ErrMessage();
			pNested = pNested->NestedException();
		} while (NULL != pNested);

		return *m_pErrText;
	}

	return ErrMessage();
}

/*!
\returns
SAException pointer or NULL if there is no any nested error occured.

\remarks
When several errors occured during a command execution they are collected into a chain of SAException objects.
The last SAException is thrown so it is possible to get and analize each error separately by using NestedException method.
*/
const SAException* SAException::NestedException() const
{
	return m_pNested;
}

SAUserException::SAUserException(int nUserCode, const SAString& sMsg) :
	SAException(SA_UserGenerated_Error, nUserCode, -1, sMsg)
{}

/*virtual */
SAUserException::~SAUserException()
{}

//////////////////////////////////////////////////////////////////////
// SAValue Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAValueRead::SAValueRead(SADataType_t eDataType) :
	m_eReaderMode(SA_LongOrLobReaderDefault),	// into internal buffer
	m_fnReader(NULL),
	m_nReaderWantedPieceSize(0),
	m_pReaderAddlData(NULL),
	m_pReaderBuf(NULL),
	m_nReaderAlloc(0),
	m_pbNull(&m_bInternalNull),
	m_pScalar(&m_InternalScalar),
	m_pNumeric(&m_InternalNumeric),
	m_pDateTime(&m_InternalDateTime),
	m_pInterval(&m_InternalInterval),
	m_pString(&m_InternalString),
	m_pCursor(&m_InternalCursor)
{
	m_eDataType = eDataType;

	// null indicator
	m_bInternalNull = true;
	// scalar types
	memset(&m_InternalScalar, 0, sizeof(m_InternalScalar));
	// an exact numeric value with a fixed precision and scale
	// Date time
	// variable length types (string, bytes, Longs and Lobs)
	// Cursor
}

SAValueRead::SAValueRead(const SAValueRead& vr) :
	m_eReaderMode(SA_LongOrLobReaderDefault),	// into internal buffer
	m_fnReader(NULL),
	m_nReaderWantedPieceSize(0),
	m_pReaderAddlData(NULL),
	m_pReaderBuf(NULL),
	m_nReaderAlloc(0),
	m_pbNull(&m_bInternalNull),
	m_pScalar(&m_InternalScalar),
	m_pNumeric(&m_InternalNumeric),
	m_pDateTime(&m_InternalDateTime),
	m_pInterval(&m_InternalInterval),
	m_pString(&m_InternalString),
	m_pCursor(&m_InternalCursor)
{
	*this = vr;
}

SAValueRead& SAValueRead::operator =(const SAValueRead& vr)
{
	m_eDataType = vr.m_eDataType;

	// null indicator
	*m_pbNull = *vr.m_pbNull;
	// scalar types
	memmove(m_pScalar, vr.m_pScalar, sizeof(m_InternalScalar));
	// an exact numeric value with a fixed precision and scale
	*m_pNumeric = *vr.m_pNumeric;
	// Date time
	*m_pDateTime = *vr.m_pDateTime;
	// Interval
	*m_pInterval = *vr.m_pInterval;
	// variable length types (string, bytes, Longs and Lobs)
	*m_pString = *vr.m_pString;
	// Cursor
	// we can't copy cursor if any

	return *this;
}

SAValueRead::~SAValueRead()
{
	if (m_pReaderBuf)
		::free(m_pReaderBuf);
}

/*! \class SAValue
SAValue is subsidiary class. It provides basic data writing services for SAParam object.
*/
SAValue::SAValue(SADataType_t eDataType) :
	SAValueRead(eDataType),
	m_bInternalUseDefault(false),		// do not pass "default value" flag by default
	m_pbUseDefault(&m_bInternalUseDefault),
	m_fnWriter(NULL),			// from internal buffer
	m_nWriterSize(0),			// by default blob will be bound by max avail Pieces
	m_pWriterAddlData(NULL),	// no data for default writer
	m_pWriterBuf(NULL),
	m_nWriterAlloc(0),
	m_nWriterWritten(0)
{}

SAValue::~SAValue()
{
	if (m_pWriterBuf)
		::free(m_pWriterBuf);
}

SADataType_t SAValueRead::DataType() const
{
	return m_eDataType;
}

bool SAValueRead::isNull() const
{
	return *m_pbNull;
}

void SAValue::setAsNull()
{
	*m_pbUseDefault = false;
	*m_pbNull = true;
}

void SAValue::setAsDefault()
{
	*m_pbUseDefault = true;
}

bool SAValue::isDefault() const
{
	return *m_pbUseDefault;
}

void SAValue::setAsUnknown()
{
	m_eDataType = SA_dtUnknown;
}

#define SAValueConvertScalar(targetType) case SA_dtBool: return (targetType)*(bool*)m_pScalar; case SA_dtShort: return (targetType)*(short*)m_pScalar; case SA_dtUShort: return (targetType)*(unsigned short*)m_pScalar; case SA_dtInt32: return (targetType)*(sa_int32_t*)m_pScalar; case SA_dtUInt32: return (targetType)*(sa_uint32_t*)m_pScalar; case SA_dtInt64: return (targetType)*(sa_int64_t*)m_pScalar; case SA_dtUInt64: return (targetType)*(sa_int64_t*)m_pScalar; case SA_dtDouble: return (targetType)*(double*)m_pScalar;

signed short SAValueRead::asShort() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(short)

	case SA_dtNumeric:
		return (short)(double)(*m_pNumeric);
	case SA_dtDateTime:
		return (short)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (short)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_SHORT_ERROR, (const SAChar*)*m_pString);
		return (short)d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to short from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to short from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

unsigned short SAValueRead::asUShort() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(unsigned short)

	case SA_dtNumeric:
		return (unsigned short)(double)(*m_pNumeric);
	case SA_dtDateTime:
		return (unsigned short)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (unsigned short)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_SHORT_ERROR, (const SAChar*)*m_pString);
		return (unsigned short)d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to short from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to short from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

short& SAValue::setAsShort()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtShort;
	return *(short*)m_pScalar;
}

unsigned short& SAValue::setAsUShort()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtUShort;
	return *(unsigned short*)m_pScalar;
}

sa_int32_t SAValueRead::asLong() const
{
	return asInt32();
}

sa_uint32_t SAValueRead::asULong() const
{
	return asUInt32();
}

sa_int32_t SAValueRead::asInt32() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(long)

	case SA_dtUnknown:
		assert(false);
		break;
	case SA_dtNumeric:
		return (sa_int32_t)(double)(*m_pNumeric);
	case SA_dtDateTime:
		return (sa_int32_t)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (sa_int32_t)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_LONG_ERROR, (const SAChar*)*m_pString);
		return (sa_int32_t)d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to long from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to long from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

sa_uint32_t SAValueRead::asUInt32() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(sa_uint32_t)

	case SA_dtNumeric:
		return (sa_uint32_t)(double)(*m_pNumeric);
	case SA_dtDateTime:
		return (sa_uint32_t)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (sa_uint32_t)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_LONG_ERROR, (const SAChar*)*m_pString);
		return (sa_uint32_t)d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to long from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to long from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

sa_int32_t& SAValue::setAsInt32()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtInt32;
	return *(sa_int32_t*)m_pScalar;
}

sa_uint32_t& SAValue::setAsUInt32()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtUInt32;
	return *(sa_uint32_t*)m_pScalar;
}

sa_int32_t& SAValue::setAsLong()
{
	return setAsInt32();
}

sa_uint32_t& SAValue::setAsULong()
{
	return setAsUInt32();
}

sa_int64_t SAValueRead::asInt64() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(sa_int64_t)

	case SA_dtUnknown:
		assert(false);
		break;
	case SA_dtNumeric:
		return (sa_int64_t)(*m_pNumeric);
	case SA_dtDateTime:
		return (sa_int64_t)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (sa_int64_t)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_INT8_ERROR, (const SAChar*)*m_pString);
		return (sa_int64_t)d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to long from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to long from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

sa_uint64_t SAValueRead::asUInt64() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(sa_uint64_t)

	case SA_dtNumeric:
		return (sa_uint64_t)(*m_pNumeric);
	case SA_dtDateTime:
		return (sa_uint64_t)(double)(*m_pDateTime);
	case SA_dtInterval:
		return (sa_uint64_t)(double)(*m_pInterval);
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_INT8_ERROR, (const SAChar*)*m_pString);
		return (sa_uint64_t)d;
	}
	case SA_dtBytes:
		// do not convert to long from bytes
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		// do not convert to long from Lob
	case SA_dtCursor:
	case SA_dtUnknown:
	default:
		assert(false);	// unknown type
		break;
	}

	return 0;
}

sa_int64_t& SAValue::setAsInt64()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtInt64;
	return *(sa_int64_t*)m_pScalar;
}

sa_uint64_t& SAValue::setAsUInt64()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtUInt64;
	return *(sa_uint64_t*)m_pScalar;
}

double SAValueRead::asDouble() const
{
	if (isNull())
		return 0;

	switch (m_eDataType)
	{
		SAValueConvertScalar(double)

	case SA_dtNumeric:
		return *m_pNumeric;
	case SA_dtDateTime:
		return *m_pDateTime;
	case SA_dtInterval:
		return *m_pInterval;
	case SA_dtString:
		// try to convert
	{
		SAChar* pEnd;
		double d = sa_tcstod(*m_pString, &pEnd);
		if (*pEnd != 0)
			throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_DOUBLE_ERROR, (const SAChar*)*m_pString);
		return d;
	}
	case SA_dtBytes:
		assert(false);	// do not convert to double from bytes
		break;
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		assert(false);	// do not convert to double from Lob
		break;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return 0;
}

double& SAValue::setAsDouble()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtDouble;
	return *(double*)m_pScalar;
}

const SANumeric& SAValueRead::asNumeric() const
{
	if (isNull())
	{
		*m_pNumeric = (double)0;
		return *m_pNumeric;
	}

	switch (m_eDataType)
	{
	case SA_dtBool:
		*m_pNumeric = (double) * (bool*)m_pScalar;
		break;
	case SA_dtShort: 
		*m_pNumeric = (double) * (short*)m_pScalar;
		break;
	case SA_dtUShort: 
		*m_pNumeric = (double) * (unsigned short*)m_pScalar;
		break;
	case SA_dtInt32:
		*m_pNumeric = (double) * (sa_int32_t*)m_pScalar;
		break;
	case SA_dtUInt32: 
		*m_pNumeric = (double) * (sa_uint32_t*)m_pScalar;
		break;
	case SA_dtDouble: 
		*m_pNumeric = (double) * (double*)m_pScalar;
		break;
	case SA_dtUInt64:
		*m_pNumeric = asUInt64();
		break;
	case SA_dtInt64:
		*m_pNumeric = asInt64();
		break;
	case SA_dtNumeric:
		return *m_pNumeric;
	case SA_dtDateTime:
		*m_pNumeric = (double)*m_pDateTime;
		break;
	case SA_dtInterval:
		*m_pNumeric = (double)*m_pInterval;
		break;
	case SA_dtString:
		// try to convert from const SAChar*
		*m_pNumeric = *m_pString;
		break;
	case SA_dtBytes:
		// do not convert to SANumeric from bytes
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		// do not convert to SANumeric from Lob
	case SA_dtCursor:
	case SA_dtUnknown:
	default:
		assert(false);	// unknown type
		*m_pNumeric = (double)0;
		break;
	}

	return *m_pNumeric;
}

SANumeric& SAValue::setAsNumeric()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtNumeric;
	return *m_pNumeric;
}

bool SAValueRead::asBool() const
{
	if (isNull())
		return false;

	switch (m_eDataType)
	{
	case SA_dtBool:
		return *(bool*)m_pScalar;
	case SA_dtShort:
		return *(short*)m_pScalar != 0;
	case SA_dtUShort:
		return *(short*)m_pScalar != 0;
	case SA_dtInt32:
		return *(sa_int32_t*)m_pScalar != 0;
	case SA_dtUInt32:
		return *(sa_uint32_t*)m_pScalar != 0;
	case SA_dtInt64:
		return *(sa_int64_t*)m_pScalar != 0;
	case SA_dtUInt64:
		return *(sa_uint64_t*)m_pScalar != 0;
	case SA_dtDouble:
		return *(double*)m_pScalar != 0;
	case SA_dtNumeric:
		return ((double)(*m_pNumeric) != 0.0);
	case SA_dtDateTime:
		// do not convert to bool from date/time
	case SA_dtInterval:
		// do not convert to bool from date interval
	case SA_dtString:
		// do not convert to bool from string
	case SA_dtBytes:
		// do not convert to bool from bytes
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		// do not convert to bool from Lob
	case SA_dtCursor:
	case SA_dtUnknown:
	default:
		assert(false);	// unknown type
		break;
	}

	return false;
}

bool& SAValue::setAsBool()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtBool;
	return *(bool*)m_pScalar;
}

const SADateTime& SAValueRead::asDateTime() const
{
	if (isNull())
	{
		*m_pDateTime = SADateTime();
		return *m_pDateTime;
	}

	switch (m_eDataType)
	{
	case SA_dtBool:
	case SA_dtShort:
	case SA_dtUShort:
	case SA_dtInt32:
	case SA_dtUInt32:
	case SA_dtInt64:
	case SA_dtUInt64:
	case SA_dtDouble:
	case SA_dtNumeric:
		*m_pDateTime = SADateTime(asDouble()); // convert scalar type to double first -> date/time
		break;
	case SA_dtDateTime:
		return *m_pDateTime;
	case SA_dtInterval:
		*m_pDateTime = (SADateTime::currentDateTimeWithFraction() + *m_pInterval);
		break;
	case SA_dtString:
	case SA_dtLongChar:
	case SA_dtCLob:
		m_pDateTime->ParseString(asString());
		break;
	case SA_dtBytes:
	case SA_dtLongBinary:
	case SA_dtBLob:
		m_pDateTime->ParseString(asBytes());
		break;
	case SA_dtCursor:
	case SA_dtUnknown:
		// do not convert to date/time from unknow type
	default:
		assert(false); // unknown type
		*m_pDateTime = SADateTime();
		break;
	}

	return *m_pDateTime;
}

SADateTime& SAValue::setAsDateTime()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtDateTime;
	return *m_pDateTime;
}

const SAInterval& SAValueRead::asInterval() const
{
	if (isNull())
	{
		*m_pInterval = SAInterval();
		return *m_pInterval;
	}

	switch (m_eDataType)
	{
	case SA_dtBool:
	case SA_dtShort:
	case SA_dtUShort:
	case SA_dtInt32:
	case SA_dtUInt32:
	case SA_dtInt64:
	case SA_dtUInt64:
	case SA_dtDouble:
	case SA_dtNumeric:
		*m_pInterval = SAInterval(asDouble());
		break;
	case SA_dtDateTime:
		*m_pInterval = (*m_pDateTime - SADateTime(0.0));
		break;
	case SA_dtInterval:
		return *m_pInterval;
	case SA_dtString:
	case SA_dtBytes:
		// do not convert to date/time from string
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		// do not convert to date/time from Blob
	case SA_dtCursor:
	case SA_dtUnknown:
	default:
		assert(false);	// unknown type
		*m_pInterval = SAInterval();
		break;
	}

	return *m_pInterval;
}

SAInterval& SAValue::setAsInterval()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtInterval;
	return *m_pInterval;
}

const SAString& SAValueRead::asString() const
{
	m_ConversionBuffer.Empty();

	if (isNull())
		return m_ConversionBuffer;

	size_t nLenInBytes;

	switch (m_eDataType)
	{
	case SA_dtBool:
		m_ConversionBuffer = (*(bool*)m_pScalar) ? _TSA("TRUE") : _TSA("FALSE");
		break;
	case SA_dtShort:
		m_ConversionBuffer.Format(_TSA("%hd"), *(short*)m_pScalar);
		break;
	case SA_dtUShort:
		m_ConversionBuffer.Format(_TSA("%hu"), *(unsigned short*)m_pScalar);
		break;
	case SA_dtInt32:
		m_ConversionBuffer.Format(_TSA("%d"), *(sa_int32_t*)m_pScalar);
		break;
	case SA_dtUInt32:
		m_ConversionBuffer.Format(_TSA("%u"), *(sa_uint32_t*)m_pScalar);
		break;
	case SA_dtInt64:
		m_ConversionBuffer.Format(
#ifdef __BORLANDC__
			_TSA("%Ld")
#else
			_TSA("%lld")
#endif
			, *(sa_int64_t*)m_pScalar);
		break;
	case SA_dtUInt64:
		m_ConversionBuffer.Format(
#ifdef __BORLANDC__
			_TSA("%Lu")
#else
			_TSA("%llu")
#endif
			, *(sa_uint64_t*)m_pScalar);
		break;
	case SA_dtDouble:	// 15-17 is the maximum precision of double
		m_ConversionBuffer.Format(_TSA("%.*g"), SAGlobals::doubleConvertPrecision(), *(double*)m_pScalar);
		break;
	case SA_dtNumeric:
		m_ConversionBuffer = m_pNumeric->operator SAString();
		break;
	case SA_dtDateTime:
		m_ConversionBuffer = m_pDateTime->operator SAString();
		break;
	case SA_dtInterval:
		m_ConversionBuffer = m_pInterval->operator SAString();
		break;
	case SA_dtString:
	case SA_dtLongChar:
	case SA_dtCLob:
		return *m_pString;
	case SA_dtBytes:
	case SA_dtLongBinary:
	case SA_dtBLob:
		// convert to hexadecimal string
		nLenInBytes = m_pString->GetBinaryLength();
		if (nLenInBytes)
		{
			m_ConversionBuffer = sa_bin2hex((const void*)*m_pString, nLenInBytes);
		}
		break;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return m_ConversionBuffer;
}

SAString& SAValue::setAsString()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtString;
	return *m_pString;
}

const SAString& SAValueRead::asBytes() const
{
	m_ConversionBuffer.Empty();

	if (isNull())
		return m_ConversionBuffer;

	switch (m_eDataType)
	{
	case SA_dtBool:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(bool));
		break;
	case SA_dtShort:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(short));
		break;
	case SA_dtUShort:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(unsigned short));
		break;
	case SA_dtInt32:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(sa_int32_t));
		break;
	case SA_dtUInt32:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(sa_uint32_t));
		break;
	case SA_dtInt64:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(sa_int64_t));
		break;
	case SA_dtUInt64:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(sa_uint64_t));
		break;
	case SA_dtDouble:
		m_ConversionBuffer = SAString((const void*)m_pScalar, (int)sizeof(double));
		break;
	case SA_dtNumeric:
		m_ConversionBuffer = SAString((const void*)m_pNumeric, (int)sizeof(SANumeric));
		break;
	case SA_dtDateTime:
		m_ConversionBuffer = SAString((const void*)m_pDateTime, (int)sizeof(SADateTime));
		break;
	case SA_dtInterval:
		m_ConversionBuffer = SAString((const void*)m_pInterval, (int)sizeof(SAInterval));
		break;
	case SA_dtString:
	case SA_dtBytes:
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		return *m_pString;
	case SA_dtCursor:
		assert(false);
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return m_ConversionBuffer;
}

SAString& SAValue::setAsBytes()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtBytes;
	return *m_pString;
}

const SAString& SAValueRead::asLongOrLob() const
{
	m_ConversionBuffer.Empty();

	if (isNull())
		return m_ConversionBuffer;

	SAString s;
	switch (m_eDataType)
	{
	case SA_dtBool:
	case SA_dtShort:
	case SA_dtUShort:
	case SA_dtInt32:
	case SA_dtUInt32:
	case SA_dtInt64:
	case SA_dtUInt64:
	case SA_dtDouble:
		assert(false);	// do not convert from scalar types
		break;
	case SA_dtNumeric:
		assert(false);	// do not convert from numeric
		break;
	case SA_dtDateTime:
		assert(false);	// do not convert from date/time
		break;
	case SA_dtInterval:
		assert(false);
		break;
	case SA_dtString:
	case SA_dtBytes:
	case SA_dtLongBinary:
	case SA_dtLongChar:
	case SA_dtBLob:
	case SA_dtCLob:
		return *m_pString;
	case SA_dtCursor:
		assert(false);	// do not convert from cursor
		break;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// unknown type
	}

	return m_ConversionBuffer;
}

const SAString& SAValueRead::asLongBinary() const
{
	return asLongOrLob();
}

const SAString& SAValueRead::asLongChar() const
{
	return asLongOrLob();
}

const SAString& SAValueRead::asBLob() const
{
	return asLongOrLob();
}

const SAString& SAValueRead::asCLob() const
{
	return asLongOrLob();
}

SAValueRead::operator bool() const
{
	return asBool();
}

SAValueRead::operator short() const
{
	return asShort();
}

SAValueRead::operator unsigned short() const
{
	return asUShort();
}

SAValueRead::operator sa_int32_t() const
{
	return asInt32();
}

SAValueRead::operator sa_uint32_t() const
{
	return asUInt32();
}

SAValueRead::operator sa_int64_t() const
{
	return asInt64();
}

SAValueRead::operator sa_uint64_t() const
{
	return asUInt64();
}

SAValueRead::operator double() const
{
	return asDouble();
}

SAValueRead::operator const SADateTime&() const
{
	return asDateTime();
}

SAValueRead::operator const SANumeric&() const
{
	return asNumeric();
}

SAValueRead::operator const SAInterval&() const
{
	return asInterval();
}

SAValueRead::operator const SAString&() const
{
	return asString();
}

SAValueRead::operator SACommand* () const
{
	return asCursor();
}

SAString& SAValue::setAsLongBinary(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterSize, void* pAddlData)
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtLongBinary;
	m_fnWriter = fnWriter;
	m_nWriterSize = nWriterSize;
	m_pWriterAddlData = pAddlData;
	return *m_pString;
}

SAString& SAValue::setAsLongChar(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterSize, void* pAddlData)
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtLongChar;
	m_fnWriter = fnWriter;
	m_nWriterSize = nWriterSize;
	m_pWriterAddlData = pAddlData;
	return *m_pString;
}

SAString& SAValue::setAsBLob(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterSize, void* pAddlData)
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtBLob;
	m_fnWriter = fnWriter;
	m_nWriterSize = nWriterSize;
	m_pWriterAddlData = pAddlData;
	return *m_pString;
}

SAString& SAValue::setAsCLob(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterSize, void* pAddlData)
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtCLob;
	m_fnWriter = fnWriter;
	m_nWriterSize = nWriterSize;
	m_pWriterAddlData = pAddlData;
	return *m_pString;
}

SACommand* SAValueRead::asCursor() const
{
	if (isNull())
		return NULL;

	switch (m_eDataType)
	{
	case SA_dtCursor:
		return m_pCursor;
	case SA_dtUnknown:
		assert(false);
		break;
	default:
		assert(false);	// do not convert from any type other then cursor
	}

	return NULL;
}

SACommand*& SAValue::setAsCursor()
{
	*m_pbUseDefault = false;
	*m_pbNull = false;
	m_eDataType = SA_dtCursor;
	return m_pCursor;
}

SAValueRead& SAValue::setAsValueRead()
{
	*m_pbUseDefault = false;
	return *this;
}

void SAValueRead::setLongOrLobReaderMode(SALongOrLobReaderModes_t eMode)
{
	m_eReaderMode = eMode;
}

SALongOrLobReaderModes_t SAValueRead::LongOrLobReaderMode() const
{
	return m_eReaderMode;
}

size_t SAValueRead::PrepareReader(
	size_t nExpectedSizeMax,	// to optimaze buf allocation for internal buffer, 0 = unknown
	size_t nCallerMaxSize,	// max Piece that can be proceeced by API
	unsigned char*& pBuf,
	saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize,
	void* pReaderAddlData,
	bool bAddSpaceForNull)
{
	m_fnReader = fnReader;
	m_nReaderWantedPieceSize = nReaderWantedPieceSize;
	m_pReaderAddlData = pReaderAddlData;

	m_nExpectedSizeMax = nExpectedSizeMax;
	m_nReaderRead = 0l;
	m_nPieceSize = sa_min(m_nReaderWantedPieceSize ? m_nReaderWantedPieceSize : MIN_DATA_BUFFER_SIZE, nCallerMaxSize);

	if (m_fnReader == NULL)	// prepare internal buffer
	{
		// if max size of data is known then alloc the whole buffer at once
		// otherwise allocate space for one piece of data
		size_t nPrepareSize = nExpectedSizeMax ? nExpectedSizeMax : m_nPieceSize;
		pBuf = (unsigned char*)m_pString->GetBinaryBuffer(nPrepareSize);

		return sa_min(m_nPieceSize, nPrepareSize);
	}

	// prepare buffer for user supplied handler
	if (m_nReaderAlloc < m_nPieceSize + (bAddSpaceForNull ? sizeof(SAChar) : 0))
	{
		size_t n = m_nPieceSize + (bAddSpaceForNull ? sizeof(SAChar) : 0);
		sa_realloc((void**)&m_pReaderBuf, n);
		m_nReaderAlloc = n;
	}
	pBuf = m_pReaderBuf;

	return m_nPieceSize;
}

void SAValueRead::InvokeReader(
	SAPieceType_t ePieceType,
	unsigned char*& pBuf,
	size_t nPieceLen)
{
	m_nReaderRead += nPieceLen;
	assert(m_nExpectedSizeMax == 0 || m_nReaderRead <= m_nExpectedSizeMax);

	if (m_fnReader == NULL)
	{
		// data was fetched into internal buffer, just prepare for next iteration
		m_pString->ReleaseBinaryBuffer(m_nReaderRead);

		if (ePieceType != SA_OnePiece && ePieceType != SA_LastPiece)
		{
			if (m_nExpectedSizeMax == 0)	// blob size was unknown
			{
				// expand buffer == prepare it for the next iteration
				// buffer can be relocated, we are ready
				pBuf = (unsigned char*)m_pString->GetBinaryBuffer(m_nReaderRead + m_nPieceSize);
				pBuf += m_nReaderRead;
			}
			else	// buffer is big enough, just increase the pointer == prepare it for the next iteration
				pBuf += nPieceLen;
		}
	}
	else
	{
		// call user supplied handler
		assert(nPieceLen <= m_nReaderAlloc);
		m_fnReader(ePieceType, pBuf, nPieceLen, m_nExpectedSizeMax, m_pReaderAddlData);
	}
}

size_t SAValue::InvokeWriter(
	SAPieceType_t& ePieceType,
	size_t nCallerMaxSize,
	void*& pBuf)
{
	assert(!isNull());

	size_t nSize = sa_min(m_nWriterSize ? m_nWriterSize :
		(m_fnWriter == NULL ? sa_max(m_pString->GetBinaryLength(), (size_t)0x1) : MIN_DATA_BUFFER_SIZE), nCallerMaxSize);
#ifdef SA_UNICODE
	if (nSize > 0)
	{
		nSize = ((nSize - 1) / sizeof(SAChar) + 1) * sizeof(SAChar);
	}
#endif

	if (ePieceType == SA_FirstPiece)
		m_nWriterWritten = 0l;

	if (m_nWriterAlloc < nSize)
	{
		sa_realloc((void**)&m_pWriterBuf, nSize);
		m_nWriterAlloc = nSize;
	}
	pBuf = m_pWriterBuf;

	size_t nWritten = 0l;
	if (m_fnWriter == NULL)	// use internal buffer
	{
		nWritten = m_pString->GetBinaryLength() > m_nWriterWritten ?
			sa_min(nSize, m_pString->GetBinaryLength() - m_nWriterWritten) : 0l;

		memcpy(m_pWriterBuf, ((const unsigned char*)(const void*)*m_pString) +
			m_nWriterWritten, nWritten);

		m_nWriterWritten += nWritten;

		if (m_nWriterWritten < m_pString->GetBinaryLength())
			ePieceType = SA_NextPiece;
		else
			ePieceType = SA_LastPiece;
	}
	else
	{
		nWritten = m_fnWriter(ePieceType, m_pWriterBuf, nSize, m_pWriterAddlData);
		m_nWriterWritten += nWritten;

		if (ePieceType == SA_FirstPiece)
			ePieceType = SA_NextPiece;
	}

	return nWritten;
}

void SAValueRead::setDataStorage(void* pStorage, SADataType_t eDataType)
{
	m_eDataType = eDataType;

	if (pStorage)
	{
		m_pScalar = pStorage;
		m_pNumeric = (SANumeric*)pStorage;
		m_pDateTime = (SADateTime*)pStorage;
		m_pInterval = (SAInterval*)pStorage;
		m_pString = (SAString*)pStorage;
		m_pCursor = (SACommand*)pStorage;
	}
	else
	{
		m_pScalar = &m_InternalScalar;
		m_pNumeric = &m_InternalNumeric;
		m_pDateTime = &m_InternalDateTime;
		m_pInterval = &m_InternalInterval;
		m_pString = &m_InternalString;
		m_pCursor = &m_InternalCursor;
	}
}

void SAValueRead::setIndicatorStorage(bool* pStorage)
{
	if (pStorage)
		m_pbNull = pStorage;
	else
		m_pbNull = &m_bInternalNull;
}

//////////////////////////////////////////////////////////////////////
// SAParam Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAParam::SAParam(
	SACommand* pCommand,
	const SAString& sName,
	SADataType_t eParamType,
	int nNativeType,
	size_t nParamSize,
	int	nParamPrecision,
	int	nParamScale,
	SAParamDirType_t eDirType) :
	SAValue(eParamType),
	m_pCommand(pCommand),
	m_sName(sName),
	m_eParamType(eParamType),
	m_nNativeType(nNativeType),
	m_nParamSize(nParamSize),
	m_nParamPrecision(nParamPrecision),
	m_nParamScale(nParamScale),
	m_eDirType(eDirType)
{}

/*virtual */
SAParam::~SAParam()
{}

/*!
After a command execution all output parameters are updated by their values, including Long and
BLob(CLob) parameters. If you want to control piecewise reading of Long or BLob(CLob) data you
should do the following:

- Before a command execution set \ref SA_LongOrLobReaderManual reading mode
  (see SAValueRead::setLongOrLobReaderMode) for Long or BLob(CLob) parameters you want to process by user defined
  function(s). After that SQLAPI++ will skip reading output Long and BLob(CLob) parameters that you set to be read manually.
- After command execution use SAParam::ReadLongOrLob method for each output parameter defined to be read manually.

\ref ReadLongOrLob method will repeatedly call user defined function of type \ref saLongOrLobReader_t.

To get more information about reading Long and BLob(CLob) data see [Query examples - Step 6](../Examples/step6.cpp)</a>.

Note, that if the command has result set(s) (it is possible in some servers, see [Server Specific Guides](./servers)
then output parameters are available only after all result sets are completely processed using SACommand::FetchNext method.
*/
void SAParam::ReadLongOrLob(
	saLongOrLobReader_t fnReader, //!< The name of user function used for Long or BLob(CLob) data reading. 
	size_t nReaderWantedSize, //!< Size of piece of data user want to get to callback function.
	void* pAddlData /*!< Additional data, passed to callback function.*/)
{
	assert(m_pCommand);
	ISACursor* pISACursor = m_pCommand->Connection()->GetISACursor(m_pCommand);
	assert(pISACursor);

	void* pValue;
	size_t nParamBufSize;
	pISACursor->GetParamBuffer(*this, pValue, nParamBufSize);
	pISACursor->ReadLongOrLOB(ISACursor::ISA_ParamValue, *this, pValue, nParamBufSize, fnReader, nReaderWantedSize, pAddlData);
}

const SAString& SAParam::Name() const
{
	return m_sName;
}

SADataType_t SAParam::ParamType() const
{
	return m_eParamType;
}

/*!
\remarks
Normally you should not call this method explicitly. The Library automatically detects parameter's
data type and implicitly creates an appropriate SAParam object.
*/
void SAParam::setParamType(SADataType_t eParamType)
{
	m_eParamType = eParamType;
}

/*!
\remarks
Use ParamNativeType method if you need to know the original data type code of the parameter as it was reported by native API.
*/
int SAParam::ParamNativeType() const
{
	return m_nNativeType;
}

/*!
\remarks
Normally you should not call this method explicitly. The Library automatically detects parameter's
native type and implicitly creates an appropriate SAParam object.
*/
void SAParam::setParamNativeType(int nNativeType /*!< The original data type code of the parameter as it is expected by native API.*/)
{
	m_nNativeType = nNativeType;
}

size_t SAParam::ParamSize() const
{
	return m_nParamSize;
}

/*!
\remarks
Normally you should not call this method explicitly. The Library automatically detects
parameter's data size and implicitly creates an appropriate SAParam object.
*/
void SAParam::setParamSize(size_t nParamSize)
{
	m_nParamSize = nParamSize;
}

/*!
\remarks
Usually the Library automatically detects parameter's direction type and implicitly creates an
appropriate SAParam object. But not all of DBMS clients/servers provide complete parameters information.
*/
SAParamDirType_t SAParam::ParamDirType() const
{
	return m_eDirType;
}

bool SAParam::isInput() const
{
	return (SA_ParamInput == m_eDirType || SA_ParamInputOutput == m_eDirType);
}

bool SAParam::isOutput() const
{
	return (SA_ParamOutput == m_eDirType || SA_ParamInputOutput == m_eDirType);
}

/*!
\remarks
Usually you should not define parameter's direction type by yourself. The Library automatically
detects parameter's direction type and implicitly creates an appropriate SAParam object.
But not all of DBMS clients/servers provide complete parameters information. In that situation
programmer need to describe parameter's direction type explicitly. See server specific notes for details.

### Server specific notes

#### Sybase
Sybase ASE server does not provide information about parameter's direction type, that's why
SQLAPI++ Library defines all parameters (except status result code) as input (SA_ParamInput).
If you have input-output parameters in the procedure you have to call SAParam::setParamDirType
method for these parameters before command execution and set parameter's direction type explicitly.
You shouldn't call this method for procedure status result code because it is detected correctly
(as SA_ParamReturn) by the Library.

There is no need to call this method for Sybase ASA because all parameters are detected correctly
automatically (including the direction type).
*/
void SAParam::setParamDirType(SAParamDirType_t eParamDirType /*!< Defines parameter's direction type. */)
{
	m_eDirType = eParamDirType;
}

/*!
Returns precision of the parameter value (the total number of allowable digits).
*/
int SAParam::ParamPrecision() const
{
	return m_nParamPrecision;
}

/*!
\remarks
Normally you should not call this method explicitly. The Library automatically detects
parameter's precision and implicitly creates an appropriate SAParam object.
*/
void SAParam::setParamPrecision(int nParamPrecision /*!< The total number of allowable digits.*/)
{
	m_nParamPrecision = nParamPrecision;
}

/*!
\remark
Returns scale of the parameter value (the number of digits to the right of the decimal point).
*/
int SAParam::ParamScale() const
{
	return m_nParamScale;
}

/*!
\remarks
Normally you should not call this method explicitly. The Library automatically detects
parameter's scale and implicitly creates an appropriate SAParam object.
*/
void SAParam::setParamScale(int nParamScale /*!<  The number of digits to the right of the decimal point.*/)
{
	m_nParamScale = nParamScale;
}

//////////////////////////////////////////////////////////////////////
// SAField Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAField::SAField(
	SACommand* pCommand,
	int nPos,	// 1-based
	const SAString& sName,
	SADataType_t eFieldType,
	int nNativeType,
	size_t nFieldSize,
	int nFieldPrecision,
	int nFieldScale,
	bool bFieldRequired) :
	SAValueRead(eFieldType),
	m_pCommand(pCommand),
	m_nPos(nPos),
	m_sName(sName),
	m_eFieldType(eFieldType),
	m_nNativeType(nNativeType),
	m_nFieldSize(nFieldSize),
	m_nFieldPrecision(nFieldPrecision),
	m_nFieldScale(nFieldScale),
	m_bFieldRequired(bFieldRequired)
{}

/*virtual */
SAField::~SAField()
{}

/*!
When you call SACommand::FetchNext method (after a command execution) all fields are updated by their values,
including Long and BLob(CLob) fields. If you want to control piecewise reading of Long or BLob(CLob) data you should do the following:

- After a command execution set \ref SA_LongOrLobReaderManual reading mode
  (see SAValueRead::setLongOrLobReaderMode) or Long or BLob(CLob) fields you want to process by user defined function(s).
  After that each SACommand::FetchNext call will skip reading Long and BLob(CLob) fields that you set to be read manually.
- After calling SACommand::FetchNext method use ReadLongOrLob method for each field defined to be read manually.

\ref ReadLongOrLob method will repeatedly call user defined function of type \ref saLongOrLobReader_t.

To get more information about reading Long and BLob(CLob) data see <a href="../Examples/step6.cpp">Query examples - Step 6</a>.
*/
void SAField::ReadLongOrLob(
	saLongOrLobReader_t fnReader, //!< The name of user function used for Long or BLob(CLob) data reading.
	size_t nReaderWantedSize, //!< Size of piece of data user want to get to callback function.
	void* pAddlData /*!< Additional data, passed to callback function. */)
{
	ISACursor* pISACursor = m_pCommand->Connection()->GetISACursor(m_pCommand);
	assert(pISACursor);

	void* pValue;
	size_t nFieldBufSize;
	pISACursor->GetFieldBuffer(Pos(), pValue, nFieldBufSize);

	pISACursor->ReadLongOrLOB(ISACursor::ISA_FieldValue, *this, pValue, nFieldBufSize, fnReader, nReaderWantedSize, pAddlData);

	if (m_pReaderBuf)
	{
		::free(m_pReaderBuf);
		m_pReaderBuf = NULL;
		m_nReaderAlloc = 0l;
	}
}

int SAField::Pos() const
{
	return m_nPos;
}

const SAString& SAField::Name() const
{
	return m_sName;
}

SADataType_t SAField::FieldType() const
{
	return m_eFieldType;
}

/*!
Returns native type code of the field.

\remarks
Use the method if you need to know the original data type code of the field as it was reported by native API.
*/
int SAField::FieldNativeType() const
{
	return m_nNativeType;
}
size_t SAField::FieldSize() const
{
	return m_nFieldSize;
}

/*!
\remarks
Returns precision of the field value (the total number of allowable digits).
*/
int SAField::FieldPrecision() const
{
	return m_nFieldPrecision;
}

/*!
\remarks
Returns scale of the field value(the number of digits to the right of the decimal point).
*/
int SAField::FieldScale() const
{
	return m_nFieldScale;
}

/*!
\remarks
Returns false if the field value can be null; true otherwise.
*/
bool SAField::isFieldRequired() const
{
	return m_bFieldRequired;
}

void SAField::setFieldSize(int nSize)
{
	m_nFieldSize = nSize;
}

void SAField::setFieldType(SADataType_t eType)
{
	m_eDataType = m_eFieldType = eType;
}


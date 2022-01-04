//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <oraAPI.h>
#include "oraClient.h"

typedef unsigned char OraDATE_t[7];
typedef unsigned char OraVARNUM_t[22];

//////////////////////////////////////////////////////////////////////
// IoraConnection Class
//////////////////////////////////////////////////////////////////////

typedef enum SAOraTempLobSupport
{
	SA_OCI8TempLobSupport_Unknown,
	SA_OCI8TempLobSupport_True,
	SA_OCI8TempLobSupport_False,
	_SA_OCI8TempLobSupport_Reserverd = (int)(((unsigned int)(-1)) / 2)
} SAOraTempLobSupport_t;

class IoraConnection : public ISAConnection
{
	friend class IoraCursor;

	oraConnectionHandles m_handles;

	bool m_bUseTimeStamp;

	sb4 m_mb_cur_max;

	SAOraTempLobSupport_t m_eOra8TempLobSupport;
	bool IsTemporaryLobSupported();

	enum MaxLong
	{
		MaxLongPiece = (unsigned int)SA_DefaultMaxLong
	};

	static void CnvtNumericToInternal(const SANumeric& numeric,
		OraVARNUM_t& Internal);
	static void CnvtInternalToDateTime(SADateTime& date_time,
		const OraDATE_t* pInternal);
	static void CnvtDateTimeToInternal(const SADateTime& date_time,
		OraDATE_t* pInternal);

	SAIsolationLevel_t m_eSwitchToIsolationLevelAfterCommit;
	void issueIsolationLevel(SAIsolationLevel_t eIsolationLevel);

	void CnvtInternalToCursor(SACommand& Cursor, const OCIStmt* pInternal);
	void PostInit();

public:
	oraAPI& DBAPI() const;
	OCIEnv* getOCIEnv() const;
	sb4 mb_cur_max() { return m_mb_cur_max; };

protected:
	virtual ~IoraConnection();

public:
	IoraConnection(SAConnection* pSAConnection);

	virtual long GetServerVersion() const;
	virtual SAString GetServerVersionString() const;

	virtual bool IsConnected() const;
	virtual void Connect(const SAString& sDBString, const SAString& sUserID,
		const SAString& sPassword, saConnectionHandler_t fHandler);
	virtual void Disconnect();
	virtual void Destroy();
	virtual void Reset();

	virtual void setAutoCommit(SAAutoCommit_t eAutoCommit);
	virtual void Commit();
	virtual void Rollback();

	virtual saConnectionHandles* NativeHandles();

	virtual ISACursor* NewCursor(SACommand* m_pCommand);

	virtual void CnvtInternalToDateTime(SADateTime& date_time,
		const void* pInternal, int nInternalSize, int nNativeDataType);

	void CnvtDateTimeToInternal(const SADateTime& date_time,
		OCIDateTime* pInternal);

	virtual void CnvtInternalToCursor(SACommand* pCursor,
		const void* pInternal);
	virtual void setIsolationLevel(SAIsolationLevel_t eIsolationLevel);

	virtual void CnvtInternalToNumeric(SANumeric& numeric,
		const void* pInternal, int nInternalSize);

	virtual void CnvtInternalToInterval(SAInterval& interval,
		const void* pInternal, int nInternalSize);

	virtual bool IsAlive() const;

public:
	void Attach(oraExternalConnection& extConnection);
	void Detach();
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IoraConnection::IoraConnection(SAConnection* pSAConnection) :
	ISAConnection(pSAConnection)
{
	Reset();
}

IoraConnection::~IoraConnection()
{
}

oraAPI& IoraConnection::DBAPI() const
{
	return *((oraAPI*)m_pSAConnection->NativeAPI());
}

OCIEnv* IoraConnection::getOCIEnv() const
{
	return NULL == m_handles.m_pOCIEnv ? DBAPI().m_pOCIEnv : m_handles.m_pOCIEnv;
}

/*virtual */
long IoraConnection::GetServerVersion() const
{
	return SAExtractVersionFromString(GetServerVersionString());
}

/*virtual */
SAString IoraConnection::GetServerVersionString() const
{
	SAString sVersion;

	// From Oracle docs: first parameter: The service context handle or the server context handle.
	// But we use service context handle because:
	// 1) if server context handle is used
	// 2) if Oracle is in proccess of shutting down
	// 3) if we call Iora8Connection::GetServerVersionString()
	// 4) next call to Iora8Connection::Disconnect() will make access violation
	// With service context handle all works fine
#ifdef SA_UNICODE
	if (DBAPI().UseUCS2())
	{
		utext szVersion[1024];
		DBAPI().Check(DBAPI().OCIServerVersion(
			m_handles.m_pOCISvcCtx, //m_handles.m_pOCIServer
			m_handles.m_pOCIError,
			(text*)szVersion, 1024,
			OCI_HTYPE_SVCCTX),//OCI_HTYPE_SERVER
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		sVersion.SetUTF16Chars(szVersion, SIZE_MAX);
	}
	else
#endif
	{
		char szVersion[1024];
		DBAPI().Check(
			DBAPI().OCIServerVersion(
				m_handles.m_pOCISvcCtx, //m_handles.m_pOCIServer
				m_handles.m_pOCIError, (text*)szVersion, 1024,
				OCI_HTYPE_SVCCTX), //OCI_HTYPE_SERVER
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		sVersion = szVersion;
	}

	return sVersion;
}


/*static */
void IoraConnection::CnvtInternalToDateTime(SADateTime& /*date_time*/,
	const OraDATE_t* /*pInternal*/)
{

}

/*virtual */
void IoraConnection::CnvtInternalToInterval(SAInterval& /*interval*/,
	const void* /*pInternal*/, int /*nInternalSize*/)
{
	assert(false);
}

/*static */
void IoraConnection::CnvtDateTimeToInternal(const SADateTime& date_time,
	OraDATE_t* pInternal)
{
	SADateTime dt = SADateTime::currentDateTime();

	(*pInternal)[0] = (unsigned char)(((date_time.hasDate() ? date_time.GetYear() : dt.GetYear()) / 100) + 100); // century in excess-100 notation
	(*pInternal)[1] = (unsigned char)(((date_time.hasDate() ? date_time.GetYear() : dt.GetYear()) % 100) + 100); // year in excess-100 notation
	(*pInternal)[2] = (unsigned char)(date_time.hasDate() ? date_time.GetMonth() : dt.GetMonth()); // month 1..12
	(*pInternal)[3] = (unsigned char)(date_time.hasDate() ? date_time.GetDay() : dt.GetDay()); // day 1..31
	(*pInternal)[4] = (unsigned char)(date_time.GetHour() + 1); // hour 1..24
	(*pInternal)[5] = (unsigned char)(date_time.GetMinute() + 1); // min 1..60
	(*pInternal)[6] = (unsigned char)(date_time.GetSecond() + 1); // sec 1..60

	// no milli, micro or nano seconds in Oracle
}

/*virtual */
bool IoraConnection::IsAlive() const
{
	try
	{
		SACommand cmd(m_pSAConnection, _TSA("select user from dual"));
		cmd.Execute();
	}
	catch (SAException&)
	{
		return false;
	}

	return true;
}

// tests if both client and server support Temporary Lobs
// test is very simple:
// we try to create it
bool IoraConnection::IsTemporaryLobSupported()
{
	if (m_eOra8TempLobSupport == SA_OCI8TempLobSupport_Unknown)
	{
		// client test
		if (!DBAPI().OCILobCreateTemporary)
			m_eOra8TempLobSupport = SA_OCI8TempLobSupport_False;
		else
		{
			// server test
			OCILobLocator* pLoc = NULL;
			try
			{
				DBAPI().Check(
					DBAPI().OCIDescriptorAlloc(getOCIEnv(),
						(dvoid**)&pLoc, OCI_DTYPE_LOB, 0, NULL),
					getOCIEnv(), OCI_HTYPE_ENV);

				DBAPI().Check(
					DBAPI().OCILobCreateTemporary(m_handles.m_pOCISvcCtx,
						m_handles.m_pOCIError, pLoc, OCI_DEFAULT,
						OCI_DEFAULT, OCI_TEMP_BLOB, OCI_ATTR_NOCACHE,
						OCI_DURATION_SESSION), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);

				m_eOra8TempLobSupport = SA_OCI8TempLobSupport_True;
			}
			catch (SAException&)
			{
				m_eOra8TempLobSupport = SA_OCI8TempLobSupport_False;
			}

			// clean up
			try
			{
				if (m_eOra8TempLobSupport == SA_OCI8TempLobSupport_True)
					DBAPI().Check(
						DBAPI().OCILobFreeTemporary(
							m_handles.m_pOCISvcCtx,
							m_handles.m_pOCIError, pLoc),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}
			catch (SAException&)
			{
				assert(false);
			}

			if (pLoc)
				DBAPI().OCIDescriptorFree(pLoc, OCI_DTYPE_LOB);
		}
	}

	assert(m_eOra8TempLobSupport != SA_OCI8TempLobSupport_Unknown);
	return m_eOra8TempLobSupport == SA_OCI8TempLobSupport_True;
}

/*virtual */
bool IoraConnection::IsConnected() const
{
	return m_handles.m_pOCISession != NULL;
}

static SAMutex OCIEnvMutex;
/*virtual */
void IoraConnection::Connect(const SAString& sDBString,
	const SAString& sUserID, const SAString& sPassword,
	saConnectionHandler_t fHandler)
{
	assert(DBAPI().m_pOCIEnv != NULL);

	assert(m_handles.m_pOCIError == NULL);
	assert(m_handles.m_pOCISvcCtx == NULL);
	assert(m_handles.m_pOCIServer == NULL);
	assert(m_handles.m_pOCISession == NULL);

	short bServerAttach = 0;
	short bSessionBegin = 0;

	OCISession* pOCISession = NULL;

	try
	{
		DBAPI().Check(
			DBAPI().OCIHandleAlloc(getOCIEnv(), (dvoid**)&m_handles.m_pOCIError,
				OCI_HTYPE_ERROR, 0, (dvoid**)0),
			getOCIEnv(), OCI_HTYPE_ENV);

		int poolIndex = getOptionValue(_TSA("UseSessionPool"), 0);
		if (NULL != DBAPI().OCISessionPoolCreate && poolIndex > 0)
		{
			{
				// Create the session pool
				SACriticalSectionScope scope(&OCIEnvMutex);

				if (NULL == DBAPI().sessionPools[poolIndex].poolhp)
				{
					DBAPI().Check(DBAPI().OCIHandleAlloc((void*)getOCIEnv(),
						(dvoid**)&DBAPI().sessionPools[poolIndex].poolhp, OCI_HTYPE_SPOOL,
						(size_t)0, (dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);

					int timeout = getOptionValue(_TSA("UseSessionPool_Timeout"), 0);
					if (timeout != 0)
						DBAPI().Check(DBAPI().OCIAttrSet(DBAPI().sessionPools[poolIndex].poolhp,
							OCI_HTYPE_SPOOL, (dvoid*)&timeout, (ub4)0, OCI_ATTR_SPOOL_TIMEOUT, m_handles.m_pOCIError),
							m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					ub4 sessMin = getOptionValue(_TSA("UseSessionPool_Min"), 10);
					ub4 sessMax = getOptionValue(_TSA("UseSessionPool_Max"), 100);
					ub4 sessIncr = getOptionValue(_TSA("UseSessionPool_Incr"), 10);

#ifdef SA_UNICODE
					if (DBAPI().UseUCS2())
						DBAPI().Check(DBAPI().OCISessionPoolCreate(getOCIEnv(), m_handles.m_pOCIError,
							DBAPI().sessionPools[poolIndex].poolhp,
							&DBAPI().sessionPools[poolIndex].poolName, &DBAPI().sessionPools[poolIndex].poolNameLen,
							(const OraText*)sDBString.GetUTF16Chars(), (ub4)sDBString.GetUTF16CharsLength() * sizeof(utext),
							sessMin, sessMax, sessIncr,
							(OraText*)sUserID.GetUTF16Chars(), (ub4)sUserID.GetUTF16CharsLength() * sizeof(utext),
							(OraText*)sPassword.GetUTF16Chars(), (ub4)sPassword.GetUTF16CharsLength() * sizeof(utext),
							OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
					else
#endif
						DBAPI().Check(DBAPI().OCISessionPoolCreate(getOCIEnv(), m_handles.m_pOCIError,
							DBAPI().sessionPools[poolIndex].poolhp,
							&DBAPI().sessionPools[poolIndex].poolName, &DBAPI().sessionPools[poolIndex].poolNameLen,
							(const OraText*)sDBString.GetMultiByteChars(), (sb4)sDBString.GetLength(),
							sessMin, sessMax, sessIncr,
							(OraText*)sUserID.GetMultiByteChars(), (sb4)sUserID.GetLength(),
							(OraText*)sPassword.GetMultiByteChars(), (sb4)sPassword.GetLength(),
							OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				}

				DBAPI().Check(DBAPI().OCIHandleAlloc(getOCIEnv(),
					(dvoid**)&m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO, (size_t)0, (dvoid**)0),
					getOCIEnv(), OCI_HTYPE_ENV);
			}

#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
			{
				DBAPI().Check(DBAPI().OCIAttrSet(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO,
					(dvoid*)sUserID.GetUTF16Chars(), (ub4)sUserID.GetUTF16CharsLength() * sizeof(utext),
					OCI_ATTR_USERNAME, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

				DBAPI().Check(DBAPI().OCIAttrSet(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO,
					(dvoid*)sPassword.GetUTF16Chars(), (ub4)sPassword.GetUTF16CharsLength() * sizeof(utext),
					OCI_ATTR_PASSWORD, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}
			else
#endif
			{
				DBAPI().Check(DBAPI().OCIAttrSet(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO,
					(dvoid*)sUserID.GetMultiByteChars(), (ub4)sUserID.GetLength(),
					OCI_ATTR_USERNAME, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

				DBAPI().Check(DBAPI().OCIAttrSet(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO,
					(dvoid*)sPassword.GetMultiByteChars(), (ub4)sPassword.GetLength(),
					OCI_ATTR_PASSWORD, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}

			ub4 mode = OCI_SESSGET_SPOOL;
			if (sUserID.IsEmpty()) // identified externally
				mode |= OCI_SESSGET_CREDEXT;
			if (0 == m_pSAConnection->Option(_TSA("ConnectAs")).CompareNoCase(_TSA("SYSDBA")))
				mode |= OCI_SESSGET_SYSDBA;

			DBAPI().Check(DBAPI().OCISessionGet(getOCIEnv(), m_handles.m_pOCIError, &m_handles.m_pOCISvcCtx, m_handles.m_pOCIAuthInfo,
				DBAPI().sessionPools[poolIndex].poolName, DBAPI().sessionPools[poolIndex].poolNameLen, NULL,
				0, NULL, NULL, NULL, mode), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			DBAPI().Check(DBAPI().OCIAttrGet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX, &m_handles.m_pOCIServer,
				NULL, OCI_ATTR_SERVER, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			DBAPI().Check(DBAPI().OCIAttrGet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX, &pOCISession,
				NULL, OCI_ATTR_SESSION, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		}
		else
		{
			poolIndex = getOptionValue(_TSA("UseConnectionPool"), 0);
			bool bUseConnectionPool = NULL != DBAPI().OCIConnectionPoolCreate && poolIndex > 0;

			DBAPI().Check(
				DBAPI().OCIHandleAlloc(getOCIEnv(),
					(dvoid**)&m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX, 0,
					(dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);
			DBAPI().Check(
				DBAPI().OCIHandleAlloc(getOCIEnv(),
					(dvoid**)&m_handles.m_pOCIServer, OCI_HTYPE_SERVER, 0,
					(dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);
			DBAPI().Check(
				DBAPI().OCIHandleAlloc(getOCIEnv(),
					(dvoid**)&pOCISession, OCI_HTYPE_SESSION,
					0, (dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);

			if (bUseConnectionPool)
			{
				SACriticalSectionScope scope(&OCIEnvMutex);

				if (NULL == DBAPI().connecionPools[poolIndex].poolhp)
				{
					DBAPI().Check(DBAPI().OCIHandleAlloc((void*)getOCIEnv(),
						(void**)&DBAPI().connecionPools[poolIndex].poolhp, OCI_HTYPE_CPOOL,
						(size_t)0, (dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);

					ub4 connMin = getOptionValue(_TSA("UseConnectionPool_MinConn"), 10);
					ub4 connMax = getOptionValue(_TSA("UseConnectionPool_MaxConn"), 100);
					ub4 connIncr = getOptionValue(_TSA("UseConnectionPool_ConnIncr"), 10);

#ifdef SA_UNICODE
					if (DBAPI().UseUCS2())
						DBAPI().Check(DBAPI().OCIConnectionPoolCreate(getOCIEnv(),
							m_handles.m_pOCIError, DBAPI().connecionPools[poolIndex].poolhp,
							&DBAPI().connecionPools[poolIndex].poolName, &DBAPI().connecionPools[poolIndex].poolNameLen,
							(const OraText*)sDBString.GetUTF16Chars(), (sb4)sDBString.GetUTF16CharsLength() * sizeof(utext),
							connMin, connMax, connIncr,
							(const OraText*)sUserID.GetUTF16Chars(), (sb4)sUserID.GetUTF16CharsLength() * sizeof(utext),
							(const OraText*)sPassword.GetUTF16Chars(), (sb4)sPassword.GetUTF16CharsLength() * sizeof(utext),
							OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
					else
#endif
						DBAPI().Check(DBAPI().OCIConnectionPoolCreate(getOCIEnv(),
							m_handles.m_pOCIError, DBAPI().connecionPools[poolIndex].poolhp,
							&DBAPI().connecionPools[poolIndex].poolName, &DBAPI().connecionPools[poolIndex].poolNameLen,
							(const OraText*)sDBString.GetMultiByteChars(), (sb4)sDBString.GetLength(),
							connMin, connMax, connIncr,
							(const OraText*)sUserID.GetMultiByteChars(), (sb4)sUserID.GetLength(),
							(const OraText*)sPassword.GetMultiByteChars(), (sb4)sPassword.GetLength(),
							OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				}
			}

			if (bUseConnectionPool)
				DBAPI().Check(DBAPI().OCIServerAttach(m_handles.m_pOCIServer, m_handles.m_pOCIError,
					(CONST text*)DBAPI().connecionPools[poolIndex].poolName, DBAPI().connecionPools[poolIndex].poolNameLen,
					OCI_CPOOL), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
			{
				DBAPI().Check(DBAPI().OCIAttrSet(pOCISession, OCI_HTYPE_SESSION,
					(dvoid*)sUserID.GetUTF16Chars(), (ub4)sUserID.GetUTF16CharsLength() * sizeof(utext),
					OCI_ATTR_USERNAME, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				DBAPI().Check(DBAPI().OCIAttrSet(pOCISession, OCI_HTYPE_SESSION,
					(dvoid*)sPassword.GetUTF16Chars(), (ub4)sPassword.GetUTF16CharsLength() * sizeof(utext),
					OCI_ATTR_PASSWORD, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				if (!bUseConnectionPool)
					DBAPI().Check(DBAPI().OCIServerAttach(m_handles.m_pOCIServer, m_handles.m_pOCIError,
						(CONST text*)sDBString.GetUTF16Chars(), (sb4)sDBString.GetUTF16CharsLength() * sizeof(utext),
						OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}
			else
#endif
			{
				DBAPI().Check(
					DBAPI().OCIAttrSet(pOCISession,
						OCI_HTYPE_SESSION,
						(dvoid*)sUserID.GetMultiByteChars(),
						(ub4)sUserID.GetLength(), OCI_ATTR_USERNAME,
						m_handles.m_pOCIError), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
				DBAPI().Check(
					DBAPI().OCIAttrSet(pOCISession,
						OCI_HTYPE_SESSION,
						(dvoid*)sPassword.GetMultiByteChars(),
						(ub4)sPassword.GetLength(), OCI_ATTR_PASSWORD,
						m_handles.m_pOCIError), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
				if (!bUseConnectionPool)
					DBAPI().Check(
						DBAPI().OCIServerAttach(m_handles.m_pOCIServer,
							m_handles.m_pOCIError,
							(CONST text*) sDBString.GetMultiByteChars(),
							(sb4)sDBString.GetLength(), OCI_DEFAULT),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}

			bServerAttach = 1;

			DBAPI().Check(
				DBAPI().OCIAttrSet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX,
					(dvoid*)m_handles.m_pOCIServer, (ub4)0,
					OCI_ATTR_SERVER, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			ub4 mode = OCI_DEFAULT;
			SAString s = m_pSAConnection->Option(_TSA("ConnectAs"));
			if (0 == s.CompareNoCase(_TSA("SYSDBA")))
				mode = OCI_SYSDBA;
			else if (0 == s.CompareNoCase(_TSA("SYSOPER")))
				mode = OCI_SYSOPER;

			if (NULL != fHandler)
				fHandler(*m_pSAConnection, SA_PreConnectHandler);

			if (sUserID.IsEmpty()) // identified externally
				DBAPI().Check(DBAPI().OCISessionBegin(m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCISession,
					OCI_CRED_EXT, mode), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
			else
				DBAPI().Check(DBAPI().OCISessionBegin(m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCISession,
					OCI_CRED_RDBMS, mode), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);

			bSessionBegin = 1;

			DBAPI().Check(DBAPI().OCIAttrSet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX,
				(dvoid*)pOCISession, (ub4)0,
				OCI_ATTR_SESSION, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		}

		m_handles.m_pOCISession = pOCISession;
		pOCISession = NULL;

		PostInit();

		if (NULL != fHandler)
			fHandler(*m_pSAConnection, SA_PostConnectHandler);
	}
	catch (SAException&)
	{
		// clean up
		if (bSessionBegin)
			DBAPI().OCISessionEnd(m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, m_handles.m_pOCISession, OCI_DEFAULT);

		if (bServerAttach)
			DBAPI().OCIServerDetach(m_handles.m_pOCIServer,
				m_handles.m_pOCIError, OCI_DEFAULT);

		if (NULL != m_handles.m_pOCIAuthInfo)
		{
			if (m_handles.m_pOCISvcCtx != NULL)
				DBAPI().OCISessionRelease(m_handles.m_pOCISvcCtx, m_handles.m_pOCIError, NULL, 0, OCI_DEFAULT);
			m_handles.m_pOCISvcCtx = NULL;
			m_handles.m_pOCISession = NULL;
			m_handles.m_pOCIServer = NULL;
		}
		else
		{
			// frees all child handles too            
			if (m_handles.m_pOCISession != NULL || pOCISession != 0)
				DBAPI().OCIHandleFree(NULL == m_handles.m_pOCISession ?
					pOCISession : m_handles.m_pOCISession, OCI_HTYPE_SESSION);
			m_handles.m_pOCISession = NULL;

			if (m_handles.m_pOCISvcCtx != NULL)
				DBAPI().OCIHandleFree(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX);
			m_handles.m_pOCISvcCtx = NULL;

			if (m_handles.m_pOCIServer != NULL)
				DBAPI().OCIHandleFree(m_handles.m_pOCIServer, OCI_HTYPE_SERVER);
			m_handles.m_pOCIServer = NULL;
		}

		if (m_handles.m_pOCIError != NULL)
			DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		m_handles.m_pOCIError = NULL;

		throw;
	}
}

void IoraConnection::PostInit()
{
	SAString s;

	m_bUseTimeStamp = NULL != DBAPI().OCIDateTimeConstruct && getOptionValue(_TSA("UseTimeStamp"), true);

#ifdef SA_UNICODE
	if (!DBAPI().UseUCS2())
#endif
	{
		s = m_pSAConnection->Option(_TSA("OCI_NLS_CHARSET_MAXBYTESZ"));
		if (!s.IsEmpty() && sa_tstoi(s) > 0)
			m_mb_cur_max = sa_tstoi(s);
		else if (NULL != DBAPI().OCINlsNumericInfoGet)
			DBAPI().OCINlsNumericInfoGet(getOCIEnv(),
				m_handles.m_pOCIError, &m_mb_cur_max,
				OCI_NLS_CHARSET_MAXBYTESZ);
	}

	s = m_pSAConnection->Option(SACON_OPTION_APPNAME);
	if (!s.IsEmpty())
		DBAPI().Check(
			DBAPI().OCIAttrSet((dvoid*)m_handles.m_pOCISession,
				OCI_HTYPE_SESSION, (dvoid*)(const SAChar*)s,
				(ub4)s.GetLength(), OCI_ATTR_CLIENT_IDENTIFIER,
				m_handles.m_pOCIError), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);

	s = m_pSAConnection->Option(_TSA("OCI_ATTR_RECEIVE_TIMEOUT"));
	if (!s.IsEmpty())
	{
		ub4 timeout = sa_tstoi(s);
		DBAPI().Check(DBAPI().OCIAttrSet((dvoid*)m_handles.m_pOCIServer,
			OCI_HTYPE_SERVER, (dvoid*)&timeout,
			(ub4)0, OCI_ATTR_RECEIVE_TIMEOUT,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);
	}

	s = m_pSAConnection->Option(_TSA("OCI_ATTR_SEND_TIMEOUT"));
	if (!s.IsEmpty())
	{
		ub4 timeout = sa_tstoi(s);
		DBAPI().Check(DBAPI().OCIAttrSet((dvoid*)m_handles.m_pOCIServer,
			OCI_HTYPE_SERVER, (dvoid*)&timeout,
			(ub4)0, OCI_ATTR_SEND_TIMEOUT,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);
	}

	int default_lobprefetch_size = getOptionValue(_TSA("OCI_ATTR_DEFAULT_LOBPREFETCH_SIZE"), 0);
	if (0 != default_lobprefetch_size)
	{
		DBAPI().Check(DBAPI().OCIAttrSet((dvoid*)m_handles.m_pOCISession,
			OCI_HTYPE_SESSION, (dvoid*)&default_lobprefetch_size,
			(ub4)0, OCI_ATTR_DEFAULT_LOBPREFETCH_SIZE,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);
	}
}

void IoraConnection::Attach(oraExternalConnection& extConnection)
{
	assert(m_handles.m_pOCIError == NULL);
	assert(m_handles.m_pOCISvcCtx == NULL);
	assert(m_handles.m_pOCIServer == NULL);
	assert(m_handles.m_pOCISession == NULL);

	try
	{
		if (NULL != extConnection.m_pOCIEnv)
			m_handles.m_pOCIEnv = extConnection.m_pOCIEnv;

		DBAPI().Check(DBAPI().OCIHandleAlloc(getOCIEnv(),
			(dvoid**)&m_handles.m_pOCIError, OCI_HTYPE_ERROR, 0,
			(dvoid**)0), getOCIEnv(), OCI_HTYPE_ENV);

		m_handles.m_pOCISvcCtx = extConnection.m_pOCISvcCtx;

		DBAPI().Check(DBAPI().OCIAttrGet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX, &m_handles.m_pOCIServer, NULL,
			OCI_ATTR_SERVER, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		DBAPI().Check(DBAPI().OCIAttrGet(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX, &m_handles.m_pOCISession, NULL,
			OCI_ATTR_SESSION, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		/*
#ifdef SA_UNICODE
		ub2 envUtf16 = 0;
		ub4 csid = 0;;
		DBAPI().Check(DBAPI().OCIAttrGet(getOCIEnv(), OCI_HTYPE_ENV, &envUtf16, NULL,
			OCI_ATTR_ENV_UTF16, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		DBAPI().Check(DBAPI().OCIAttrGet(getOCIEnv(), OCI_HTYPE_ENV, &csid, NULL,
			OCI_ATTR_ENV_CHARSET_ID, m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		DBAPI().m_bUseUCS2 = envUtf16 > 0 || csid == OCI_UTF16ID;
#endif
		*/

		PostInit();
	}
	catch (SAException&)
	{
		if (m_handles.m_pOCIError != NULL)
			DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		// frees all child handles too
		m_handles.m_pOCIEnv = NULL;
		m_handles.m_pOCIError = NULL;
		m_handles.m_pOCISvcCtx = NULL;
		m_handles.m_pOCIServer = NULL;
		m_handles.m_pOCISession = NULL;

		throw;
	}
}

void IoraConnection::Detach()
{
	if (m_handles.m_pOCIError != NULL)
		DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	// frees all child handles too    
	m_handles.m_pOCIEnv = NULL;
	m_handles.m_pOCIError = NULL;
	m_handles.m_pOCISvcCtx = NULL;
	m_handles.m_pOCIServer = NULL;
	m_handles.m_pOCISession = NULL;
}

/*virtual */
void IoraConnection::Disconnect()
{
	assert(m_handles.m_pOCIError != NULL);
	assert(m_handles.m_pOCISvcCtx != NULL);
	assert(m_handles.m_pOCIServer != NULL);
	assert(m_handles.m_pOCISession != NULL);

	if (NULL != m_handles.m_pOCIAuthInfo)
	{
		if (NULL != m_handles.m_pOCISvcCtx)
			DBAPI().Check(DBAPI().OCISessionRelease(m_handles.m_pOCISvcCtx, m_handles.m_pOCIError, NULL, 0, OCI_DEFAULT),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		m_handles.m_pOCISvcCtx = NULL;
		m_handles.m_pOCIServer = NULL;
		m_handles.m_pOCISession = NULL;

		DBAPI().Check(DBAPI().OCIHandleFree(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO),
			getOCIEnv(), OCI_HTYPE_ENV);
		m_handles.m_pOCIAuthInfo = NULL;
	}
	else
	{
		DBAPI().Check(
			DBAPI().OCISessionEnd(m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, m_handles.m_pOCISession,
				OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		DBAPI().Check(
			DBAPI().OCIServerDetach(m_handles.m_pOCIServer,
				m_handles.m_pOCIError, OCI_DEFAULT), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);

		// frees all child handles too          
		DBAPI().Check(DBAPI().OCIHandleFree(m_handles.m_pOCISession, OCI_HTYPE_SESSION),
			getOCIEnv(), OCI_HTYPE_ENV);
		m_handles.m_pOCISession = NULL;

		DBAPI().Check(DBAPI().OCIHandleFree(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX),
			getOCIEnv(), OCI_HTYPE_ENV);
		m_handles.m_pOCISvcCtx = NULL;

		DBAPI().Check(DBAPI().OCIHandleFree(m_handles.m_pOCIServer, OCI_HTYPE_SERVER),
			getOCIEnv(), OCI_HTYPE_ENV);
		m_handles.m_pOCIServer = NULL;
	}

	DBAPI().Check(DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR),
		getOCIEnv(), OCI_HTYPE_ENV);
	m_handles.m_pOCIError = NULL;

	m_handles.m_pOCIEnv = NULL;

	m_eOra8TempLobSupport = SA_OCI8TempLobSupport_Unknown;
}

/*virtual */
void IoraConnection::Destroy()
{
	assert(m_handles.m_pOCIError != NULL);
	assert(m_handles.m_pOCISvcCtx != NULL);
	assert(m_handles.m_pOCIServer != NULL);
	assert(m_handles.m_pOCISession != NULL);

	if (NULL != m_handles.m_pOCIAuthInfo)
	{
		if (NULL != m_handles.m_pOCISvcCtx)
			DBAPI().OCISessionRelease(m_handles.m_pOCISvcCtx, m_handles.m_pOCIError, NULL, 0, OCI_DEFAULT);

		m_handles.m_pOCISvcCtx = NULL;
		m_handles.m_pOCIServer = NULL;
		m_handles.m_pOCISession = NULL;

		DBAPI().OCIHandleFree(m_handles.m_pOCIAuthInfo, OCI_HTYPE_AUTHINFO);
		m_handles.m_pOCIAuthInfo = NULL;
	}
	else
	{
		DBAPI().OCISessionEnd(m_handles.m_pOCISvcCtx, m_handles.m_pOCIError,
			m_handles.m_pOCISession, OCI_DEFAULT);
		DBAPI().OCIServerDetach(m_handles.m_pOCIServer, m_handles.m_pOCIError,
			OCI_DEFAULT);

		DBAPI().OCIHandleFree(m_handles.m_pOCISession, OCI_HTYPE_SESSION);
		m_handles.m_pOCISession = NULL;

		DBAPI().OCIHandleFree(m_handles.m_pOCISvcCtx, OCI_HTYPE_SVCCTX);
		m_handles.m_pOCISvcCtx = NULL;

		DBAPI().OCIHandleFree(m_handles.m_pOCIServer, OCI_HTYPE_SERVER);
		m_handles.m_pOCIServer = NULL;
	}

	DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	m_handles.m_pOCIError = NULL;

	m_handles.m_pOCIEnv = NULL;

	m_eOra8TempLobSupport = SA_OCI8TempLobSupport_Unknown;
}

/*virtual */
void IoraConnection::Reset()
{
	m_eSwitchToIsolationLevelAfterCommit = SA_LevelUnknown;

	m_handles.m_pOCIEnv = NULL;
	m_handles.m_pOCIError = NULL;
	m_handles.m_pOCISvcCtx = NULL;
	m_handles.m_pOCIServer = NULL;
	m_handles.m_pOCISession = NULL;

	m_eOra8TempLobSupport = SA_OCI8TempLobSupport_Unknown;

	m_bUseTimeStamp = false;

	m_mb_cur_max = MB_CUR_MAX;
}

/*virtual */
void IoraConnection::Commit()
{
	SAIsolationLevel_t eIsolationLevel;
	if (m_eSwitchToIsolationLevelAfterCommit != SA_LevelUnknown)
	{
		eIsolationLevel = m_eSwitchToIsolationLevelAfterCommit;
		m_eSwitchToIsolationLevelAfterCommit = SA_LevelUnknown;
	}
	else
		eIsolationLevel = m_pSAConnection->IsolationLevel();

	DBAPI().Check(
		DBAPI().OCITransCommit(m_handles.m_pOCISvcCtx,
			m_handles.m_pOCIError, OCI_DEFAULT), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);

	if (eIsolationLevel != SA_LevelUnknown)
		issueIsolationLevel(eIsolationLevel);
}

/*virtual */
void IoraConnection::Rollback()
{
	DBAPI().Check(
		DBAPI().OCITransRollback(m_handles.m_pOCISvcCtx,
			m_handles.m_pOCIError, OCI_DEFAULT), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);

	SAIsolationLevel_t eIsolationLevel = m_pSAConnection->IsolationLevel();
	if (eIsolationLevel != SA_LevelUnknown)
		issueIsolationLevel(eIsolationLevel);
}

//////////////////////////////////////////////////////////////////////
// IoraClient Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IoraClient::IoraClient()
{
}

IoraClient::~IoraClient()
{
}

/*virtual */
IsaAPI* IoraClient::QueryAPIInterface(SAOptions* /*pOptions*/)
{
	return new oraAPI();
}

//////////////////////////////////////////////////////////////////////
// IoraCursor Class
//////////////////////////////////////////////////////////////////////

// helper structures
typedef struct tagBlobReturningContext
{
	oraAPI* pAPI;
	SAParam* pParam;
	OCIError* pOCIError;
	OCILobLocator*** pppOCILobLocators;
	ub4** ppLobLocatorsLens;
	int nLobLocatorCol;
	ub4* pnLobReturnBindsColCount;
	ub4* pnBLobBindsRowCount;
} BlobReturningContext_t;

typedef enum SALongContextState
{
	LongContextNormal = 1,
	LongContextPiecewiseDefine = 2,
	LongContextPiecewiseBind = 4,
	LongContextPiecewise = LongContextPiecewiseDefine
	| LongContextPiecewiseBind,
	LongContextCallback = 8
} LongContextState_t;

typedef struct tagLongContext
{
	LongContextState_t eState;
	SAValueRead* pReader;
	SAValue* pWriter;
	sb2* pInd;
	unsigned char* pBuf;
	ub4 Len;
	SAValueRead* pReaderCache;
} LongContext_t;

class IoraCursor : public ISACursor
{
	SAString m_sInternalPrepareStmt;
	SAString OraStatementSQL() const;
	SAString CallSubProgramSQL() const;

	int* m_pDTY; // array of bound parameters types

	unsigned char m_PiecewiseNullCheckPreFetch[1];
	bool m_bPiecewiseFetchPending;

	oraAPI& DBAPI() const;
	OCIEnv* getOCIEnv() const;
	IoraConnection& Connection() const;
	oraConnectionHandles& ConnectionHandles() const;
	void Check(sword status, dvoid* hndlp, ub4 type, OCIStmt* pOCIStmt = NULL) const;

	oraCommandHandles m_handles;

	ub2 m_nOraStmtType;
	bool m_bResultSetCanBe;

	ub4 implicitResultCount;

	void DiscardPiecewiseFetch();
	void ReadLong(ValueType_t eValueType, SAValueRead& vr,
		LongContext_t* pLongContext, saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize, void* pAddlData);
	void CheckPiecewiseNull();
	SAField* WhichFieldIsPiecewise() const;
	void ReadLob(ValueType_t eValueType, SAValueRead& vr,
		OCILobLocator* pOCILobLocator, saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize, void* pAddlData);
	void ReadLob2(ValueType_t eValueType, SAValueRead& vr,
		OCILobLocator* pOCILobLocator, saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize, void* pAddlData);
	void CreateTemporaryLob(OCILobLocator** ppLob, SAParam& Param);
	// returns total size written
	ub4 BindLob(OCILobLocator* pLob, SAParam& Param);

	static sb4 LongInBind(dvoid* ictxp, OCIBind* bindp, ub4 iter, ub4 index,
		dvoid** bufpp, ub4* alenp, ub1* piecep, dvoid** indpp);
	static sb4 LongOutBind(dvoid* ictxp, OCIBind* bindp, ub4 iter, ub4 index,
		dvoid** bufpp, ub4** alenp, ub1* piecep, dvoid** indpp,
		ub2** rcodep);
	static sb4 LongDefine(dvoid* octxp, OCIDefine* defnp, ub4 iter,
		dvoid** bufpp, ub4** alenp, ub1* piecep, dvoid** indp,
		ub2** rcodep);

	static sb4 LongDefineOrOutBind(dvoid* octxp, ub4 iter, dvoid** bufpp, ub4** alenpp,
		ub1* piecep, dvoid** indpp);

	void SetCharSetOptions(const SAString& sOCI_ATTR_CHARSET_FORM,
		const SAString& sOCI_ATTR_CHARSET_ID, dvoid* trgthndlp,
		ub4 trghndltyp);

	// binding LOBs with not NULL values (add returning into clause)
	ub4 m_nLobReturnBindsColCount;
	ub4 m_nBLobBindsRowCount;
	saPlaceHolder** m_ppLobReturnPlaceHolders; // m_ppLobReturnPlaceHolders[m_nLobReturnBindsColCount]
	OCILobLocator*** m_pppBLobReturningLocs; // m_pppBLobReturningLocs[m_nLobReturnBindsColCount][m_nBLobBindsRowCount]
	ub4** m_ppLobReturningLens; // m_ppLobReturningLens[m_nLobReturnBindsColCount][m_nBLobBindsRowCount]
	void DestroyLobsReturnBinding();
	void CheckForReparseBeforeBinding(int nPlaceHolderCount,
		saPlaceHolder** ppPlaceHolders);
	virtual void InternalPrepare(const SAString& sStmt);
	static sb2 stat_m_BLobReturningNullInd;
	static sb4 LobReturningInBind(dvoid* ictxp, OCIBind* bindp, ub4 iter,
		ub4 index, dvoid** bufpp, ub4* alenp, ub1* piecep, dvoid** indpp);
	static sb4 LobReturningOutBind(dvoid* octxp, OCIBind* bindp, ub4 iter,
		ub4 index, dvoid** bufpp, ub4** alenp, ub1* piecep, dvoid** indp,
		ub2** rcodep);
	void BindReturningLobs();

	// binding using temporary Lobs
	OCILobLocator** m_ppTempLobs;
	unsigned int m_cTempLobs;
	void FreeTemporaryLobsIfAny();
	void FreeLobIfTemporary(OCILobLocator* pOCILobLocator);

	// OCIDateTime parameters
	OCIDateTime** m_ppDateTimeParams;
	unsigned int m_cDateTimeParams;
	void AllocDateTimeParam(OCIDateTime** ppParam);
	void FreeDateTimeParamsIfAny();

	ub4 m_cRowsToPrefetch; // defined in SetSelectBuffers
	ub4 m_cRowsObtained;
	ub4 m_cRowCurrent;
	bool m_bOCI_NO_DATA;
	bool FetchNextArray();

public:
	void ReadStatementType(bool bSetResultSetCanBe);

protected:
	virtual size_t InputBufferSize(const SAParam& Param) const;
	virtual size_t OutputBufferSize(SADataType_t eDataType,
		size_t nDataSize) const;
	virtual void SetFieldBuffer(
		int nCol, // 1-based
		void* pInd, size_t nIndSize, void* pSize, size_t nSizeSize,
		void* pValue, size_t nValueSize);

	virtual SADataType_t CnvtNativeToStd(int nNativeType, int nNativeSubType,
		int nSize, int nPrec, int nScale) const;
	virtual int CnvtStdToNative(SADataType_t eDataType, int nativeType) const;

public:
	IoraCursor(IoraConnection* pIora8Connection, SACommand* pCommand);
	virtual ~IoraCursor();

	virtual bool IsOpened();
	virtual void Open();
	virtual void Close();
	virtual void Destroy();
	virtual void Reset();

	virtual void Prepare(const SAString& sStmt, SACommandType_t eCmdType,
		int nPlaceHolderCount, saPlaceHolder** ppPlaceHolders);
	// binds parameters
	void Bind(int nPlaceHolderCount, saPlaceHolder** ppPlaceHolders);
	// executes statement
	virtual void Execute(int nPlaceHolderCount, saPlaceHolder** ppPlaceHolders);
	// cleans up after execute if needed, so the statement can be reexecuted
	virtual void UnExecute();
	virtual void Cancel();

	virtual bool ResultSetExists();
	virtual void DescribeFields(DescribeFields_cb_t fn);
	virtual void SetSelectBuffers();
	virtual bool FetchNext();
	virtual bool FetchPrior();
	virtual bool FetchFirst();
	virtual bool FetchLast();
	virtual bool FetchPos(int offset, bool Relative = false);

	virtual long GetRowsAffected();

	virtual void ReadLongOrLOB(ValueType_t eValueType, SAValueRead& vr,
		void* pValue, size_t nFieldBufSize, saLongOrLobReader_t fnReader,
		size_t nReaderWantedPieceSize, void* pAddlData);

	virtual void DescribeParamSP();

	virtual saCommandHandles* NativeHandles();

	virtual void ConvertString(SAString& String, const void* pData,
		size_t nRealSize);
};

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

/*static */
sb2 IoraCursor::stat_m_BLobReturningNullInd = OCI_IND_NULL;

IoraCursor::IoraCursor(IoraConnection* pIora8Connection, SACommand* pCommand) :
	ISACursor(pIora8Connection, pCommand)
{
	m_pDTY = NULL;

	m_bPiecewiseFetchPending = false;

	m_ppLobReturnPlaceHolders = NULL;
	m_pppBLobReturningLocs = NULL;
	m_ppLobReturningLens = NULL;

	m_ppTempLobs = NULL;

	m_ppDateTimeParams = NULL;

	m_nLobReturnBindsColCount = 0;

	Reset();
}

/*virtual */
IoraCursor::~IoraCursor()
{
	if (m_pDTY)
		::free(m_pDTY);

	try
	{
		DestroyLobsReturnBinding();
	}
	catch (SAException&)
	{
	}
}

void IoraCursor::Check(sword status, dvoid* hndlp, ub4 type, OCIStmt* pOCIStmt/* = NULL*/) const
{
	DBAPI().Check(m_pCommand->CommandText(), status, hndlp, type, pOCIStmt);
}

oraAPI& IoraCursor::DBAPI() const
{
	return Connection().DBAPI();
}

OCIEnv* IoraCursor::getOCIEnv() const
{
	return Connection().getOCIEnv();
}

oraConnectionHandles& IoraCursor::ConnectionHandles() const
{
	return *(oraConnectionHandles*)m_pISAConnection->NativeHandles();
}

IoraConnection& IoraCursor::Connection() const
{
	return *(IoraConnection*)m_pISAConnection;
}

/*virtual */
ISACursor* IoraConnection::NewCursor(SACommand* m_pCommand)
{
	return new IoraCursor(this, m_pCommand);
}

void IoraCursor::ReadStatementType(bool bSetResultSetCanBe)
{
	if (bSetResultSetCanBe)
		m_bResultSetCanBe = true;

	Check(
		DBAPI().OCIAttrGet(m_handles.getStmtForFetch(), OCI_HTYPE_STMT,
			&m_nOraStmtType, NULL, OCI_ATTR_STMT_TYPE,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);
}

/*virtual */
size_t IoraCursor::InputBufferSize(const SAParam& Param) const
{
	if (Param.DataType() == SA_dtCursor)
		return sizeof(OCIStmt*);

	switch (Param.DataType())
	{
	case SA_dtBool:
		// there is no "native" boolean type in Oracle,
		// so treat boolean as 16-bit signed INTEGER in Oracle
		return sizeof(short);
	case SA_dtInt64: // VARNUM can be used only with 64-bit integers
	case SA_dtUInt64:
	case SA_dtNumeric:
		return sizeof(OraVARNUM_t);
	case SA_dtLongBinary:
	case SA_dtLongChar:
		return sizeof(LongContext_t);
	case SA_dtBLob:
	case SA_dtCLob:
		return sa_max(
			sizeof(OCILobLocator*), // if binding using temporary Lob
			sizeof(BlobReturningContext_t)); // if binding 'returning into' clause
	case SA_dtDateTime:
		if (Connection().m_bUseTimeStamp)
			return sizeof(OCIDateTime*);
		else
			return sizeof(OraDATE_t); // Oracle internal date/time representation
		break;
#ifdef SA_UNICODE
	case SA_dtString:
		if (DBAPI().UseUCS2())
			return (Param.asString().GetUTF16CharsLength() * sizeof(utext));
		break;
#endif
	default:
		break;
	}

	return ISACursor::InputBufferSize(Param);
}

/*virtual */
size_t IoraCursor::OutputBufferSize(SADataType_t eDataType,
	size_t nDataSize) const
{
	switch (eDataType)
	{
	case SA_dtBool:
		return sizeof(short);
	case SA_dtNumeric:
		return sizeof(OraVARNUM_t);
	case SA_dtBLob:
	case SA_dtCLob:
		return sizeof(OCILobLocator*);
	case SA_dtCursor:
		return sizeof(OCIStmt*);
	case SA_dtDateTime:
		if (Connection().m_bUseTimeStamp && nDataSize != sizeof(OraDATE_t))
			return sizeof(OCIDateTime*);
		else
			return sizeof(OraDATE_t);
		break;
	case SA_dtBytes:
		// Oracle can report nDataSize = 0 for output parameters
		// under some conditions
		return ISACursor::OutputBufferSize(eDataType,
			nDataSize ? nDataSize : 4000);
	case SA_dtString:
		// Oracle can report nDataSize = 0 for output parameters
		// under some conditions
#ifdef SA_UNICODE
		if (DBAPI().UseUCS2())
			return (sizeof(utext) * (nDataSize ? nDataSize : 4000));
#endif
		return (Connection().mb_cur_max() * (nDataSize ? nDataSize : 4000));
	case SA_dtLongBinary:
	case SA_dtLongChar:
		return sizeof(LongContext_t);
	default:
		break;
	}

	return ISACursor::OutputBufferSize(eDataType, nDataSize);
}

/*virtual */
bool IoraCursor::IsOpened()
{
	return m_handles.m_pOCIStmt != NULL;
}

/*virtual */
void IoraCursor::Open()
{
	assert(m_handles.m_pOCIStmt == NULL);
	assert(m_handles.m_pOCIError == NULL);

	Check(
		DBAPI().OCIHandleAlloc(
			getOCIEnv(),
			(dvoid**)&m_handles.m_pOCIError, OCI_HTYPE_ERROR, 0,
			(dvoid**)0),
		getOCIEnv(),
		OCI_HTYPE_ENV);

	Check(
		DBAPI().OCIHandleAlloc(
			getOCIEnv(),
			(dvoid**)&m_handles.m_pOCIStmt, OCI_HTYPE_STMT, 0, NULL),
		getOCIEnv(),
		OCI_HTYPE_ENV);
}

/*virtual */
void IoraCursor::Close()
{
	assert(m_handles.m_pOCIStmt != NULL);
	assert(m_handles.m_pOCIError != NULL);

	Check(
		DBAPI().OCIHandleFree(m_handles.m_pOCIStmt, OCI_HTYPE_STMT),
		m_handles.m_pOCIStmt, OCI_HTYPE_STMT);

	Check(
		DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	m_handles.m_pOCIStmt = NULL;
	m_handles.m_pOCIError = NULL;
}

/*virtual */
void IoraCursor::Destroy()
{
	assert(m_handles.m_pOCIStmt != NULL);
	assert(m_handles.m_pOCIError != NULL);

	DBAPI().OCIHandleFree(m_handles.m_pOCIStmt, OCI_HTYPE_STMT);
	DBAPI().OCIHandleFree(m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	m_handles.m_pOCIStmt = NULL;
	m_handles.m_pOCIError = NULL;
}

/*virtual */
void IoraCursor::Reset()
{
	m_handles.m_pOCIStmt = NULL;
	m_handles.m_pOCIError = NULL;

	m_nOraStmtType = 0; // unknown
	m_bResultSetCanBe = false;

	while (m_nLobReturnBindsColCount)
	{
		delete m_pppBLobReturningLocs[--m_nLobReturnBindsColCount];
		delete m_ppLobReturningLens[m_nLobReturnBindsColCount];
	}
	if (m_ppLobReturnPlaceHolders)
	{
		::free(m_ppLobReturnPlaceHolders);
		m_ppLobReturnPlaceHolders = NULL;
	}
	delete m_pppBLobReturningLocs;
	m_pppBLobReturningLocs = NULL;
	delete m_ppLobReturningLens;
	m_ppLobReturningLens = NULL;
	m_nLobReturnBindsColCount = 0;
	m_nBLobBindsRowCount = 0;

	if (m_ppTempLobs)
	{
		::free(m_ppTempLobs);
		m_ppTempLobs = NULL;
	}
	m_cTempLobs = 0;

	if (m_ppDateTimeParams)
	{
		::free(m_ppDateTimeParams);
		m_ppDateTimeParams = NULL;
	}
	m_cDateTimeParams = 0;

	implicitResultCount = 0;
}

void IoraCursor::DestroyLobsReturnBinding()
{
	while (m_nLobReturnBindsColCount)
	{
		while (m_nBLobBindsRowCount)
		{
			OCILobLocator*& pLoc =
				m_pppBLobReturningLocs[m_nLobReturnBindsColCount - 1][m_nBLobBindsRowCount
				- 1];
			if (pLoc)
			{
				DBAPI().OCIDescriptorFree(pLoc, OCI_DTYPE_LOB);
				pLoc = NULL;
			}
			--m_nBLobBindsRowCount;
		}

		delete m_pppBLobReturningLocs[--m_nLobReturnBindsColCount];
		delete m_ppLobReturningLens[m_nLobReturnBindsColCount];
	}
	if (m_ppLobReturnPlaceHolders)
	{
		::free(m_ppLobReturnPlaceHolders);
		m_ppLobReturnPlaceHolders = NULL;
	}
	delete m_pppBLobReturningLocs;
	m_pppBLobReturningLocs = NULL;
	delete m_ppLobReturningLens;
	m_ppLobReturningLens = NULL;
}


SAString IoraCursor::OraStatementSQL() const
{
	SAString sSQL;

	switch (m_pCommand->CommandType())
	{
	case SA_CmdSQLStmtRaw:
	case SA_CmdSQLStmt:
		sSQL = m_pCommand->CommandText();
		break;
	case SA_CmdStoredProc:
		sSQL = CallSubProgramSQL();
		break;
	default:
		assert(false);
	}

	return sSQL;
}

SAString IoraCursor::CallSubProgramSQL() const
{
	int nParams = m_pCommand->ParamCount();

	SAString sSQL;

	int i;
	// declare boolean parameters
	for (i = 0; i < nParams; ++i)
	{
		SAParam& Param = m_pCommand->ParamByIndex(i);
		if (SA_dtBool == Param.ParamType())
			sSQL += _TSA("bool") + Param.Name() + _TSA(" boolean;\n");
		if (SA_dtString == Param.ParamType() && SQLT_AFC == Param.ParamNativeType())
		{
			SAString s; s.Format(_TSA("afc") + Param.Name() + _TSA(" CHAR(%d);\n"), Param.ParamSize() > 0 ? Param.ParamSize() : 2000);
			sSQL += s;
		}
	}
	if (!sSQL.IsEmpty())
		sSQL = _TSA("declare\n") + sSQL;
	sSQL += _TSA("begin\n");

	// set the boolean parameters and check for return parameter
	SAString sExec;
	for (i = 0; i < nParams; ++i)
	{
		SAParam& Param = m_pCommand->ParamByIndex(i);
		if (SA_dtBool == Param.ParamType() && Param.isInput())
		{
			sSQL += _TSA("if :") + Param.Name() + _TSA(" > 0 then bool")
				+ Param.Name() + _TSA(":=true; else bool")
				+ Param.Name() + _TSA(":=false; end if;\n");
		}
		else if (SA_dtString == Param.ParamType() && SQLT_AFC == Param.ParamNativeType() && Param.isInput())
		{
			sSQL += _TSA("afc") + Param.Name() + _TSA(" := :") + Param.Name() + _TSA(";\n");
		}
		else if (SA_ParamReturn == Param.ParamDirType())
		{
			if (SA_dtBool == Param.ParamType())
				sExec = _TSA("bool");
			else if (SA_dtString == Param.ParamType() && SQLT_AFC == Param.ParamNativeType())
				sExec = _TSA("afc");
			else
				sExec = _TSA(":");
			sExec += Param.Name();
			sExec += _TSA(" :=");
		}
	}
	sSQL += sExec + m_pCommand->CommandText();

	// specify parameters
	sSQL += _TSA("(");
	SAString sParams;
	for (i = 0; i < nParams; ++i)
	{
		SAParam& Param = m_pCommand->ParamByIndex(i);
		if (Param.ParamDirType() == SA_ParamReturn)
			continue;
		if (Param.isDefault())
			continue;

		if (!sParams.IsEmpty())
			sParams += _TSA(", ");
		sParams += Param.Name() + _TSA("=>");
		if (SA_dtBool == Param.ParamType())
			sParams += _TSA("bool");
		else if (SA_dtString == Param.ParamType() && SQLT_AFC == Param.ParamNativeType())
			sParams += _TSA("afc");
		else
			sParams += _TSA(":");
		sParams += Param.Name();
	}
	sSQL += sParams;
	sSQL += _TSA(");\n");

	// set boolean output parameters
	for (i = 0; i < nParams; ++i)
	{
		SAParam& Param = m_pCommand->ParamByIndex(i);
		if (SA_ParamReturn == Param.ParamDirType() || Param.isOutput())
		{
			if (SA_dtBool == Param.ParamType())
			{
				sSQL += _TSA("if bool") + Param.Name() + _TSA(" then :")
					+ Param.Name() + _TSA(":=1; else :")
					+ Param.Name() + _TSA(":=0; end if;\n");
			}
			else if (SA_dtString == Param.ParamType() && SQLT_AFC == Param.ParamNativeType())
			{
				sSQL += _TSA(":") + Param.Name() + _TSA(" := afc") + Param.Name() + _TSA(";\n");
			}
		}
	}

	sSQL += _TSA("end;");
	return sSQL;
}

// There can be several reasons for reparsing (Prepare again)
// already prepared statement:
// 1) if we bind Lobs for update or insert and
//		temporary Lobs are not supported by client or server
//		then we have to add 'returning' clause
// 2) if statement was executed and we rebind with
//		different bind variable datatype (see ORA-01475 error)
void IoraCursor::CheckForReparseBeforeBinding(int nPlaceHolderCount,
	saPlaceHolder** ppPlaceHolders)
{
	// first check if we have to modify SQL statement and reparse
	// due to Lobs operations and lack of temporary Lobs support

	// quick check, if stmt type is not
	// Insert or Update then nothing to check
	if (m_nOraStmtType == OCI_STMT_UPDATE || m_nOraStmtType == OCI_STMT_INSERT)
	{
		SAString sOriginalStmt = OraStatementSQL();
		SAString sModifiedStmt;
		SAString sReturning;
		SAString sInto;

		saPlaceHolder** ppLobReturnPlaceHolders = NULL;
		int nLobReturnBindsColCount = 0;
		size_t nPos = 0l;
		for (int i = 0; i < nPlaceHolderCount; ++i)
		{
			sModifiedStmt += sOriginalStmt.Mid(nPos,
				ppPlaceHolders[i]->getStart() - nPos);

			bool bNull = ppPlaceHolders[i]->getParam()->isNull();
			if (!bNull && ppPlaceHolders[i]->getParam()->DataType() == SA_dtBLob
				&& !Connection().IsTemporaryLobSupported())
			{
				// replace param marker with empty_blob() function
				sModifiedStmt += _TSA("empty_blob()");
				if (!sReturning.IsEmpty())
					sReturning += _TSA(", ");
				sReturning += ppPlaceHolders[i]->getParam()->Name();
				if (!sInto.IsEmpty())
					sInto += _TSA(", ");
				sInto += _TSA(":");
				sInto += ppPlaceHolders[i]->getParam()->Name();

				sa_realloc((void**)&ppLobReturnPlaceHolders,
					sizeof(SAParam*) * (nLobReturnBindsColCount + 1));
				ppLobReturnPlaceHolders[nLobReturnBindsColCount] =
					ppPlaceHolders[i];
				++nLobReturnBindsColCount;
			}
			else if (!bNull && !Connection().IsTemporaryLobSupported()
				&& ppPlaceHolders[i]->getParam()->DataType() == SA_dtCLob)
			{
				// replace param marker with empty_clob() function
				sModifiedStmt += _TSA("empty_clob()");
				if (!sReturning.IsEmpty())
					sReturning += _TSA(", ");
				sReturning += ppPlaceHolders[i]->getParam()->Name();
				if (!sInto.IsEmpty())
					sInto += _TSA(", ");
				sInto += _TSA(":");
				sInto += ppPlaceHolders[i]->getParam()->Name();

				sa_realloc((void**)&ppLobReturnPlaceHolders,
					sizeof(SAParam*) * (nLobReturnBindsColCount + 1));
				ppLobReturnPlaceHolders[nLobReturnBindsColCount] =
					ppPlaceHolders[i];
				++nLobReturnBindsColCount;
			}
			else
				// remain unmodified
				sModifiedStmt += sOriginalStmt.Mid(
					ppPlaceHolders[i]->getStart(),
					ppPlaceHolders[i]->getEnd()
					- ppPlaceHolders[i]->getStart() + 1);

			nPos = ppPlaceHolders[i]->getEnd() + 1;
		}
		// copy tail
		if (nPos < sOriginalStmt.GetLength())
			sModifiedStmt += sOriginalStmt.Mid(nPos);

		if (nLobReturnBindsColCount)
		{
			// add/alter returning into clauses
			bool bAdd = true;
			if (bAdd) // add
			{
				sModifiedStmt += _TSA(" returning ");
				sModifiedStmt += sReturning;
				sModifiedStmt += _TSA(" into ");
				sModifiedStmt += sInto;
			}
			else // modify
			{
			}
		}

		if (nLobReturnBindsColCount // we have returning clause
			|| m_nLobReturnBindsColCount) // we had returning clause
		{
			try
			{
				InternalPrepare(sModifiedStmt);
			}
			catch (SAException&)
			{
				if (ppLobReturnPlaceHolders)
					::free(ppLobReturnPlaceHolders);
				throw;
			}
		}

		if (nLobReturnBindsColCount)
		{
			m_ppLobReturnPlaceHolders = ppLobReturnPlaceHolders;

			m_pppBLobReturningLocs =
				new OCILobLocator * *[nLobReturnBindsColCount];
			memset(m_pppBLobReturningLocs, 0,
				sizeof(OCILobLocator**) * nLobReturnBindsColCount);
			m_ppLobReturningLens = new ub4 * [nLobReturnBindsColCount];
			memset(m_ppLobReturningLens, 0,
				sizeof(ub4*) * nLobReturnBindsColCount);
			m_nLobReturnBindsColCount = nLobReturnBindsColCount;
		}
	}

	//  check if we need to reparse to avoid ORA-01475
	if (m_pDTY) // we have bound before
	{
		for (int i = 0; i < m_pCommand->ParamCount(); ++i)
		{
			SAParam& Param = m_pCommand->ParamByIndex(i);

			SADataType_t eDataType = Param.DataType();
			int dty = CnvtStdToNative(
				eDataType == SA_dtUnknown ? SA_dtString : eDataType, Param.ParamNativeType());

			if (m_pDTY[i] != dty)
			{
				InternalPrepare(OraStatementSQL());
				break;
			}
		}
	}
}

/*virtual */
void IoraCursor::InternalPrepare(const SAString& sStmt)
{
	// save because (extraction from Oracle docs):
	// "The pointer to the text of the statement must be available
	// as long as the statement is
	// executed, or data is fetched from it."
	m_sInternalPrepareStmt = sStmt;
	SA_TRACE_CMD(m_sInternalPrepareStmt);

#ifdef SA_UNICODE
	if (DBAPI().UseUCS2())
		Check(DBAPI().OCIStmtPrepare(
			m_handles.m_pOCIStmt,
			m_handles.m_pOCIError,
			(CONST text*)m_sInternalPrepareStmt.GetUTF16Chars(),
			(ub4)m_sInternalPrepareStmt.GetUTF16CharsLength() * sizeof(utext),
			OCI_NTV_SYNTAX,
			OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	else
#endif
		Check(
			DBAPI().OCIStmtPrepare(m_handles.m_pOCIStmt,
				m_handles.m_pOCIError,
				(CONST text*) m_sInternalPrepareStmt.GetMultiByteChars(),
				(ub4)m_sInternalPrepareStmt.GetMultiByteCharsLength(),
				OCI_NTV_SYNTAX, OCI_DEFAULT), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);

	m_nOraStmtType = 0; // unknown
	// no binds are in effect after parsing
	if (m_pDTY)
	{
		::free(m_pDTY);
		m_pDTY = NULL;
	}
	DestroyLobsReturnBinding();

	// readStmtType
	Check(
		DBAPI().OCIAttrGet(m_handles.m_pOCIStmt, OCI_HTYPE_STMT,
			&m_nOraStmtType, NULL, OCI_ATTR_STMT_TYPE,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);
}

/*virtual */
void IoraCursor::Prepare(const SAString&/*sStmt*/,
	SACommandType_t/* eCmdType*/, int/* nPlaceHolderCount*/,
	saPlaceHolder** /*ppPlaceHolders*/)
{
	// always compile original to check errors
	InternalPrepare(OraStatementSQL());
}

// *ppLob should be allocated
void IoraCursor::CreateTemporaryLob(OCILobLocator** ppLob, SAParam& Param)
{
	if (!DBAPI().OCILobCreateTemporary)
	{
		assert(false);
		return;
	}

	ub1 csfrm = SQLCS_IMPLICIT;
	if (0
		== Param.Option(_TSA("OCI_ATTR_CHARSET_FORM")).CompareNoCase(
			_TSA("SQLCS_NCHAR")))
		csfrm = SQLCS_NCHAR;

	ub1 lobtype;
	switch (Param.DataType())
	{
	case SA_dtBLob:
		lobtype = OCI_TEMP_BLOB;
		break;
	case SA_dtCLob:
		lobtype = OCI_TEMP_CLOB;
#ifdef SA_UNICODE
		if (DBAPI().UseUCS2())
			csfrm = SQLCS_NCHAR;
#endif
		break;
	default:
		assert(false);
		return;
	}

	Check(
		DBAPI().OCILobCreateTemporary(
			Connection().m_handles.m_pOCISvcCtx,
			m_handles.m_pOCIError, *ppLob, OCI_DEFAULT, csfrm, lobtype,
			OCI_ATTR_NOCACHE, OCI_DURATION_SESSION),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	sa_realloc((void**)&m_ppTempLobs,
		(m_cTempLobs + 1) * sizeof(OCILobLocator*));
	m_ppTempLobs[m_cTempLobs] = *ppLob;
	++m_cTempLobs;

	BindLob(*ppLob, Param);
}

void IoraCursor::SetCharSetOptions(const SAString& sOCI_ATTR_CHARSET_FORM,
	const SAString& sOCI_ATTR_CHARSET_ID, dvoid* trgthndlp, ub4 trghndltyp)
{
	if (!sOCI_ATTR_CHARSET_FORM.IsEmpty())
	{
		if (0 == sOCI_ATTR_CHARSET_FORM.CompareNoCase(_TSA("SQLCS_IMPLICIT")))
		{
			ub1 form = SQLCS_IMPLICIT;
			Check(
				DBAPI().OCIAttrSet(trgthndlp, trghndltyp, (dvoid*)&form,
					(ub4)0, (ub4)OCI_ATTR_CHARSET_FORM,
					m_handles.m_pOCIError), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);
		}
		else if (0 == sOCI_ATTR_CHARSET_FORM.CompareNoCase(_TSA("SQLCS_NCHAR")))
		{
			ub1 form = SQLCS_NCHAR;
			Check(
				DBAPI().OCIAttrSet(trgthndlp, trghndltyp, (dvoid*)&form,
					(ub4)0, (ub4)OCI_ATTR_CHARSET_FORM,
					m_handles.m_pOCIError), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);
		}
	}

	if (!sOCI_ATTR_CHARSET_ID.IsEmpty())
	{
		ub2 id = DBAPI().GetCharsetId(sOCI_ATTR_CHARSET_ID);

		Check(
			DBAPI().OCIAttrSet(trgthndlp, trghndltyp, (dvoid*)&id,
				(ub4)0, (ub4)OCI_ATTR_CHARSET_ID,
				m_handles.m_pOCIError), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);
	}
}

void IoraCursor::Bind(int nPlaceHolderCount, saPlaceHolder** ppPlaceHolders)
{
	CheckForReparseBeforeBinding(nPlaceHolderCount, ppPlaceHolders);

	sa_realloc((void**)&m_pDTY, sizeof(int) * m_pCommand->ParamCount());

	// we should bind all params, not place holders in Oracle
	AllocBindBuffer(sizeof(sb2), sizeof(ub2));
	void* pBuf = m_pParamBuffer;

	ub4 nLobReturnBindsColCount = 0;

	for (int i = 0; i < m_pCommand->ParamCount(); ++i)
	{
		SAParam& Param = m_pCommand->ParamByIndex(i);

		void* pInd;
		void* pSize;
		size_t nDataBufSize;
		void* pValue;
		IncParamBuffer(pBuf, pInd, pSize, nDataBufSize, pValue);

		if (Param.isDefault())
			continue;

		SADataType_t eDataType = Param.DataType();
		ub2 dty = (ub2)CnvtStdToNative(
			eDataType == SA_dtUnknown ? SA_dtString : eDataType, Param.ParamNativeType());
		/*
		if (dty == SQLT_AFC && nDataBufSize > 2000 * sizeof(SAChar))
			dty = SQLT_CHR; // Use VARCHAR2 type for too long strings
			*/

		m_pDTY[i] = (int)dty;

		sb2* indp = (sb2*)pInd; // bind null indicator
		dvoid* valuep = pValue;
		sb4 value_sz = (sb4)nDataBufSize; // allocated
		ub2* alenp = (ub2*)pSize;

		// this will be adjusted if Param is input
		*alenp = (ub2)nDataBufSize;

		// special code for ref cursors
		if (eDataType == SA_dtCursor)
		{
			*indp = OCI_IND_NOTNULL; // field is not null

			assert(nDataBufSize == sizeof(OCIStmt*));
			Param.setAsCursor()->setConnection(m_pCommand->Connection());
			*((OCIStmt**)valuep) =
				((oraCommandHandles*)Param.asCursor()->NativeHandles())->m_pOCIStmt;
		}
		else
		{
			*indp = OCI_IND_NULL;
			if (isInputParam(Param))
			{
				if (Param.isNull())
					*indp = OCI_IND_NULL; // field is null
				else
					*indp = OCI_IND_NOTNULL; // field is not null

				*alenp = (ub2)InputBufferSize(Param);
				assert(value_sz >= *alenp);

				if (!Param.isNull())
				{
					switch (eDataType)
					{
					case SA_dtUnknown:
						throw SAException(SA_Library_Error, SA_Library_Error_UnknownParameterType, m_pCommand->CommandText(), -1,
							IDS_UNKNOWN_PARAMETER_TYPE,
							(const SAChar*)Param.Name());
					case SA_dtBool:
						// there is no "native" boolean type in Oracle,
						// so treat boolean as 16-bit signed INTEGER in Oracle
						assert(*alenp == sizeof(short));
						*(short*)valuep = (short)Param.asBool();
						break;
					case SA_dtShort:
						assert(*alenp == sizeof(short));
						*(short*)valuep = Param.asShort();
						break;
					case SA_dtUShort:
						assert(*alenp == sizeof(unsigned short));
						*(unsigned short*)valuep = Param.asUShort();
						break;
					case SA_dtLong:
						assert(*alenp == sizeof(long));
						*(long*)valuep = Param.asLong();
						break;
					case SA_dtULong:
						assert(*alenp == sizeof(unsigned long));
						*(unsigned long*)valuep = Param.asULong();
						break;
					case SA_dtDouble:
						assert(*alenp == sizeof(double));
						*(double*)valuep = Param.asDouble();
						break;
					case SA_dtInt64:
					case SA_dtUInt64:
					case SA_dtNumeric:
						assert(*alenp == sizeof(OraVARNUM_t));
						// Oracle internal number representation
						Connection().CnvtNumericToInternal(Param.asNumeric(), *(OraVARNUM_t*)valuep);
						break;
					case SA_dtDateTime:
						if (Connection().m_bUseTimeStamp
							&& (dty == SQLT_TIMESTAMP || dty == SQLT_TIMESTAMP_TZ)
							&& *alenp != sizeof(OraDATE_t))
						{
							AllocDateTimeParam((OCIDateTime**)valuep);
							Connection().CnvtDateTimeToInternal(
								Param.asDateTime(),
								*((OCIDateTime**)valuep));
						}
						else
						{
							assert(*alenp == sizeof(OraDATE_t));
							// Oracle internal date/time representation
							Connection().CnvtDateTimeToInternal(Param.asDateTime(), (OraDATE_t*)valuep);
						}
						break;
					case SA_dtString:
#ifdef SA_UNICODE
						if (DBAPI().UseUCS2())
						{
							assert(*alenp == (ub2)(Param.asString().GetUTF16CharsLength() * sizeof(utext)));
							memcpy(valuep, Param.asString().GetUTF16Chars(), *alenp);
						}
						else
#endif
						{
							assert(
								*alenp == (ub2)Param.asString().GetMultiByteCharsLength());
							memcpy(valuep, Param.asString().GetMultiByteChars(),
								*alenp);
						}
						break;
					case SA_dtBytes:
						assert(
							*alenp == (ub2)Param.asBytes().GetBinaryLength());
						memcpy(valuep, (const void*)Param.asBytes(), *alenp);
						break;
					case SA_dtLongBinary:
						assert(*alenp == sizeof(LongContext_t));
						break;
					case SA_dtLongChar:
						assert(*alenp == sizeof(LongContext_t));
						break;
					case SA_dtBLob:
					case SA_dtCLob:
						assert(
							*alenp == sizeof(OCILobLocator*) || *alenp == sizeof(BlobReturningContext_t));
						break;
					case SA_dtCursor:
						assert(false);
						// already handled
						break;
					default:
						assert(false);
					}
				}
			}
		}

		bool bLongPiecewise = isLong(eDataType);
		bool bLob = isLob(eDataType);
		bool bLobReturning =
			bLob
			&& (m_nOraStmtType == OCI_STMT_UPDATE
				|| m_nOraStmtType == OCI_STMT_INSERT)
			&& !Param.isNull()
			&& !Connection().IsTemporaryLobSupported();

		OCIBind* pOCIBind = NULL;
		if (bLongPiecewise)
		{
#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
				Check(DBAPI().OCIBindByName(
					m_handles.m_pOCIStmt,
					&pOCIBind,
					m_handles.m_pOCIError,
					(CONST text*)Param.Name().GetUTF16Chars(),
					(sb4)Param.Name().GetUTF16CharsLength() * sizeof(utext),
					valuep, SB4MAXVAL, dty,
					indp, NULL,
					NULL, 0, NULL, OCI_DATA_AT_EXEC), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			else
#endif
				Check(
					DBAPI().OCIBindByName(m_handles.m_pOCIStmt, &pOCIBind,
						m_handles.m_pOCIError,
						(CONST text*) Param.Name().GetMultiByteChars(),
						(sb4)Param.Name().GetLength(), valuep, SB4MAXVAL,
						dty, indp, NULL, NULL, 0, NULL, OCI_DATA_AT_EXEC),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			LongContext_t* pLongContext = (LongContext_t*)pValue;
			pLongContext->pReader = &Param;
			pLongContext->pWriter = &Param;
			pLongContext->pInd = indp;

			OCICallbackInBind icbfp = &LongInBind; // always assign InBind, otherwise OutBind is not used and Oracle do piecewise instead of callbacks
			OCICallbackOutBind ocbfp = NULL;
			if (isOutputParam(Param))
				ocbfp = &LongOutBind;
			Check(
				DBAPI().OCIBindDynamic(pOCIBind, m_handles.m_pOCIError,
					pLongContext, icbfp, pLongContext, ocbfp),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			pLongContext->eState = LongContextCallback;
		}
		else if (bLob)
		{
			if (bLobReturning)
			{
				// bind Lobs returning into
				assert(m_nLobReturnBindsColCount);
#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					Check(DBAPI().OCIBindByName(
						m_handles.m_pOCIStmt,
						&pOCIBind,
						m_handles.m_pOCIError,
						(CONST text*)Param.Name().GetUTF16Chars(), (sb4)Param.Name().GetUTF16CharsLength() * sizeof(utext),
						NULL, (sb4)sizeof(OCILobLocator*), dty,
						NULL, NULL,
						NULL, 0, NULL, OCI_DATA_AT_EXEC), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				else
#endif
					Check(
						DBAPI().OCIBindByName(m_handles.m_pOCIStmt, &pOCIBind,
							m_handles.m_pOCIError,
							(CONST text*) Param.Name().GetMultiByteChars(),
							(sb4)Param.Name().GetLength(), NULL,
							(sb4)sizeof(OCILobLocator*), dty, NULL, NULL,
							NULL, 0, NULL, OCI_DATA_AT_EXEC),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

				BlobReturningContext_t* pCtx = (BlobReturningContext_t*)valuep;
				pCtx->pParam = &Param;
				pCtx->pOCIError = m_handles.m_pOCIError;
				pCtx->pAPI = &DBAPI();
				pCtx->pppOCILobLocators = m_pppBLobReturningLocs;
				pCtx->ppLobLocatorsLens = m_ppLobReturningLens;
				pCtx->nLobLocatorCol = nLobReturnBindsColCount++;
				pCtx->pnLobReturnBindsColCount = &m_nLobReturnBindsColCount;
				pCtx->pnBLobBindsRowCount = &m_nBLobBindsRowCount;
				Check(
					DBAPI().OCIBindDynamic(pOCIBind,
						m_handles.m_pOCIError, NULL,
						&LobReturningInBind, pCtx,
						&LobReturningOutBind), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
			}
			else
			{
				Check(
					DBAPI().OCIDescriptorAlloc(
						getOCIEnv(),
						(dvoid**)valuep, OCI_DTYPE_LOB, 0, NULL),
					getOCIEnv(),
					OCI_HTYPE_ENV);

				if (!Param.isNull())
					CreateTemporaryLob((OCILobLocator**)valuep, Param);

#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					Check(DBAPI().OCIBindByName(
						m_handles.m_pOCIStmt,
						&pOCIBind,
						m_handles.m_pOCIError,
						(CONST text*)Param.Name().GetUTF16Chars(),
						(sb4)Param.Name().GetUTF16CharsLength() * sizeof(utext),
						valuep, value_sz, dty,
						indp, alenp,
						NULL, 0, NULL, OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				else
#endif
					Check(
						DBAPI().OCIBindByName(m_handles.m_pOCIStmt, &pOCIBind,
							m_handles.m_pOCIError,
							(CONST text*) Param.Name().GetMultiByteChars(),
							(sb4)Param.Name().GetLength(), valuep,
							value_sz, dty, indp, alenp, NULL, 0, NULL,
							OCI_DEFAULT), m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);
			}
		}
		else
		{
			switch (eDataType)
			{
			case SA_dtString:
			case SA_dtBytes:
				break;
			case SA_dtDateTime: // we should allocate the timestamp handle for return parameters
				if (!(isInputParam(Param) && !Param.isNull())
					&& Connection().m_bUseTimeStamp
					&& (dty == SQLT_TIMESTAMP || dty == SQLT_TIMESTAMP_TZ)
					&& *alenp != sizeof(OraDATE_t))
					AllocDateTimeParam((OCIDateTime**)valuep);
				break;
			default:
				// to avoid Ora-03135 or Ora-01460
				value_sz = *alenp;
				alenp = NULL;
			}

#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
				Check(DBAPI().OCIBindByName(
					m_handles.m_pOCIStmt,
					&pOCIBind,
					m_handles.m_pOCIError,
					(CONST text*)Param.Name().GetUTF16Chars(),
					(sb4)Param.Name().GetUTF16CharsLength() * sizeof(utext),
					valuep, value_sz, dty,
					indp, alenp,
					NULL, 0, NULL, OCI_DEFAULT), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			else
#endif
				Check(
					DBAPI().OCIBindByName(m_handles.m_pOCIStmt, &pOCIBind,
						m_handles.m_pOCIError,
						(CONST text*) Param.Name().GetMultiByteChars(),
						(sb4)Param.Name().GetLength(), valuep, value_sz,
						dty, indp, alenp, NULL, 0, NULL, OCI_DEFAULT),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		}

		assert(pOCIBind);

		// if there are known options for this parameter, set them
		SAString sOCI_ATTR_CHARSET_FORM = Param.Option(_TSA("OCI_ATTR_CHARSET_FORM"));
#ifdef SA_UNICODE
		if (!sOCI_ATTR_CHARSET_FORM.IsEmpty() && DBAPI().UseUCS2())
		{
			sOCI_ATTR_CHARSET_FORM = SAString(_TSA("SQLCS_NCHAR"));
		}
#endif            
		SetCharSetOptions(sOCI_ATTR_CHARSET_FORM,
			Param.Option(_TSA("OCI_ATTR_CHARSET_ID")), pOCIBind,
			OCI_HTYPE_BIND);
	}

	assert(nLobReturnBindsColCount == m_nLobReturnBindsColCount);
}

void IoraCursor::AllocDateTimeParam(OCIDateTime** ppParam)
{
	Check(
		DBAPI().OCIDescriptorAlloc(
			getOCIEnv(),
			(dvoid**)ppParam, OCI_DTYPE_TIMESTAMP_TZ, 0, NULL),
		getOCIEnv(),
		OCI_HTYPE_ENV);

	sa_realloc((void**)&m_ppDateTimeParams,
		(m_cDateTimeParams + 1) * sizeof(OCIDateTime*));
	m_ppDateTimeParams[m_cDateTimeParams] = *ppParam;
	++m_cDateTimeParams;
}

/*virtual */
void IoraCursor::UnExecute()
{
	// free OCI allocators
	FreeTemporaryLobsIfAny();
	FreeDateTimeParamsIfAny();

	for (int nField = 1;
		m_pCommand->m_bSelectBuffersSet
		&& nField <= m_pCommand->FieldCount(); ++nField)
	{
		SAField& Field = m_pCommand->Field(nField);
		size_t nDataBufSize;
		void* pValue;

		GetFieldBuffer(nField, pValue, nDataBufSize);

		if (NULL == pValue || 0 == nDataBufSize)
			continue;

		ub4 i;

		switch (Field.FieldType())
		{
		case SA_dtDateTime:
			if (Connection().m_bUseTimeStamp && nDataBufSize != sizeof(OraDATE_t))
			{
				ub4 dtype = OCI_DTYPE_TIMESTAMP;

				if (Field.FieldNativeType() == SQLT_TIME_TZ ||
					Field.FieldNativeType() == SQLT_TIMESTAMP_TZ ||
					Field.FieldNativeType() == SQLT_TIMESTAMP_LTZ)
					dtype = OCI_DTYPE_TIMESTAMP_TZ;

				for (i = 0; i < m_cRowsToPrefetch; ++i)
					DBAPI().OCIDescriptorFree((dvoid*)*((OCIDateTime**)pValue + i), dtype);
			}
			break;
		case SA_dtBLob:
		case SA_dtCLob:
			if (Field.FieldNativeType() == SQLT_BFILE)
			{
				for (i = 0; i < m_cRowsToPrefetch; ++i)
					DBAPI().OCIDescriptorFree(
						(dvoid*)*((OCILobLocator**)pValue + i),
						OCI_DTYPE_FILE);
			}
			else
			{
				for (i = 0; i < m_cRowsToPrefetch; ++i)
				{
					FreeLobIfTemporary(*((OCILobLocator**)pValue + i));
					DBAPI().OCIDescriptorFree(
						(dvoid*)*((OCILobLocator**)pValue + i),
						OCI_DTYPE_LOB);
				}
			}
			break;
		case SA_dtLongBinary:
		case SA_dtLongChar:
			for (i = 0; i < m_cRowsToPrefetch; ++i)
			{
				LongContext_t* pLongContext = ((LongContext_t*)pValue) + i;
				if (NULL != pLongContext->pReaderCache)
				{
					delete pLongContext->pReaderCache;
					pLongContext->pReaderCache = NULL;
				}
			}
			break;
		case SA_dtCursor:
			if (NULL != Field.asCursor())
				Field.asCursor()->UnExecute();
			break;
		default:
			break;
		}
	}

	m_bResultSetCanBe = false;

	implicitResultCount = 0;
}

/*virtual */
void IoraCursor::Execute(int nPlaceHolderCount, saPlaceHolder** ppPlaceHolders)
{
	if (m_pCommand->ParamCount() > 0)
		Bind(nPlaceHolderCount, ppPlaceHolders);

	try
	{
		// check for bulk reading
		SAString sOption = m_pCommand->Option(SACMD_PREFETCH_ROWS);
		if (!sOption.IsEmpty())
		{
			ub4 prefetch = (ub4)sa_tstoi(sOption); // prefetch rows count
			if (prefetch)
				Check(
					DBAPI().OCIAttrSet(m_handles.m_pOCIStmt,
						OCI_HTYPE_STMT, &prefetch, 0,
						OCI_ATTR_PREFETCH_ROWS, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR,
					m_handles.m_pOCIStmt);
		}

		sOption = m_pCommand->Option(_TSA("OCI_ATTR_PREFETCH_ROWS"));
		if (!sOption.IsEmpty())
		{
			ub4 prefetch = (ub4)sa_tstoi(sOption); // prefetch rows count
			Check(
				DBAPI().OCIAttrSet(m_handles.m_pOCIStmt,
					OCI_HTYPE_STMT, &prefetch, 0,
					OCI_ATTR_PREFETCH_ROWS, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR,
				m_handles.m_pOCIStmt);
		}

		sOption = m_pCommand->Option(_TSA("OCI_ATTR_PREFETCH_MEMORY"));
		if (!sOption.IsEmpty())
		{
			ub4 prefetch = (ub4)sa_tstoi(sOption); // prefetch rows count
			Check(
				DBAPI().OCIAttrSet(m_handles.m_pOCIStmt,
					OCI_HTYPE_STMT, &prefetch, 0,
					OCI_ATTR_PREFETCH_MEMORY, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR,
				m_handles.m_pOCIStmt);
		}


		ub4 mode = OCI_DEFAULT;

		if (isSetScrollable())
		{
			mode |= OCI_STMT_SCROLLABLE_READONLY;

			ub4 prefetch = (ub4)1; // prefetch rows count = 1 when scrollable
			Check(
				DBAPI().OCIAttrSet(m_handles.m_pOCIStmt, OCI_HTYPE_STMT,
					&prefetch, 0, OCI_ATTR_PREFETCH_ROWS,
					m_handles.m_pOCIError), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR, m_handles.m_pOCIStmt);
		}

		if (m_pCommand->Connection()->AutoCommit() == SA_AutoCommitOn)
			mode |= OCI_COMMIT_ON_SUCCESS;

		sword rc = DBAPI().OCIStmtExecute(
			Connection().m_handles.m_pOCISvcCtx,
			m_handles.m_pOCIStmt, m_handles.m_pOCIError,
			m_nOraStmtType == OCI_STMT_SELECT ? 0 : 1, 0, (OCISnapshot*)NULL,
			(OCISnapshot*)NULL, mode);

		Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR,
			m_handles.m_pOCIStmt);

		if (NULL != DBAPI().OCIStmtGetNextResult)
		{
			Check(DBAPI().OCIAttrGet(m_handles.m_pOCIStmt, OCI_HTYPE_STMT, &implicitResultCount, 0,
				OCI_ATTR_IMPLICIT_RESULT_COUNT, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR, m_handles.m_pOCIStmt);
		}

		if (m_nLobReturnBindsColCount)
			BindReturningLobs();

		m_bResultSetCanBe = true;

		ConvertOutputParams(); // if any
	}
	catch (SAException&) // clean-up
	{
		try
		{
			FreeTemporaryLobsIfAny();
			FreeDateTimeParamsIfAny();
		}
		catch (SAException&)
		{
		}
		throw;
	}
}

/*virtual */
void IoraCursor::Cancel()
{
	Check(
		DBAPI().OCIBreak(
			Connection().m_handles.m_pOCISvcCtx,
			m_handles.m_pOCIError), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);
}

// returns total size written
ub4 IoraCursor::BindLob(OCILobLocator* pLob, SAParam& Param)
{
	size_t nActualWrite;
	SAPieceType_t ePieceType = SA_FirstPiece;
	void* pBuf;

	ub4 offset = 1;
	ub1 csfrm = SQLCS_IMPLICIT;
	if (0
		== Param.Option(_TSA("OCI_ATTR_CHARSET_FORM")).CompareNoCase(
			_TSA("SQLCS_NCHAR")))
		csfrm = SQLCS_NCHAR;
	SADummyConverter DummyConverter;
	ISADataConverter* pIConverter = &DummyConverter;
	size_t nCnvtSize, nCnvtPieceSize = 0l;
	SAPieceType_t eCnvtPieceType;
#ifdef SA_UNICODE
	bool bUnicode = DBAPI().UseUCS2() &&
		(Param.ParamType() == SA_dtCLob || Param.DataType() == SA_dtCLob);
	if (bUnicode)
		csfrm = SQLCS_NCHAR;
#ifndef SQLAPI_WINDOWS
	SAUnicodeUTF16Converter UnicodeUtf2Converter;
	if (bUnicode)
		pIConverter = &UnicodeUtf2Converter;
#endif
#endif

	while ((nActualWrite = Param.InvokeWriter(ePieceType, SB4MAXVAL, pBuf)) != 0)
	{
		pIConverter->PutStream((unsigned char*)pBuf, nActualWrite, ePieceType);
		// smart while: initialize nCnvtPieceSize before calling pIConverter->GetStream
		while (nCnvtPieceSize = nActualWrite, pIConverter->GetStream(
			(unsigned char*)pBuf, nCnvtPieceSize, nCnvtSize,
			eCnvtPieceType))
		{
			ub4 amt = (ub4)(
#ifdef SA_UNICODE
				bUnicode ? (nCnvtSize / sizeof(utext)) :
#endif
				nCnvtSize);
			Check(
				DBAPI().OCILobWrite(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pLob, &amt, offset, pBuf,
					(ub4)nCnvtSize, OCI_ONE_PIECE, NULL, NULL, (ub2)(
#ifdef SA_UNICODE
						bUnicode ? OCI_UCS2ID :
#endif
						0), csfrm), m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			offset += amt;
		}

		if (ePieceType == SA_LastPiece)
			break;
	}

	return (offset - 1);
}

void IoraCursor::BindReturningLobs()
{
	for (unsigned int nCol = 0; nCol < m_nLobReturnBindsColCount; ++nCol)
	{
		SAParam& Param = *m_ppLobReturnPlaceHolders[nCol]->getParam();

		ub4 nLobSize = 0;

		for (unsigned int nRow = 0; nRow < m_nBLobBindsRowCount; ++nRow)
		{
			if (nRow == 0)
				nLobSize = BindLob(m_pppBLobReturningLocs[nCol][0], Param);
			else
			{
				Check(
					DBAPI().OCILobCopy(
						Connection().m_handles.m_pOCISvcCtx,
						m_handles.m_pOCIError,
						m_pppBLobReturningLocs[nCol][nRow],
						m_pppBLobReturningLocs[nCol][0], nLobSize, 1,
						1), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			}
		}
	}
}

/*static */
sb4 IoraCursor::LongInBind(dvoid* ictxp, OCIBind* /*bindp*/, ub4/* iter*/,
	ub4/* index*/, dvoid** bufpp, ub4* alenp, ub1* piecep, dvoid** indpp)
{
	LongContext_t* pLongContext = (LongContext_t*)ictxp;

	SADummyConverter DummyConverter;
	ISADataConverter* pIConverter = &DummyConverter;
	SAPieceType_t eCnvtPieceType;
#if defined(SA_UNICODE) && ! defined(SQLAPI_WINDOWS)
	SAUnicodeUTF16Converter UnicodeUtf2Converter;
	if (pLongContext->pWriter->DataType() == SA_dtLongChar)
		pIConverter = &UnicodeUtf2Converter;
#endif

	if (!isInputParam(*(SAParam*)pLongContext->pWriter))
	{
		*pLongContext->pInd = -1;
		*bufpp = NULL;
		*alenp = 0;
		*piecep = OCI_ONE_PIECE;
		*indpp = pLongContext->pInd;
		return OCI_CONTINUE;
	}

	SAPieceType_t ePieceType;
	if (*piecep == OCI_FIRST_PIECE)
		ePieceType = SA_FirstPiece;
	else if (*piecep == OCI_NEXT_PIECE)
		ePieceType = SA_NextPiece;
	else
		assert(false);

	void* pBuf;
	size_t nCnvtSize, nActualWrite = pLongContext->pWriter->InvokeWriter(
		ePieceType, SB4MAXVAL, pBuf);

	eCnvtPieceType = SA_OnePiece;
	pIConverter->PutStream((unsigned char*)pBuf, nActualWrite, eCnvtPieceType);
	eCnvtPieceType = SA_OnePiece;
	nCnvtSize = nActualWrite;
	pIConverter->GetStream((unsigned char*)pBuf, nActualWrite, nCnvtSize,
		eCnvtPieceType);
	*alenp = (ub4)nCnvtSize;

	*bufpp = pBuf;

	if (!*alenp || ePieceType == SA_LastPiece)
		*piecep = OCI_LAST_PIECE;
	if (!*alenp)
		*bufpp = NULL;

	return OCI_CONTINUE;
}

/*static */
sb4 IoraCursor::LongOutBind(dvoid* octxp, OCIBind* /*bindp*/, ub4 iter,
	ub4/* index*/, dvoid** bufpp, ub4** alenpp, ub1* piecep, dvoid** indpp,
	ub2** /*rcodep*/)
{
	return LongDefineOrOutBind(octxp, iter, bufpp, alenpp, piecep, indpp);
}

/*static */
sb4 IoraCursor::LobReturningInBind(dvoid* /*ictxp*/, OCIBind* /*bindp*/,
	ub4/* iter*/, ub4/* index*/, dvoid** bufpp, ub4* alenp, ub1* piecep,
	dvoid** indpp)
{
	*bufpp = NULL;
	*alenp = 0;
	*piecep = OCI_ONE_PIECE;
	*indpp = &stat_m_BLobReturningNullInd;

	return OCI_CONTINUE;
}

/*static */
sb4 IoraCursor::LobReturningOutBind(dvoid* octxp, OCIBind* bindp, ub4/* iter*/,
	ub4 index, dvoid** bufpp, ub4** alenp, ub1* piecep, dvoid** /*indpp*/,
	ub2** /*rcodep*/)
{
	BlobReturningContext_t* pCtx = (BlobReturningContext_t*)octxp;
	oraAPI* pAPI = pCtx->pAPI;

	if (index == 0 && pCtx->nLobLocatorCol == 0)
	{
		assert(*pCtx->pnBLobBindsRowCount == 0);
		pAPI->Check(
			pAPI->OCIAttrGet(bindp, OCI_HTYPE_BIND,
				pCtx->pnBLobBindsRowCount, NULL, OCI_ATTR_ROWS_RETURNED,
				pCtx->pOCIError), pCtx->pOCIError, OCI_HTYPE_ERROR);

		for (unsigned int nCol = 0; nCol < *pCtx->pnLobReturnBindsColCount;
			++nCol)
		{
			assert(pCtx->pppOCILobLocators[nCol] == NULL);
			pCtx->pppOCILobLocators[nCol] =
				new OCILobLocator * [*pCtx->pnBLobBindsRowCount];
			memset(pCtx->pppOCILobLocators[nCol], 0,
				sizeof(OCILobLocator*) * *pCtx->pnBLobBindsRowCount);
			assert(pCtx->ppLobLocatorsLens[nCol] == NULL);
			pCtx->ppLobLocatorsLens[nCol] = new ub4[*pCtx->pnBLobBindsRowCount];
			// allocate Lob locators for all rows in this bind
			for (unsigned int nRow = 0; nRow < *pCtx->pnBLobBindsRowCount;
				nRow++)
			{
				pAPI->Check(
					pAPI->OCIDescriptorAlloc(pAPI->m_pOCIEnv,
						(dvoid**)&pCtx->pppOCILobLocators[nCol][nRow],
						OCI_DTYPE_LOB, 0, NULL), pAPI->m_pOCIEnv,
					OCI_HTYPE_ENV);
				pCtx->ppLobLocatorsLens[nCol][nRow] =
					(ub4)sizeof(OCILobLocator*);
			}
		}
	}

	*bufpp = pCtx->pppOCILobLocators[pCtx->nLobLocatorCol][index];
	*alenp = &pCtx->ppLobLocatorsLens[pCtx->nLobLocatorCol][index];
	*piecep = OCI_ONE_PIECE;

	return OCI_CONTINUE;
}

bool IoraCursor::ResultSetExists()
{
	if (!m_bResultSetCanBe)
		return false;

	switch (m_nOraStmtType)
	{
	case OCI_STMT_SELECT:
		return true;
	case OCI_STMT_UPDATE:
		return false;
	case OCI_STMT_DELETE:
		return false;
	case OCI_STMT_INSERT:
		return false;
	case OCI_STMT_CREATE:
	case OCI_STMT_DROP:
	case OCI_STMT_ALTER:
		return false;
	case OCI_STMT_BEGIN:
		return false;
	case OCI_STMT_DECLARE:
		if (NULL != DBAPI().OCIStmtGetNextResult && implicitResultCount > 0)
		{
			if (NULL == m_handles.m_pOCIStmtImplRes)
			{
				OCIStmt* pStmt = NULL;
				ub4 rtype = 0;
				sword rc = DBAPI().OCIStmtGetNextResult(m_handles.m_pOCIStmt, m_handles.m_pOCIError, (void**)&pStmt, &rtype, OCI_DEFAULT);
				switch (rc)
				{
				case OCI_SUCCESS:
					if (rtype == OCI_RESULT_TYPE_SELECT)
					{
						m_handles.m_pOCIStmtImplRes = pStmt;
						return true;
					}
					else
						return false;
				case OCI_NO_DATA:
					m_bResultSetCanBe = false;
					return false;
				default:
					Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR, m_handles.m_pOCIStmt);
				}

			}
			return true;
		}
		return false;
	}

	return false;
}

/*virtual */
int IoraCursor::CnvtStdToNative(SADataType_t eDataType, int/* nativeType*/) const
{
	ub2 dty;

	switch (eDataType)
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownDataType, -1, IDS_UNKNOWN_DATA_TYPE);
	case SA_dtBool:
		// there is no "native" boolean type in Oracle,
		// so treat boolean as 16-bit signed INTEGER in Oracle
		dty = SQLT_INT; // 16-bit signed integer
		break;
	case SA_dtShort:
		dty = SQLT_INT; // 16-bit signed integer
		break;
	case SA_dtUShort:
		dty = SQLT_UIN; // 16-bit usigned integer
		break;
	case SA_dtLong:
		dty = SQLT_INT; // 32-bit signed integer
		break;
	case SA_dtULong:
		dty = SQLT_UIN; // 32-bit unsigned integer
		break;
	case SA_dtDouble:
		// For native binary double, OCI 10.1 and higher required
		// but sometime people try to connect to olde server with new client
		// then ORA-03115 occurs
		// dty = NULL != DBAPI().OCILobRead2 ? SQLT_BDOUBLE:SQLT_FLT;
		dty = SQLT_FLT;
		break;
	case SA_dtInt64:
	case SA_dtUInt64:
	case SA_dtNumeric:
		dty = SQLT_VNU; // VARNUM
		break;
	case SA_dtDateTime:
		if (Connection().m_bUseTimeStamp)
			dty = SQLT_TIMESTAMP_TZ; // TIMESTAMP
		else
			dty = SQLT_DAT; // DATE
		break;
	case SA_dtString:
		// using SQLT_CHR can cause problems when 
		// binding/comparing with CHAR(n) columns
		// like 'Select * from my_table where my_char_20 = :1'
		// if we used SQLT_CHR we would have to pad bind value with spaces
		if (m_pCommand->CommandType() == SA_CmdSQLStmt)
			dty = SQLT_AFC; // CHAR
		else
			dty = SQLT_CHR; // VARCHAR2
		break;
	case SA_dtBytes:
		dty = SQLT_BIN; // RAW
		break;
	case SA_dtLongBinary:
		dty = SQLT_LBI; // LONG RAW
		break;
	case SA_dtBLob:
		dty = SQLT_BLOB; // Binary LOB
		break;
	case SA_dtLongChar:
		dty = SQLT_LNG; // LONG
		break;
	case SA_dtCLob:
		dty = SQLT_CLOB; // Character LOB
		break;
	case SA_dtCursor:
		dty = SQLT_RSET; // result set type
		break;
	default:
		dty = 0;
		assert(false);
	}

	return dty;
}

/*virtual */
SADataType_t IoraCursor::CnvtNativeToStd(int dbtype, int /*dbsubtype*/, int /*dbsize*/,
	int prec, int scale) const
{
	SADataType_t eDataType;

	switch (dbtype)
	{
	case SQLT_CHR: // VARCHAR2	2000 (4000) bytes
		eDataType = SA_dtString;
		break;
	case SQLT_NUM: // NUMBER	21 bytes
		// if selecting constant or formula
		if (prec == 0) // prec unknown
			eDataType = SA_dtNumeric;
		else if (scale > 0)
			// Use numeric always
			eDataType = SA_dtNumeric;
		else // check for exact type
		{
			int ShiftedPrec = prec - scale; // not to deal with negative scale if it is
			if (ShiftedPrec < 5) // -9,999 : 9,999
				eDataType = SA_dtShort;
			else if (ShiftedPrec < 10) // -999,999,999 : 999,999,999
				eDataType = SA_dtLong;
			/*
			else if (ShiftedPrec <= 19)
				eDataType = SA_dtInt64;
				*/
			else
				eDataType = SA_dtNumeric;
		}
		break;
	case SQLT_INT: // pls_integer, binary_integer
		eDataType = SA_dtLong;
		break;
	case SQLT_UIN:
		eDataType = SA_dtULong;
		break;
	case SQLT_LNG: // LONG		2^31-1 bytes
		eDataType = SA_dtLongChar;
		break;
	case SQLT_RID: // ROWID	6 (10) bytes
		eDataType = SA_dtString;
		break;
	case SQLT_BIN: // RAW		255 bytes
		eDataType = SA_dtBytes;
		break;
	case SQLT_LBI: // LONG RAW	2^31-2 bytes
		eDataType = SA_dtLongBinary;
		break;
	case SQLT_AFC: // CHAR		255 (2000) bytes
		eDataType = SA_dtString;
		break;
	case SQLT_IBFLOAT: // BINARY_FLOAT
	case SQLT_IBDOUBLE: // BINARY_DOUBLE
		eDataType = SA_dtDouble;
		break;
	case SQLT_CUR: // CURSOR VARIABLE
		eDataType = SA_dtCursor;
		break;
	case SQLT_LAB: // MSLABEL	255 bytes
		eDataType = SA_dtString;
		break;
	case SQLT_BOL: // BOOLEAN
		eDataType = SA_dtBool;
		break;
	case SQLT_CLOB: // character lob
		eDataType = SA_dtCLob;
		break;
	case SQLT_BLOB: // binary lob
		eDataType = SA_dtBLob;
		break;
	case SQLT_BFILEE: // binary file lob
		eDataType = SA_dtBLob;
		break;
	case SQLT_CFILEE: // character file lob
		eDataType = SA_dtCLob;
		break;
	case SQLT_RSET: // result set type
		eDataType = SA_dtCursor;
		break;
	case SQLT_DAT: // DATE		7 bytes
	case SQLT_DATE:
	case SQLT_TIME:
	case SQLT_TIME_TZ:
	case SQLT_TIMESTAMP:
	case SQLT_TIMESTAMP_TZ:
	case SQLT_TIMESTAMP_LTZ:
		eDataType = SA_dtDateTime;
		break;
	case SQLT_INTERVAL_YM:
	case SQLT_INTERVAL_DS:
		eDataType = SA_dtString;
		break;
	default:
		//assert(false);
		eDataType = SA_dtUnknown;
		break;
	}

	return eDataType;
}


/*virtual */
void IoraCursor::DescribeFields(DescribeFields_cb_t fn)
{
	// get col count
	ub4 cFields;
	Check(
		DBAPI().OCIAttrGet(m_handles.getStmtForFetch(), OCI_HTYPE_STMT, &cFields,
			NULL, OCI_ATTR_PARAM_COUNT, m_handles.m_pOCIError),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);

#ifdef SA_UNICODE
	utext* sColNameWide = NULL;
#endif
	char* sColName = NULL;
	ub4 nColNameLen;
	ub2 dbsize;
	ub2 dbtype;
	sb2 prec;
	sb1 scale;
	ub1 isnull;

	for (ub4 iField = 1; iField <= cFields; ++iField)
	{
		OCIParam* pOCIParam = NULL;
		Check(
			DBAPI().OCIParamGet(m_handles.getStmtForFetch(), OCI_HTYPE_STMT,
				m_handles.m_pOCIError, (dvoid**)&pOCIParam, iField),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

#ifdef SA_UNICODE
		if (DBAPI().UseUCS2())
			Check(DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM,
				(dvoid**)&sColNameWide, &nColNameLen, OCI_ATTR_NAME, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
#endif
			Check(
				DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM,
					(dvoid**)&sColName, &nColNameLen, OCI_ATTR_NAME,
					m_handles.m_pOCIError), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &dbtype, NULL,
				OCI_ATTR_DATA_TYPE, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		ub4 char_semantics = 0;
		sword status = DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM,
			&char_semantics, NULL, OCI_ATTR_CHAR_USED,
			m_handles.m_pOCIError);
		if ((OCI_SUCCESS == status || OCI_SUCCESS_WITH_INFO == status)
			&& char_semantics > 0)
			Check(
				DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &dbsize,
					NULL, OCI_ATTR_CHAR_SIZE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
			Check(
				DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &dbsize,
					NULL, OCI_ATTR_DATA_SIZE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &prec, NULL,
				OCI_ATTR_PRECISION, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &scale, NULL,
				OCI_ATTR_SCALE, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &isnull, NULL,
				OCI_ATTR_IS_NULL, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		SADataType_t eFieldType;
		// ROWID currently is the only type that
		// we need to use dispsize instead dbsize
		if (dbtype == SQLT_RDD || // rowid descriptor
			dbtype == SQLT_INTERVAL_YM || // INTERVAL types
			dbtype == SQLT_INTERVAL_DS)
		{
			sb4 dispsize = 0;
			Check(
				DBAPI().OCIAttrGet(pOCIParam, OCI_DTYPE_PARAM, &dispsize,
					NULL, OCI_ATTR_DISP_SIZE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			eFieldType = SA_dtString;
			dbsize = (ub2)dispsize;
		}
		else
			eFieldType = CnvtNativeToStd(dbtype, 0, dbsize, prec, scale);

		SAString colName;
#ifdef SA_UNICODE
		if (DBAPI().UseUCS2())
			colName.SetUTF16Chars(sColNameWide, nColNameLen / sizeof(utext));
		else
#endif
			colName = SAString(sColName, nColNameLen);

		(m_pCommand->*fn)(colName, eFieldType, (int)dbtype, dbsize, prec,
			scale, isnull == 0, (int)cFields);

		DBAPI().OCIDescriptorFree(pOCIParam, OCI_DTYPE_PARAM);
	}
}

/*virtual */
long IoraCursor::GetRowsAffected()
{
	ub4 rows;

	Check(
		DBAPI().OCIAttrGet(m_handles.getStmtForFetch(), OCI_HTYPE_STMT, &rows,
			NULL, OCI_ATTR_ROW_COUNT, m_handles.m_pOCIError),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	return rows;
}

SAField* IoraCursor::WhichFieldIsPiecewise() const
{
	// because of a serious bug in 8i
	// with piecewise reading of LONG
	// we will not use it (piecewise reading of LONG)
	// will use callbacks instead
	return NULL;

	//	// field can be fetched piecewise if:
	//	// 1. it it Long*
	//	// 2. it is the last in select list (else we will block fields after this)
	//	// 3. there are no *Lob fields in select list (else we will block them until piecewise)
	//	// 4. other Long* are allowed because they will be read by callbacks (no blocking)
	//	if(FieldCount(2, SA_dtBLob, SA_dtCLob) == 0)
	//	{
	//		SAField &Field = m_pCommand->Field(m_pCommand->FieldCount());
	//
	//		switch(Field.FieldType())
	//		{
	//		case SA_dtLongBinary:
	//		case SA_dtLongChar:
	//			return &Field;
	//		default:
	//			break;
	//		}
	//	}
	//
	//	return NULL;
}

/*virtual */
void IoraCursor::SetFieldBuffer(
	int nCol, // 1-based
	void* pInd, size_t nIndSize, void* pSize, size_t/* nSizeSize*/,
	void* pValue, size_t nValueSize)
{
	assert(nIndSize == sizeof(sb2));
	if (nIndSize != sizeof(sb2))
		return;

	SAField& Field = m_pCommand->Field(nCol);

	ub4 i;
	ub2 dty;
	bool bLong = false;
	switch (Field.FieldType())
	{
	case SA_dtUnknown:
		throw SAException(SA_Library_Error, SA_Library_Error_UnknownColumnType, m_pCommand->CommandText(), -1, IDS_UNKNOWN_COLUMN_TYPE,
			(const SAChar*)Field.Name());
	case SA_dtShort:
		dty = SQLT_INT; // 16-bit signed INTEGER
		break;
	case SA_dtUShort:
		dty = SQLT_UIN; // 16-bit unsigned INTEGER
		break;
	case SA_dtLong:
		dty = SQLT_INT; // 32-bit signed INTEGER
		break;
	case SA_dtULong:
		dty = SQLT_UIN; // 32-bit unsigned INTEGER
		break;
	case SA_dtDouble:
		// For native binary double, OCI 10.1 and higher required
		// but sometime people try to connect to olde server with new client
		// then ORA-03115 occurs
		// dty = NULL != DBAPI().OCILobRead2 ? SQLT_BDOUBLE:SQLT_FLT;
		dty = SQLT_FLT;
		break;
	case SA_dtNumeric:
		dty = SQLT_VNU; // VARNUM
		break;
	case SA_dtDateTime:
		if (Connection().m_bUseTimeStamp
			&& nValueSize != sizeof(OraDATE_t))
		{
			ub4 dtype = OCI_DTYPE_TIMESTAMP;
			dty = SQLT_TIMESTAMP; // TIMESTAMP

			if (Field.FieldNativeType() == SQLT_TIME_TZ ||
				Field.FieldNativeType() == SQLT_TIMESTAMP_TZ ||
				Field.FieldNativeType() == SQLT_TIMESTAMP_LTZ)
			{
				dty = SQLT_TIMESTAMP_TZ;
				dtype = OCI_DTYPE_TIMESTAMP_TZ;
			}

			for (i = 0; i < m_cRowsToPrefetch; ++i)
			{
				Check(
					DBAPI().OCIDescriptorAlloc(
						getOCIEnv(),
						(dvoid**)((OCIDateTime**)pValue + i),
						dtype, 0, NULL),
					getOCIEnv(),
					OCI_HTYPE_ENV);
				*((ub2*)pSize + i) = (ub2)sizeof(OCIDateTime*);
			}
		}
		else
			dty = SQLT_DAT; // DATE
		break;
	case SA_dtBytes:
		dty = SQLT_BIN; // binary data(DTYBIN)
		break;
	case SA_dtString:
		dty = SQLT_CHR; // VARCHAR2
		break;
	case SA_dtLongBinary:
		dty = SQLT_LBI; // LONG RAW
		assert(nValueSize == sizeof(LongContext_t));
		bLong = true;
		break;
	case SA_dtLongChar:
		dty = SQLT_LNG; // LONG
		assert(nValueSize == sizeof(LongContext_t));
		bLong = true;
		break;
	case SA_dtBLob:
		if (Field.FieldNativeType() == SQLT_BFILE)
		{
			dty = SQLT_BFILE;
			for (i = 0; i < m_cRowsToPrefetch; ++i)
			{
				Check(
					DBAPI().OCIDescriptorAlloc(
						getOCIEnv(),
						(dvoid**)((OCILobLocator**)pValue + i),
						OCI_DTYPE_FILE, 0, NULL),
					getOCIEnv(),
					OCI_HTYPE_ENV);
			}
		}
		else
		{
			dty = SQLT_BLOB; // Binary LOB
			for (i = 0; i < m_cRowsToPrefetch; ++i)
			{
				Check(
					DBAPI().OCIDescriptorAlloc(
						getOCIEnv(),
						(dvoid**)((OCILobLocator**)pValue + i),
						OCI_DTYPE_LOB, 0, NULL),
					getOCIEnv(),
					OCI_HTYPE_ENV);
			}
		}
		break;
	case SA_dtCLob:
		dty = SQLT_CLOB; // Character LOB
		for (i = 0; i < m_cRowsToPrefetch; ++i)
		{
			Check(
				DBAPI().OCIDescriptorAlloc(
					getOCIEnv(),
					(dvoid**)((OCILobLocator**)pValue + i),
					OCI_DTYPE_LOB, 0, NULL),
				getOCIEnv(),
				OCI_HTYPE_ENV);
		}
		break;
	case SA_dtCursor:
		dty = SQLT_RSET; // result set type
		for (i = 0; i < m_cRowsToPrefetch; ++i)
		{
			Check(
				DBAPI().OCIHandleAlloc(
					getOCIEnv(),
					(dvoid**)((OCIStmt**)pValue + i), OCI_HTYPE_STMT,
					0, NULL),
				getOCIEnv(),
				OCI_HTYPE_ENV);
		}
		break;
	default:
		dty = 0;
		assert(false);
		// unknown type
	}

	OCIDefine* pOCIDefine = NULL;
	if (bLong)
	{
		Check(
			DBAPI().OCIDefineByPos(m_handles.getStmtForFetch(), &pOCIDefine,
				m_handles.m_pOCIError, nCol, NULL, SB4MAXVAL, dty, pInd,
				(ub2*)pSize, NULL, OCI_DYNAMIC_FETCH),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		for (i = 0; i < m_cRowsToPrefetch; ++i)
		{
			LongContext_t* pLongContext = ((LongContext_t*)pValue) + i;
			pLongContext->pReader = &Field;
			pLongContext->pWriter = 0;
			pLongContext->pInd = ((sb2*)pInd) + i;
			pLongContext->eState = LongContextCallback;
			if (getOptionValue(SACMD_OPTION_LONG_PREFETCH_CACHE, false))
			{
				pLongContext->pReaderCache = new SAValueRead(Field);
				pLongContext->pReaderCache->m_nReaderWantedPieceSize =
					getOptionValue(SACMD_OPTION_LONG_PREFETCH_CACHE_PIECE_SIZE, 2000);
			}
			else
			{
				pLongContext->pReaderCache = NULL;
			}
		}

		/* Callbacks is used always!
		
		// check if this long should be piecewised
		if (WhichFieldIsPiecewise() == &Field)
			pLongContext->eState = LongContextPiecewiseDefine;
		else // if not then callbacks
		*/
		{
			Check(
				DBAPI().OCIDefineDynamic(pOCIDefine,
					m_handles.m_pOCIError, (dvoid*)pValue,
					&LongDefine), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);
			// pLongContext->eState = LongContextCallback;
		}
	}
	else
	{
		Check(
			DBAPI().OCIDefineByPos(m_handles.getStmtForFetch(), &pOCIDefine,
				m_handles.m_pOCIError, nCol, pValue, (sb4)nValueSize,
				dty, pInd, (ub2*)pSize, NULL, OCI_DEFAULT),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	}

	assert(pOCIDefine);

	// if there are known options for this parameter, set them
	SAString sOCI_ATTR_CHARSET_FORM = Field.Option(_TSA("OCI_ATTR_CHARSET_FORM"));
#ifdef SA_UNICODE
	if (!sOCI_ATTR_CHARSET_FORM.IsEmpty() && DBAPI().UseUCS2())
	{
		sOCI_ATTR_CHARSET_FORM = SAString(_TSA("SQLCS_NCHAR"));
	}
#endif		
	SetCharSetOptions(sOCI_ATTR_CHARSET_FORM,
		Field.Option(_TSA("OCI_ATTR_CHARSET_ID")), pOCIDefine,
		OCI_HTYPE_DEFINE);


	if (SA_dtBLob == Field.FieldType() || SA_dtCLob == Field.FieldType())
	{
		ub4 prefetch_size = Field.getOptionValue(_TSA("OCI_ATTR_LOBPREFETCH_SIZE"), 0);
		if (0 != prefetch_size)
		{
			Check(DBAPI().OCIAttrSet(pOCIDefine, OCI_HTYPE_DEFINE,
				(dvoid*)&prefetch_size, (ub4)0, OCI_ATTR_LOBPREFETCH_SIZE,
				m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		}

		/* Set prefetch length attribute */
		boolean prefetch_length = Field.getOptionValue(_TSA("OCI_ATTR_LOBPREFETCH_LENGTH"), 0);
		if (0 != prefetch_length)
		{
			Check(DBAPI().OCIAttrSet(pOCIDefine, OCI_HTYPE_DEFINE,
				(dvoid*)&prefetch_length, (ub4)0, OCI_ATTR_LOBPREFETCH_LENGTH,
				m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		}
	}
}

/*virtual */
void IoraCursor::SetSelectBuffers()
{
	SAString sOption = m_pCommand->Option(SACMD_PREFETCH_ROWS);
	if (!sOption.IsEmpty())
	{
		int cLongs = getOptionValue(SACMD_OPTION_LONG_PREFETCH_CACHE, false) ?
			FieldCount(1, SA_dtCursor) : FieldCount(3, SA_dtLongBinary, SA_dtLongChar, SA_dtCursor);
		if (cLongs) // do not use bulk fetch if there are long columns or refcursor
			m_cRowsToPrefetch = 1;
		else
		{
			m_cRowsToPrefetch = sa_tstoi(sOption);
			if (!m_cRowsToPrefetch)
				m_cRowsToPrefetch = 1;
		}
	}
	else
		m_cRowsToPrefetch = 1;

	m_cRowsObtained = 0;
	m_cRowCurrent = 0;
	m_bOCI_NO_DATA = false;

	// use default helpers
	AllocSelectBuffer(sizeof(sb2), sizeof(ub2), m_cRowsToPrefetch);
}

void IoraCursor::CheckPiecewiseNull()
{
	// because of serious bug in 8i
	// with piecewise reading of LONG
	// we will not use it (piecewise reading of LONG)
	// will use callbacks instead
	// so this function will never be called
	assert(false);

	SAField* pField = WhichFieldIsPiecewise();
	assert(pField);
	void* pValue;
	size_t nFieldBufSize;
	GetFieldBuffer(pField->Pos(), pValue, nFieldBufSize);
	assert(nFieldBufSize == sizeof(LongContext_t));
	LongContext_t* pLongContext = (LongContext_t*)pValue;

	// to check if piecewise fetched column is null (or not)
	// we have to read at least one byte from piecewise stream
	OCIDefine* pOCIDefine;
	ub4 type;
	ub1 in_out;
	ub4 iter, idx;
	ub1 piece;

	sword rc;
	Check(
		DBAPI().OCIStmtGetPieceInfo(m_handles.getStmtForFetch(),
			m_handles.m_pOCIError, (dvoid**)&pOCIDefine, &type,
			&in_out, &iter, &idx, &piece), m_handles.m_pOCIError,
		OCI_HTYPE_ERROR);
	pLongContext->Len = (ub4)sizeof(m_PiecewiseNullCheckPreFetch);
	Check(
		DBAPI().OCIStmtSetPieceInfo(pOCIDefine, type,
			m_handles.m_pOCIError, &m_PiecewiseNullCheckPreFetch[0],
			&pLongContext->Len, piece, pLongContext->pInd, NULL),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	rc = DBAPI().OCIStmtFetch(m_handles.getStmtForFetch(), m_handles.m_pOCIError, 1,
		OCI_FETCH_NEXT, OCI_DEFAULT);

	if (rc != OCI_NEED_DATA)
	{
		Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		// cloumn was null or whole Long* was read
		m_bPiecewiseFetchPending = false;
	}

	// set null indicator manually
	// because Oracle set it only if null or whole read
	*(sb2*)pLongContext->pInd = (sb2)(pLongContext->Len ? 0 : -1);

	// if column was not null then fetched piece is saved
	// in m_PiecewiseNullCheckPreFetch, it's len in pLongContext->Len
	// and we will use it when actual read request happen
}

/*virtual */
void IoraCursor::ConvertString(SAString& String, const void* pData,
	size_t nRealSize)
{
#ifdef SA_UNICODE
	// nRealSize is in bytes but we need in characters,
	// so nRealSize should be a multiply of character size
	if (DBAPI().UseUCS2())
	{
		assert(nRealSize % sizeof(utext) == 0);
		String.SetUTF16Chars(pData, nRealSize / sizeof(utext));
	}
	else
#endif
		ISACursor::ConvertString(String, pData, nRealSize);
}

/*virtual */
bool IoraCursor::FetchNext()
{
	if (m_cRowsToPrefetch != 1)
		return FetchNextArray();

	if (m_bPiecewiseFetchPending)
		DiscardPiecewiseFetch();

	sword rc = DBAPI().OCIStmtFetch(m_handles.getStmtForFetch(),
		m_handles.m_pOCIError, 1, OCI_FETCH_NEXT, OCI_DEFAULT);
	if (rc != OCI_NO_DATA)
	{
		if (rc != OCI_NEED_DATA)
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
		{
			m_bPiecewiseFetchPending = true;
			CheckPiecewiseNull();
		}

		// use default helpers
		ConvertSelectBufferToFields(0);
		return true;
	}
	else if (!isSetScrollable())
	{
		if (NULL != DBAPI().OCIStmtGetNextResult && m_handles.m_pOCIStmtImplRes != NULL)
		{
			m_handles.m_pOCIStmtImplRes = NULL;
		}
		else
		{
			m_bResultSetCanBe = false;
		}
	}

	return false;
}

/*virtual */
bool IoraCursor::FetchPrior()
{
	if (NULL == DBAPI().OCIStmtFetch2)
		return false;

	if (m_bPiecewiseFetchPending)
		DiscardPiecewiseFetch();

	sword rc = DBAPI().OCIStmtFetch2(m_handles.getStmtForFetch(),
		m_handles.m_pOCIError, 1, OCI_FETCH_PRIOR, (sb4)0, OCI_DEFAULT);

	if (rc != OCI_NO_DATA)
	{
		if (rc != OCI_NEED_DATA)
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
		{
			m_bPiecewiseFetchPending = true;
			CheckPiecewiseNull();
		}

		// use default helpers
		ConvertSelectBufferToFields(0);
		return true;
	}

	return false;
}

/*virtual */
bool IoraCursor::FetchFirst()
{
	if (NULL == DBAPI().OCIStmtFetch2)
		return false;

	if (m_bPiecewiseFetchPending)
		DiscardPiecewiseFetch();

	sword rc = DBAPI().OCIStmtFetch2(m_handles.getStmtForFetch(),
		m_handles.m_pOCIError, 1, OCI_FETCH_FIRST, (sb4)0, OCI_DEFAULT);

	if (rc != OCI_NO_DATA)
	{
		if (rc != OCI_NEED_DATA)
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
		{
			m_bPiecewiseFetchPending = true;
			CheckPiecewiseNull();
		}

		// use default helpers
		ConvertSelectBufferToFields(0);
		return true;
	}

	return false;
}

/*virtual */
bool IoraCursor::FetchLast()
{
	if (NULL == DBAPI().OCIStmtFetch2)
		return false;

	if (m_bPiecewiseFetchPending)
		DiscardPiecewiseFetch();

	sword rc = DBAPI().OCIStmtFetch2(m_handles.getStmtForFetch(),
		m_handles.m_pOCIError, 1, OCI_FETCH_LAST, (sb4)0, OCI_DEFAULT);

	if (rc != OCI_NO_DATA)
	{
		if (rc != OCI_NEED_DATA)
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
		{
			m_bPiecewiseFetchPending = true;
			CheckPiecewiseNull();
		}

		// use default helpers
		ConvertSelectBufferToFields(0);
		return true;
	}

	return false;
}

bool IoraCursor::FetchPos(int offset, bool Relative/* = false*/)
{
	if (NULL == DBAPI().OCIStmtFetch2)
		return false;

	if (m_bPiecewiseFetchPending)
		DiscardPiecewiseFetch();

	sword rc = DBAPI().OCIStmtFetch2(m_handles.getStmtForFetch(), m_handles.m_pOCIError, 1,
		Relative ? OCI_FETCH_RELATIVE : OCI_FETCH_ABSOLUTE, (sb4)offset, OCI_DEFAULT);

	if (rc != OCI_NO_DATA)
	{
		if (rc != OCI_NEED_DATA)
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		else
		{
			m_bPiecewiseFetchPending = true;
			CheckPiecewiseNull();
		}

		// use default helpers
		ConvertSelectBufferToFields(0);
		return true;
	}

	return false;
}

bool IoraCursor::FetchNextArray()
{
	assert(!m_bPiecewiseFetchPending);

	if (m_cRowCurrent == m_cRowsObtained)
	{
		if (!m_bOCI_NO_DATA)
		{
			long cRowsFetched = GetRowsAffected();
			sword rc = DBAPI().OCIStmtFetch(m_handles.getStmtForFetch(),
				m_handles.m_pOCIError, m_cRowsToPrefetch, OCI_FETCH_NEXT,
				OCI_DEFAULT);
			m_cRowsObtained = (ub4)(GetRowsAffected() - cRowsFetched);

			if (rc != OCI_NO_DATA)
			{
				assert(rc != OCI_NEED_DATA);
				Check(rc, m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
			}
			else
				m_bOCI_NO_DATA = true;
		}
		else
			m_cRowsObtained = 0;

		m_cRowCurrent = 0;
	}

	if (m_cRowsObtained)
	{
		// ensure that m_cRowCurrent is incremented before the conversion
		// to be compatible with manual LOB retrieving
		++m_cRowCurrent;

		// use default helpers
		ConvertSelectBufferToFields(m_cRowCurrent - 1);
		return true;
	}
	else if (!isSetScrollable())
	{
		if (NULL != DBAPI().OCIStmtGetNextResult && m_handles.m_pOCIStmtImplRes != NULL)
		{
			m_handles.m_pOCIStmtImplRes = NULL;
		}
		else
		{
			m_bResultSetCanBe = false;
		}
	}

	return false;
}

void IoraCursor::DiscardPiecewiseFetch()
{
	OCIDefine* pOCIDefine;
	ub4 type;
	ub1 in_out;
	ub4 iter, idx;
	ub1 piece;
	sb2 ind;
	char buf[0xFFFF];
	ub4 alen = sizeof(buf);

	sword rc;
	do
	{
		Check(
			DBAPI().OCIStmtGetPieceInfo(m_handles.getStmtForFetch(),
				m_handles.m_pOCIError, (dvoid**)&pOCIDefine, &type,
				&in_out, &iter, &idx, &piece), m_handles.m_pOCIError,
			OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIStmtSetPieceInfo(pOCIDefine, type,
				m_handles.m_pOCIError, buf, &alen, piece, &ind, NULL),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		rc = DBAPI().OCIStmtFetch(m_handles.getStmtForFetch(), m_handles.m_pOCIError,
			1, OCI_FETCH_NEXT, OCI_DEFAULT);
	} while (rc == OCI_NEED_DATA);
	Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	m_bPiecewiseFetchPending = false;
}

void IoraCursor::ReadLong(ValueType_t
#if defined(SA_UNICODE) && ! defined(SQLAPI_WINDOWS)
	eValueType
#endif
	, SAValueRead& vr,
	LongContext_t* pLongContext, saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize, void* pAddlData)
{
	SADummyConverter DummyConverter;
	ISADataConverter* pIConverter = &DummyConverter;
#if defined(SA_UNICODE) && ! defined(SQLAPI_WINDOWS)
	SAUTF16UnicodeConverter Utf2UnicodeConverter;
	if (DBAPI().UseUCS2() && (eValueType == ISA_FieldValue ?
		((SAField&)vr).FieldNativeType() : ((SAParam&)vr).ParamNativeType()) == SQLT_LNG)
		pIConverter = &Utf2UnicodeConverter;
#endif

	if (pLongContext->eState & LongContextPiecewise)
	{
		assert(pLongContext->pReader == WhichFieldIsPiecewise());

		size_t nBlobSize = 0l; // no way to determine size before fetch

		unsigned char* pBuf;
		size_t nPortionSize = pLongContext->pReader->PrepareReader(nBlobSize,
			SB4MAXVAL, pBuf, fnReader, nReaderWantedPieceSize, pAddlData);

		SAPieceType_t ePieceType = SA_FirstPiece;
		// for SQLAPI Callback prefetching should be transparent
		// so, first use prefetched (when checking for null) data
		// and send it as if it was just fetched from Oracle
		size_t nPrefetchedSent = 0l;
		while (pLongContext->Len - nPrefetchedSent >= nPortionSize)
		{
			memcpy(pBuf, m_PiecewiseNullCheckPreFetch + nPrefetchedSent,
				nPortionSize);
			nPrefetchedSent += nPortionSize;

			if (!m_bPiecewiseFetchPending) // all data was fetched during prefetch
			{
				if (pLongContext->Len == nPrefetchedSent)
				{
					if (ePieceType == SA_NextPiece)
						ePieceType = SA_LastPiece;
					else // the whole Long was read in one piece
					{
						assert(ePieceType == SA_FirstPiece);
						ePieceType = SA_OnePiece;
					}
				}
			}
			pLongContext->pReader->InvokeReader(ePieceType, pBuf, nPortionSize);

			if (ePieceType == SA_FirstPiece)
				ePieceType = SA_NextPiece;
		}

		// then if needed fetch all remaining data
		if (m_bPiecewiseFetchPending)
		{
			sword rc;
			do
			{
				OCIDefine* pOCIDefine;
				ub4 type;
				ub1 in_out;
				ub4 iter, idx;
				ub1 piece;
				ub4 alen = (ub4)nPortionSize;

				// a tail from prefetching buffer remains?
				size_t nPrefetchedTail = pLongContext->Len - nPrefetchedSent;
				assert(nPrefetchedTail < nPortionSize);
				if (nPrefetchedTail)
				{
					memcpy(pBuf, m_PiecewiseNullCheckPreFetch + nPrefetchedSent,
						nPrefetchedTail);
					nPrefetchedSent += nPrefetchedTail;
					// we will ask Oracle to read less during this piece
					alen -= (ub4)nPrefetchedTail;
				}assert(pLongContext->Len == nPrefetchedSent);

				Check(
					DBAPI().OCIStmtGetPieceInfo(m_handles.getStmtForFetch(),
						m_handles.m_pOCIError, (dvoid**)&pOCIDefine,
						&type, &in_out, &iter, &idx, &piece),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				Check(
					DBAPI().OCIStmtSetPieceInfo(pOCIDefine, type,
						m_handles.m_pOCIError, pBuf + nPrefetchedTail,
						&alen, piece, pLongContext->pInd, NULL),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);

				rc = DBAPI().OCIStmtFetch(m_handles.getStmtForFetch(),
					m_handles.m_pOCIError, 1, OCI_FETCH_NEXT, OCI_DEFAULT);

				if (rc != OCI_NEED_DATA)
				{
					if (ePieceType == SA_NextPiece)
						ePieceType = SA_LastPiece;
					else // the whole Long was read in one piece
					{
						assert(ePieceType == SA_FirstPiece);
						ePieceType = SA_OnePiece;
					}
				}
				pLongContext->pReader->InvokeReader(ePieceType, pBuf,
					nPrefetchedTail + alen);

				if (ePieceType == SA_FirstPiece)
					ePieceType = SA_NextPiece;
			} while (rc == OCI_NEED_DATA);
			Check(rc, m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			m_bPiecewiseFetchPending = false;
		}
	}
	else
	{
		assert(pLongContext->eState == LongContextCallback);

		// we always read long data into internal buffer!
		// after long fields callbacks last Piece is read but not
		// processed, do it now
		SAPieceType_t ePieceType = SA_LastPiece;
		if (NULL != pLongContext->pReaderCache)
		{
			pLongContext->pReaderCache->InvokeReader(ePieceType, pLongContext->pBuf, pLongContext->Len);
		}
		else
		{
			vr.InvokeReader(ePieceType, pLongContext->pBuf, pLongContext->Len);
		}

		// send data from internal buffer to user callback
		// Convert the data when it's necessary
		SAString sLong = NULL == pLongContext->pReaderCache ?
			*pLongContext->pReader->m_pString : *pLongContext->pReaderCache->m_pString;
		size_t nLongSize = sLong.GetBinaryLength();
		const char* data = (const char*)sLong.GetBinaryBuffer(nLongSize);

		unsigned char* pBuf;
		size_t nPortionSize = vr.PrepareReader(0, SB4MAXVAL, pBuf, fnReader,
			nReaderWantedPieceSize, pAddlData);

		size_t nTotal = 0l;
		ePieceType = SA_FirstPiece;
		do
		{
			size_t nLen = nPortionSize;
			if (nLongSize - nTotal < nLen)
				nLen = nLongSize - nTotal;

			memcpy(pBuf, data + nTotal, nLen);
			nTotal += nLen;

			if (nTotal == nLongSize)
			{
				if (ePieceType == SA_NextPiece)
					ePieceType = SA_LastPiece;
				else // the whole Long was read in one piece
				{
					assert(ePieceType == SA_FirstPiece);
					ePieceType = SA_OnePiece;
				}
			}

			pIConverter->PutStream(pBuf, nLen, ePieceType);
			size_t nCnvtSize;
			SAPieceType_t eCnvtPieceType;
			while (pIConverter->GetStream(pBuf, nLen, nCnvtSize, eCnvtPieceType))
				vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);

			if (ePieceType == SA_FirstPiece)
				ePieceType = SA_NextPiece;
		} while (nTotal < nLongSize);

		sLong.ReleaseBinaryBuffer(nLongSize);
	}
}

void IoraCursor::ReadLob(ValueType_t eValueType, SAValueRead& vr,
	OCILobLocator* pOCILobLocator, saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize, void* pAddlData)
{
	bool bFileLobOpen = false;
	if (eValueType == ISA_FieldValue)
	{
		if (((SAField&)vr).FieldNativeType() == SQLT_BFILE)
		{
			Check(
				DBAPI().OCILobFileOpen(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCILobLocator,
					OCI_FILE_READONLY), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);

			bFileLobOpen = true;
		}
	}

	ub4 len;
	size_t nExpectedLobSize = 0l;
	sword status = DBAPI().OCILobGetLength(Connection().m_handles.m_pOCISvcCtx,
		m_handles.m_pOCIError, pOCILobLocator, &len);
	if (OCI_SUCCESS == status || OCI_SUCCESS_WITH_INFO == status)
		nExpectedLobSize = len;

	SADummyConverter DummyConverter;
	ISADataConverter* pIConverter = &DummyConverter;
	bool clob = (eValueType == ISA_FieldValue ?
		((SAField&)vr).FieldNativeType() : ((SAParam&)vr).ParamNativeType()) == SQLT_CLOB;
#ifdef SA_UNICODE
	bool bUnicode = DBAPI().UseUCS2() && clob;
#ifndef SQLAPI_WINDOWS
	SAUTF16UnicodeConverter Utf2UnicodeConverter;
	if (bUnicode)
		pIConverter = &Utf2UnicodeConverter;
#endif
#endif

	if (clob)
	{
#ifdef SA_UNICODE
		if (bUnicode)
			nExpectedLobSize *= sizeof(SAChar);
		else
#endif
			nExpectedLobSize *= Connection().mb_cur_max();
	}

	unsigned char* pBuf;
	size_t nPortionSize = vr.PrepareReader(nExpectedLobSize, UB4MAXVAL, pBuf, fnReader,
		nReaderWantedPieceSize, pAddlData);

	try
	{
		size_t nCnvtPieceSize = nPortionSize;
		SAPieceType_t ePieceType = SA_FirstPiece;
		ub4 amt, nBlobSize = 0;
		sb4 offset = 0;
		ub1 csfrm;
		Check(
			DBAPI().OCILobCharSetForm(
				getOCIEnv(),
				m_handles.m_pOCIError, pOCILobLocator, &csfrm),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		if (0 == csfrm)
			csfrm = SQLCS_IMPLICIT;

		do
		{
			amt = (ub4)(
#ifdef SA_UNICODE
				bUnicode ? (nPortionSize / sizeof(utext)) :
#endif
				nPortionSize);
			status =
				DBAPI().OCILobRead(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCILobLocator, &amt,
					offset + 1, pBuf, (ub4)nPortionSize, NULL, NULL,
					(ub2)(
#ifdef SA_UNICODE
						bUnicode ? OCI_UCS2ID :
#endif
						0), csfrm);

			if (OCI_NEED_DATA == status)
			{
				// unexpected end of data? no - buffer is too small
				// because we have varying-width client-side character set
				nBlobSize = (ub4)(offset + amt + nPortionSize);
			}
			else
			{
				// OCILobRead return 0 even if not all is read.
				// So we will check the amt value - when it's 0 the lob is read.

				Check(status, m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);

				if (amt < (
#ifdef SA_UNICODE
					bUnicode ? (nPortionSize / sizeof(utext)) :
#endif
					nPortionSize))
				{
					if (SA_NextPiece == ePieceType)
						ePieceType = SA_LastPiece;
					else // the whole Long was read in one piece
					{
						assert(ePieceType == SA_FirstPiece);
						ePieceType = SA_OnePiece;
					}
				}

				nBlobSize = offset + amt;
			}

			offset += amt;
			assert((ub4)offset <= nBlobSize);

			if (amt > 0)
			{
				pIConverter->PutStream(pBuf,
#ifdef SA_UNICODE
					bUnicode ? (amt * sizeof(utext)) :
#endif
					(size_t)amt, ePieceType);

				size_t nCnvtSize;
				SAPieceType_t eCnvtPieceType;
				while (pIConverter->GetStream(pBuf, nCnvtPieceSize, nCnvtSize,
					eCnvtPieceType))
					vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);

				if (SA_FirstPiece == ePieceType)
					ePieceType = SA_NextPiece;
			}
			else
				break;
		} while ((ub4)offset < (nBlobSize + amt) && ePieceType == SA_NextPiece);
	}
	catch (SAException&)
	{
		// try to clean up
		if (bFileLobOpen)
			DBAPI().OCILobFileClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator);
		throw;
	}

	if (bFileLobOpen)
		Check(
			DBAPI().OCILobFileClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
}

void IoraCursor::ReadLob2(ValueType_t eValueType, SAValueRead& vr,
	OCILobLocator* pOCILobLocator, saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize, void* pAddlData)
{
	bool bFileLobOpen = false;

	if (eValueType == ISA_FieldValue)
	{
		if (((SAField&)vr).FieldNativeType() == SQLT_BFILE)
		{
			Check(
				DBAPI().OCILobFileOpen(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCILobLocator,
					OCI_FILE_READONLY), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);

			bFileLobOpen = true;
		}
	}

	oraub8 len;
	size_t nExpectedLobSize = 0;
	sword status = DBAPI().OCILobGetLength2(Connection().m_handles.m_pOCISvcCtx,
		m_handles.m_pOCIError, pOCILobLocator, &len);
	if (OCI_SUCCESS == status || OCI_SUCCESS_WITH_INFO == status)
		nExpectedLobSize = size_t(len);

	SADummyConverter DummyConverter;
	ISADataConverter* pIConverter = &DummyConverter;
	bool clob = (eValueType == ISA_FieldValue ?
		((SAField&)vr).FieldNativeType() : ((SAParam&)vr).ParamNativeType()) == SQLT_CLOB;
#ifdef SA_UNICODE
	bool bUnicode = DBAPI().UseUCS2() && clob;
#ifndef SQLAPI_WINDOWS
	SAUTF16UnicodeConverter Utf2UnicodeConverter;
	if (bUnicode)
		pIConverter = &Utf2UnicodeConverter;
#endif
#endif

	if (clob)
	{
#ifdef SA_UNICODE
		if (bUnicode)
			nExpectedLobSize *= sizeof(SAChar);
		else
#endif
			nExpectedLobSize *= Connection().mb_cur_max();
	}

	unsigned char* pBuf;
	size_t nPortionSize = vr.PrepareReader(nExpectedLobSize, UB4MAXVAL, pBuf, fnReader,
		nReaderWantedPieceSize, pAddlData);

	try
	{
		size_t nCnvtPieceSize = nPortionSize;
		SAPieceType_t ePieceType = SA_FirstPiece;
		oraub8 amt = 0l;
		sb4 offset = 1;
		ub1 csfrm;
		ub1 piece = OCI_FIRST_PIECE;

		Check(
			DBAPI().OCILobCharSetForm(
				getOCIEnv(),
				m_handles.m_pOCIError, pOCILobLocator, &csfrm),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		if (0 == csfrm)
			csfrm = SQLCS_IMPLICIT;

		do
		{
			status =
				DBAPI().OCILobRead2(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, pOCILobLocator, &amt, NULL,
					offset, pBuf, nPortionSize, piece, NULL, NULL,
					(ub2)(
#ifdef SA_UNICODE
						bUnicode ? OCI_UCS2ID :
#endif
						0), csfrm);

			// check the 'status' and change ePieceType
			if (OCI_NEED_DATA != status)
			{
				Check(status, m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);

				if (SA_NextPiece == ePieceType)
					ePieceType = SA_LastPiece;
				else // the whole Long was read in one piece
				{
					assert(ePieceType == SA_FirstPiece);
					ePieceType = SA_OnePiece;
				}
			}

			pIConverter->PutStream(pBuf, (size_t)amt, ePieceType);
			size_t nCnvtSize;
			SAPieceType_t eCnvtPieceType;
			while (pIConverter->GetStream(pBuf, nCnvtPieceSize, nCnvtSize,
				eCnvtPieceType))
				vr.InvokeReader(eCnvtPieceType, pBuf, nCnvtSize);

			if (SA_FirstPiece == ePieceType)
				ePieceType = SA_NextPiece;

			if (OCI_FIRST_PIECE == piece)
				piece = OCI_NEXT_PIECE;
		} while (OCI_NEED_DATA == status);
	}
	catch (SAException&)
	{
		// try to clean up
		if (bFileLobOpen)
			DBAPI().OCILobFileClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator);
		// Doesn't work!
		/*
		else
			DBAPI().OCILobClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator);
				*/
		throw;
	}

	if (bFileLobOpen)
		Check(
			DBAPI().OCILobFileClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	// Doesn't work!
	/*
	else
		Check(
			DBAPI().OCILobClose(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			*/

}

void IoraCursor::FreeLobIfTemporary(OCILobLocator* pOCILobLocator)
{
	if (NULL == DBAPI().OCILobIsTemporary)
		return;

	boolean is_temporary = 0;
	Check(
		DBAPI().OCILobIsTemporary(
			getOCIEnv(),
			m_handles.m_pOCIError, pOCILobLocator, &is_temporary),
		m_handles.m_pOCIError, OCI_HTYPE_ERROR);

	if (is_temporary)
		Check(
			DBAPI().OCILobFreeTemporary(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, pOCILobLocator),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
}

/*virtual */
void IoraCursor::ReadLongOrLOB(ValueType_t eValueType, SAValueRead& vr,
	void* pValue, size_t nBufSize, saLongOrLobReader_t fnReader,
	size_t nReaderWantedPieceSize, void* pAddlData)
{
	ub4 LocatorPosInArray = 0;
	bool freeLobHandle = false;

	SADataType_t eDataType;
	switch (eValueType)
	{
	case ISA_FieldValue:
		eDataType = ((SAField&)vr).FieldType();
		if (m_cRowsToPrefetch != 1) // array mode is being used
			LocatorPosInArray = m_cRowCurrent - 1;
		break;
	default:
		assert(eValueType == ISA_ParamValue);
		eDataType = ((SAParam&)vr).ParamType();
		freeLobHandle = ((SAParam&)vr).ParamDirType() == SA_ParamOutput;
	}
	switch (eDataType)
	{
	case SA_dtLongBinary:
	case SA_dtLongChar:
		assert(nBufSize == sizeof(LongContext_t));
		if (nBufSize != sizeof(LongContext_t))
			return;
		ReadLong(eValueType, vr, ((LongContext_t*)pValue + LocatorPosInArray), fnReader,
			nReaderWantedPieceSize, pAddlData);
		break;
	case SA_dtBLob:
	case SA_dtCLob:
	{
		if (nBufSize == sizeof(OCILobLocator*) || nBufSize == sizeof(BlobReturningContext_t))
		{
			OCILobLocator* pOCILobLocator = *((OCILobLocator**)pValue
				+ LocatorPosInArray);
			if (NULL != DBAPI().OCILobRead2)
				ReadLob2(eValueType, vr, pOCILobLocator, fnReader,
					nReaderWantedPieceSize, pAddlData);
			else
				ReadLob(eValueType, vr, pOCILobLocator, fnReader,
					nReaderWantedPieceSize, pAddlData);
			FreeLobIfTemporary(pOCILobLocator);
			if (freeLobHandle)
				DBAPI().OCIDescriptorFree(pOCILobLocator, OCI_DTYPE_LOB);
		}
		else
		{
			assert(false);
		}
	}
	break;
	default:
		assert(false);
	}
}

/*static */
sb4 IoraCursor::LongDefine(dvoid* octxp, OCIDefine* /*defnp*/, ub4 iter,
	dvoid** bufpp, ub4** alenpp, ub1* piecep, dvoid** indpp,
	ub2** /*rcodep*/)
{
	return LongDefineOrOutBind(octxp, iter, bufpp, alenpp, piecep, indpp);
}

/*static */
sb4 IoraCursor::LongDefineOrOutBind(dvoid* octxp, ub4 iter, dvoid** bufpp, ub4** alenpp,
	ub1* piecep, dvoid** indpp)
{
	LongContext_t* pLongContext = ((LongContext_t*)octxp) + iter;
	SAValueRead* vr = NULL == pLongContext->pReaderCache ? pLongContext->pReader : pLongContext->pReaderCache;

	if (*piecep == OCI_ONE_PIECE || *piecep == OCI_FIRST_PIECE)
	{
		*piecep = OCI_FIRST_PIECE;
		size_t nBlobSize = 0l; // no way to determine size before fetch

		// always read callback Longs into internal buffer
		// we will execute real Reader later after Execute() or FetchNext() has completed
		size_t nPortionSize = vr->PrepareReader(nBlobSize, UB4MAXVAL,
			pLongContext->pBuf, NULL, vr->m_nReaderWantedPieceSize, NULL);

		*bufpp = pLongContext->pBuf;
		*alenpp = &pLongContext->Len;
		**alenpp = (ub4)nPortionSize;
		*indpp = pLongContext->pInd;
	}
	else
	{
		assert(*piecep == OCI_NEXT_PIECE);

		SAPieceType_t ePieceType = SA_NextPiece;
		vr->InvokeReader(ePieceType, pLongContext->pBuf,
			pLongContext->Len);

		*bufpp = pLongContext->pBuf;
		*alenpp = &pLongContext->Len;
		*indpp = pLongContext->pInd;
	}

	return OCI_CONTINUE;
}

/*virtual */
void IoraCursor::DescribeParamSP()
{
	enum
	{
		NameUnknown, NamePkg, NamePkgDescribed, NameMethod, NameProc, NameFunc
	} eNameType = NameUnknown;

	SAString sName = m_pCommand->CommandText();

	OCIDescribe* pDescr = NULL;
	Check(
		DBAPI().OCIHandleAlloc(
			getOCIEnv(),
			(dvoid**)&pDescr, OCI_HTYPE_DESCRIBE, 0, NULL),
		getOCIEnv(),
		OCI_HTYPE_ENV);

	try
	{
		sword status;
		ub4 nDescNameLen;
		dvoid* szDescName;
		OCIParam* parmh = NULL;

		// try to search public synonyms
		long one = 1;
		status = DBAPI().OCIAttrSet(pDescr, OCI_HTYPE_DESCRIBE,
			(dvoid*)&one, (ub4)4, OCI_ATTR_DESC_PUBLIC,
			m_handles.m_pOCIError);
		Check(status, m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		SAString sPkg, sMethod, sName1, sName2;
		// if name is in the form of
		// a) ddd - it is global method ddd
		// b) aaa.bbb.ccc - it is a package aaa.bbb with method ccc
		// c) eee.fff than it can be a package eee or user(schema) eee
		size_t pos1 = sName.Find('.');
		size_t pos2;
		if (SIZE_MAX == pos1) // a)
		{
			eNameType = NameMethod;
			sMethod = sName;
		}
		else
		{
			pos2 = sName.Find('.', pos1 + 1);
			if (SIZE_MAX == pos2) // c)
			{
				sName1 = sName.Left(pos1);
				sName2 = sName.Mid(pos1 + 1);
			}
			else // b)
			{
				eNameType = NamePkg;
				sPkg = sName.Left(pos2);
				sMethod = sName.Mid(pos2 + 1);
			}
		}

		if (eNameType == NameUnknown)
		{
			// check package.method
#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
				szDescName = (dvoid*)sName1.GetUTF16Chars(),
				nDescNameLen = (ub4)sName1.GetUTF16CharsLength() * sizeof(utext);
			else
#endif
				szDescName = (dvoid*)sName1.GetMultiByteChars(), nDescNameLen =
				(ub4)sName1.GetLength();

			status =
				DBAPI().OCIDescribeAny(
					Connection().m_handles.m_pOCISvcCtx,
					m_handles.m_pOCIError, szDescName, nDescNameLen,
					OCI_OTYPE_NAME, OCI_DEFAULT, OCI_PTYPE_PKG, pDescr);

			try
			{
				Check(status, m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);
			}
			catch (SAException& x)
			{
				if (x.ErrNativeCode() != 4043) // object "string" does not exist
					throw;
			}

			if (status != OCI_SUCCESS)
			{
				try
				{
					// if not package then may be synonym
					Check(
						DBAPI().OCIDescribeAny(
							Connection().m_handles.m_pOCISvcCtx,
							m_handles.m_pOCIError, szDescName,
							nDescNameLen, OCI_OTYPE_NAME, OCI_DEFAULT,
							OCI_PTYPE_SYN, pDescr),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					// get the parameter handle
					Check(
						DBAPI().OCIAttrGet(pDescr, OCI_HTYPE_DESCRIBE,
							&parmh, NULL, OCI_ATTR_PARAM,
							m_handles.m_pOCIError),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_SCHEMA_NAME,
						m_handles.m_pOCIError);
					sPkg = SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_NAME,
						m_handles.m_pOCIError);
					sPkg += _TSA('.') + SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					sMethod = sName2;
					eNameType = NamePkg;
				}
				catch (SAException& x)
				{
					if (x.ErrNativeCode() != 4043) // object "string" does not exist
						throw;
				}
			}
			else
			{
				eNameType = NamePkgDescribed;
				sPkg = sName1;
				sMethod = sName2;
			}

			if (status != OCI_SUCCESS)
			{
				eNameType = NameMethod;
				sMethod = sName;
			}
		}assert(eNameType != NameUnknown);

		// describe as package
		if (eNameType == NamePkg)
		{
			do
			{
#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					szDescName = (dvoid*)sPkg.GetUTF16Chars(),
					nDescNameLen = (ub4)sPkg.GetUTF16CharsLength() * sizeof(utext);
				else
#endif
					szDescName = (dvoid*)sPkg.GetMultiByteChars(), nDescNameLen =
					(ub4)sPkg.GetLength();

				status =
					DBAPI().OCIDescribeAny(
						Connection().m_handles.m_pOCISvcCtx,
						m_handles.m_pOCIError, szDescName, nDescNameLen,
						OCI_OTYPE_NAME, OCI_DEFAULT, OCI_PTYPE_PKG,
						pDescr);

				try
				{
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);
					eNameType = NamePkgDescribed;
				}
				catch (SAException& x)
				{
					if (x.ErrNativeCode() != 4043) // object "string" does not exist
						throw;
				}

				if (status != OCI_SUCCESS)
				{
					// if not package then may be synonym
					Check(
						DBAPI().OCIDescribeAny(
							Connection().m_handles.m_pOCISvcCtx,
							m_handles.m_pOCIError, szDescName,
							nDescNameLen, OCI_OTYPE_NAME, OCI_DEFAULT,
							OCI_PTYPE_SYN, pDescr),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					// get the parameter handle
					Check(
						DBAPI().OCIAttrGet(pDescr, OCI_HTYPE_DESCRIBE,
							&parmh, NULL, OCI_ATTR_PARAM,
							m_handles.m_pOCIError),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_SCHEMA_NAME,
						m_handles.m_pOCIError);
					sPkg = SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_NAME,
						m_handles.m_pOCIError);
					sPkg += _TSA('.') + SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					eNameType = NameUnknown;
					continue;
				}
			} while (eNameType == NameUnknown);
		}

		OCIParam* sublisth = NULL;
		ub4 nSubs = 0, nSub;
		ub2 nOverload;

		switch (eNameType)
		{
		case NamePkgDescribed:
			// get the parameter handle
			Check(
				DBAPI().OCIAttrGet(pDescr, OCI_HTYPE_DESCRIBE, &parmh,
					NULL, OCI_ATTR_PARAM, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			// get parameter for list of subprograms
			Check(
				DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM, &sublisth,
					NULL, OCI_ATTR_LIST_SUBPROGRAMS,
					m_handles.m_pOCIError), m_handles.m_pOCIError,
				OCI_HTYPE_ERROR);
			// How many subroutines are in this package?
			Check(
				DBAPI().OCIAttrGet(sublisth, OCI_DTYPE_PARAM, &nSubs,
					NULL, OCI_ATTR_NUM_PARAMS, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			// find our subprogram
			nOverload =
				(ub2)sa_tcstol(m_pCommand->Option(_TSA("Overload")), NULL, 10);
			if (!nOverload)
				nOverload = 1; // first overload is the default one
			for (nSub = 0; nSub < nSubs; ++nSub)
			{
				Check(
					DBAPI().OCIParamGet(sublisth, OCI_DTYPE_PARAM,
						m_handles.m_pOCIError, (dvoid**)&parmh, nSub),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);

				// Get the routine type and name
				ub4 nLen;
				SAString sMethodName;

#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
				{
					utext* szNameWide = NULL;
					Check(DBAPI().OCIAttrGet(
						parmh, OCI_DTYPE_PARAM, &szNameWide, &nLen, OCI_ATTR_NAME,
						m_handles.m_pOCIError), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
					sMethodName.SetUTF16Chars(szNameWide, nLen / sizeof(utext));
				}
				else
#endif
				{
					char* szName = NULL;
					Check(
						DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
							&szName, &nLen, OCI_ATTR_NAME,
							m_handles.m_pOCIError),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);
					sMethodName = SAString(szName, nLen);
				}

				if (sMethod.CompareNoCase(sMethodName) != 0)
					continue;
				if (--nOverload)
					continue; // the name matches but we need higher overload

				ub1 nSubType;
				Check(
					DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM, &nSubType,
						NULL, OCI_ATTR_PTYPE, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
				switch (nSubType)
				{
				case OCI_PTYPE_PROC:
					eNameType = NameProc;
					break;
				case OCI_PTYPE_FUNC:
					eNameType = NameFunc;
					break;
				default:
					assert(false);
				}

				break;
			}

			if (eNameType == NamePkgDescribed)
			{
				// method was not found in the package
				// make next dummy call to get Oracle native error
#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					szDescName = (dvoid*)sName.GetUTF16Chars(),
					nDescNameLen = (ub4)sName.GetUTF16CharsLength() * sizeof(utext);
				else
#endif
					szDescName = (dvoid*)sName.GetMultiByteChars(), nDescNameLen =
					(ub4)sName.GetLength();

				Check(
					DBAPI().OCIDescribeAny(
						Connection().m_handles.m_pOCISvcCtx,
						m_handles.m_pOCIError, szDescName, nDescNameLen,
						OCI_OTYPE_NAME, OCI_DEFAULT, OCI_PTYPE_PROC,
						pDescr), m_handles.m_pOCIError,
					OCI_HTYPE_ERROR);

				assert(false);
			}
			break;
		case NameMethod:
			do
			{
				// first check for procedure
#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					szDescName = (dvoid*)sMethod.GetUTF16Chars(),
					nDescNameLen = (ub4)sMethod.GetUTF16CharsLength() * sizeof(utext);
				else
#endif
					szDescName = (dvoid*)sMethod.GetMultiByteChars(), nDescNameLen =
					(ub4)sMethod.GetLength();

				status =
					DBAPI().OCIDescribeAny(
						Connection().m_handles.m_pOCISvcCtx,
						m_handles.m_pOCIError, szDescName, nDescNameLen,
						OCI_OTYPE_NAME, OCI_DEFAULT, OCI_PTYPE_PROC,
						pDescr);

				try
				{
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);
					eNameType = NameProc;
				}
				catch (SAException& x)
				{
					if (x.ErrNativeCode() != 4043) // object "string" does not exist
						throw;
				}

				if (status != OCI_SUCCESS)
				{
					// if not procedure then may be function
					status =
						DBAPI().OCIDescribeAny(
							Connection().m_handles.m_pOCISvcCtx,
							m_handles.m_pOCIError, szDescName,
							nDescNameLen, OCI_OTYPE_NAME, OCI_DEFAULT,
							OCI_PTYPE_FUNC, pDescr);

					try
					{
						Check(status, m_handles.m_pOCIError,
							OCI_HTYPE_ERROR);
						eNameType = NameFunc;
					}
					catch (SAException& x)
					{
						if (x.ErrNativeCode() != 4043) // object "string" does not exist
							throw;
					}
				}

				if (status != OCI_SUCCESS)
				{
					// if not procedure then may be synonym
					Check(
						DBAPI().OCIDescribeAny(
							Connection().m_handles.m_pOCISvcCtx,
							m_handles.m_pOCIError, szDescName,
							nDescNameLen, OCI_OTYPE_NAME, OCI_DEFAULT,
							OCI_PTYPE_SYN, pDescr),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					// get the parameter handle
					Check(
						DBAPI().OCIAttrGet(pDescr, OCI_HTYPE_DESCRIBE,
							&parmh, NULL, OCI_ATTR_PARAM,
							m_handles.m_pOCIError),
						m_handles.m_pOCIError, OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_SCHEMA_NAME,
						m_handles.m_pOCIError);
					sMethod = SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					szDescName = NULL, nDescNameLen = 0;
					status = DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM,
						&szDescName, &nDescNameLen, OCI_ATTR_NAME,
						m_handles.m_pOCIError);
					sMethod += _TSA('.') + SAString(szDescName, nDescNameLen);
					Check(status, m_handles.m_pOCIError,
						OCI_HTYPE_ERROR);

					eNameType = NameUnknown;
					continue; // go to up
				}

				// get the parameter handle
				Check(
					DBAPI().OCIAttrGet(pDescr, OCI_HTYPE_DESCRIBE, &parmh,
						NULL, OCI_ATTR_PARAM, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			} while (NameUnknown == eNameType);
			break;
		default:
			assert(false);
		}

		assert(eNameType == NameProc || eNameType == NameFunc);
		// now we can describe subprogram params
		OCIParam* phArgLst;
		ub2 nArgs;
		// Get the number of arguments and the arg list
		Check(
			DBAPI().OCIAttrGet(parmh, OCI_DTYPE_PARAM, &phArgLst, NULL,
				OCI_ATTR_LIST_ARGUMENTS, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
		Check(
			DBAPI().OCIAttrGet(phArgLst, OCI_DTYPE_PARAM, &nArgs, NULL,
				OCI_ATTR_NUM_PARAMS, m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		OCIParam* phArg;

#ifdef SA_UNICODE
		utext* szNameWide = NULL;
#endif
		char* szName = NULL;
		ub4 nLen;
		ub2 dtype, dsize;
		OCITypeParamMode iomode;
		sb1 scale;
		ub1 prec, hasdef = 0;

		for (int i = 0; i <= nArgs; ++i)
		{
			if (i == 0 && eNameType != NameFunc)
				continue;
			if (i == nArgs && eNameType != NameProc)
				break;

			Check(
				DBAPI().OCIParamGet(phArgLst, OCI_DTYPE_PARAM,
					m_handles.m_pOCIError, (dvoid**)&phArg, i),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);

#ifdef SA_UNICODE
			if (DBAPI().UseUCS2())
				Check(DBAPI().OCIAttrGet(phArg,
					OCI_DTYPE_PARAM, &szNameWide, &nLen,
					OCI_ATTR_NAME, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			else
#endif
				Check(
					DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &szName, &nLen,
						OCI_ATTR_NAME, m_handles.m_pOCIError),
					m_handles.m_pOCIError, OCI_HTYPE_ERROR);

			Check(
				DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &dtype, NULL,
					OCI_ATTR_DATA_TYPE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			Check(
				DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &dsize, NULL,
					OCI_ATTR_DATA_SIZE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			Check(
				DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &iomode, NULL,
					OCI_ATTR_IOMODE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			Check(
				DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &prec, NULL,
					OCI_ATTR_PRECISION, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			Check(
				DBAPI().OCIAttrGet(phArg, OCI_DTYPE_PARAM, &scale, NULL,
					OCI_ATTR_SCALE, m_handles.m_pOCIError),
				m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			/*
			DBAPI().Check(DBAPI().OCIAttrGet(
			phArg, OCI_DTYPE_PARAM,
			&hasdef, NULL, OCI_ATTR_HAS_DEFAULT,
			m_handles.m_pOCIError),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);
			*/

			SADataType_t eParamType = CnvtNativeToStd(dtype, 0, dsize, prec,
				scale);
			int nNativeType = dtype;
			SAParamDirType_t eDirType;
			switch (iomode)
			{
			case OCI_TYPEPARAM_IN:
				eDirType = SA_ParamInput;
				break;
			case OCI_TYPEPARAM_OUT:
				eDirType = SA_ParamOutput;
				break;
			case OCI_TYPEPARAM_INOUT:
				eDirType = SA_ParamInputOutput;
				break;
			default:
				assert(false);
				continue;
			}

			SAString sParamName;
			if (i == 0)
			{
				assert(nLen == 0);
				assert(eDirType == SA_ParamOutput);
				eDirType = SA_ParamReturn;
				sParamName = _TSA("RETURN_VALUE");
			}
			else
			{
#ifdef SA_UNICODE
				if (DBAPI().UseUCS2())
					sParamName.SetUTF16Chars(szNameWide, nLen / sizeof(utext));
				else
#endif
					sParamName = SAString(szName, nLen);
			}

			if (SA_dtString == eParamType)
			{
#ifdef SA_UNICODE
				if (!DBAPI().UseUCS2())
#endif
					dsize = (ub2)(Connection().mb_cur_max() * (dsize ? dsize : 4000));
			}

			SAParam& param = m_pCommand->CreateParam(sParamName, eParamType,
				nNativeType, dsize, prec, scale, eDirType);
			if (hasdef)
				param.setAsDefault();
		}

		try
		{
			Check(
				DBAPI().OCIHandleFree(pDescr, OCI_HTYPE_DESCRIBE),
				getOCIEnv(),
				OCI_HTYPE_ENV);
		}
		catch (SAException&)
		{
		}
	}
	catch (SAException&)
	{ // clean up
		DBAPI().OCIHandleFree(pDescr, OCI_HTYPE_DESCRIBE);
		throw;
	}
}

/*virtual */
saConnectionHandles* IoraConnection::NativeHandles()
{
	return &m_handles;
}

/*virtual */
saCommandHandles* IoraCursor::NativeHandles()
{
	return &m_handles;
}

void IoraConnection::issueIsolationLevel(SAIsolationLevel_t eIsolationLevel)
{
	SAString sCmd(_TSA("SET TRANSACTION ISOLATION LEVEL "));
	SACommand cmd(m_pSAConnection);

	switch (eIsolationLevel)
	{
	case SA_ReadUncommitted:
		sCmd += _TSA("READ COMMITTED");
		break;
	case SA_ReadCommitted:
		sCmd += _TSA("READ COMMITTED");
		break;
	case SA_RepeatableRead:
		sCmd += _TSA("SERIALIZABLE");
		break;
	case SA_Serializable:
		sCmd += _TSA("SERIALIZABLE");
		break;
	case SA_Snapshot:
		sCmd += _TSA("SERIALIZABLE");
		break;
	default:
		assert(false);
		return;
	}

	cmd.setCommandText(sCmd);
	cmd.Execute();
	cmd.Close();
}

/*virtual */
void IoraConnection::setIsolationLevel(SAIsolationLevel_t eIsolationLevel)
{
	m_eSwitchToIsolationLevelAfterCommit = eIsolationLevel;
	Commit();
}

/*virtual */
void IoraConnection::setAutoCommit(SAAutoCommit_t eAutoCommit)
{
	switch (eAutoCommit)
	{
	case SA_AutoCommitOff:
		break;
	case SA_AutoCommitOn:
		break;
	default:
		assert(false);
		return;
	}
}

/*virtual */
void IoraConnection::CnvtInternalToCursor(SACommand* pCursor,
	const void* pInternal)
{
	assert(pCursor);

	if (pCursor->Connection() == NULL)
		pCursor->setConnection(getSAConnection());

	CnvtInternalToCursor(*pCursor, *(const OCIStmt**)pInternal);
}

void IoraConnection::CnvtInternalToCursor(SACommand& Cursor,
	const OCIStmt* pInternal)
{
	// We need this because Cursor.NativeHandles() opens it.
	bool bWasOpened = Cursor.isOpened();

	oraCommandHandles* pH = (oraCommandHandles*)Cursor.NativeHandles();

	if (!bWasOpened)
	{
		// Close newly created pH->m_pOCIStmt - we don't need it
		DBAPI().Check(
			DBAPI().OCIHandleFree(pH->m_pOCIStmt, OCI_HTYPE_STMT),
			pH->m_pOCIStmt, OCI_HTYPE_STMT);
	}
	else
	{
		// Clear all previous handle related SQLAPI++ data
		Cursor.setCommandText(_TSA(""));
	}

	// Assign newly fetched statement handle
	pH->m_pOCIStmt = (OCIStmt*)pInternal;
	// Set the executed flag
	Cursor.m_bExecuted = true;

	// Set the result set and statement type flags
	IoraCursor* pISACursor = (IoraCursor*)GetISACursor(&Cursor);
	pISACursor->ReadStatementType(true);
}

void IoraCursor::FreeTemporaryLobsIfAny()
{
	while (m_cTempLobs)
	{
		Check(
			DBAPI().OCILobFreeTemporary(
				Connection().m_handles.m_pOCISvcCtx,
				m_handles.m_pOCIError, m_ppTempLobs[m_cTempLobs - 1]),
			m_handles.m_pOCIError, OCI_HTYPE_ERROR);

		DBAPI().OCIDescriptorFree(m_ppTempLobs[m_cTempLobs - 1],
			OCI_DTYPE_LOB);

		--m_cTempLobs;
	}

	if (m_ppTempLobs)
	{
		::free(m_ppTempLobs);
		m_ppTempLobs = NULL;
	}
}

void IoraCursor::FreeDateTimeParamsIfAny()
{
	while (m_cDateTimeParams)
	{
		Check(
			DBAPI().OCIDescriptorFree(
				m_ppDateTimeParams[m_cDateTimeParams - 1],
				OCI_DTYPE_TIMESTAMP_TZ),
			m_ppDateTimeParams[m_cDateTimeParams - 1], OCI_DTYPE_TIMESTAMP_TZ);

		--m_cDateTimeParams;
	}

	if (m_ppDateTimeParams)
	{
		::free(m_ppDateTimeParams);
		m_ppDateTimeParams = NULL;
	}
}

/*virtual */
void IoraConnection::CnvtInternalToDateTime(SADateTime& date_time,
	const void* pInternal, int nInternalSize, int nNativeDataType)
{
	if (m_bUseTimeStamp && (size_t)nInternalSize != sizeof(OraDATE_t))
	{
		sb2 year;
		ub1 month, day;

		DBAPI().OCIDateTimeGetDate(m_handles.m_pOCISession,
			m_handles.m_pOCIError, *((OCIDateTime**)pInternal),
			&year, &month, &day);

		ub1 hour, min, sec;
		ub4 fsec;

		DBAPI().OCIDateTimeGetTime(m_handles.m_pOCISession,
			m_handles.m_pOCIError, *((OCIDateTime**)pInternal),
			&hour, &min, &sec, &fsec);

		date_time = SADateTime(year, month, day, hour, min, sec);
		date_time.Fraction() = fsec;

		if (SQLT_TIME_TZ == nNativeDataType || SQLT_TIMESTAMP_TZ == nNativeDataType || SQLT_TIMESTAMP_LTZ == nNativeDataType)
		{
			sb1 tz_hour = 0;
			sb1 tz_min = 0;

			if (OCI_SUCCESS == DBAPI().OCIDateTimeGetTimeZoneOffset(m_handles.m_pOCISession,
				m_handles.m_pOCIError, *((OCIDateTime**)pInternal),
				&tz_hour, &tz_min))
			{
				date_time.Timezone().Format(_TSA("%") SA_FMT_STR _TSA("%02u:%02u"),
					(tz_hour < 0 || tz_min < 0) ? _TSA("-") : _TSA("+"), abs(tz_hour), abs(tz_min));
			}
		}
	}
	else if ((size_t)nInternalSize == sizeof(OraDATE_t))
	{
		// no milli, micro or nano seconds in Oracle
		const OraDATE_t* oraDate = (const OraDATE_t*)pInternal;

		date_time = SADateTime(
			((*oraDate)[0] - 100) * 100 + ((*oraDate)[1] - 100),
			(*oraDate)[2], (*oraDate)[3], (*oraDate)[4] - 1,
			(*oraDate)[5] - 1, (*oraDate)[6] - 1);
	}
}

void IoraConnection::CnvtDateTimeToInternal(const SADateTime& date_time, OCIDateTime* pInternal)
{
	if (m_bUseTimeStamp)
	{
		SAString sTZ = date_time.Timezone();
		size_t tzLen =
#ifdef SA_UNICODE
			DBAPI().UseUCS2() ? (sTZ.GetUTF16CharsLength() * sizeof(utext)) :
#endif
			sTZ.GetLength();


		OraText* tz = tzLen ? (OraText*)(
#ifdef SA_UNICODE
			DBAPI().UseUCS2() ? sTZ.GetUTF16Chars() :
#endif
			sTZ.GetMultiByteChars()

			) : NULL;

		SADateTime dt = SADateTime::currentDateTime();

		DBAPI().Check(
			DBAPI().OCIDateTimeConstruct(m_handles.m_pOCISession,
				m_handles.m_pOCIError, pInternal,
				(sb2)(date_time.hasDate() ? date_time.GetYear() : dt.GetYear()),
				(ub1)(date_time.hasDate() ? date_time.GetMonth() : dt.GetMonth()),
				(ub1)(date_time.hasDate() ? date_time.GetDay() : dt.GetDay()),
				(ub1)date_time.GetHour(), (ub1)date_time.GetMinute(), (ub1)date_time.GetSecond(),
				(ub4)date_time.Fraction(), tz, tzLen), m_handles.m_pOCIError, OCI_HTYPE_ERROR);
	}
}

/*virtual */
void IoraConnection::CnvtInternalToNumeric(SANumeric& numeric,
	const void* pInternal, int/* nInternalSize*/)
{
	OraVARNUM_t& OraVARNUM = *(OraVARNUM_t*)pInternal;

	unsigned int OraNumSize = OraVARNUM[0];
	assert(OraNumSize > 0);
	// at least exponent byte

	unsigned char ExponentByte = OraVARNUM[1];
	if (0x80 == ExponentByte) // special case in Orcale - zero
	{
		memset(numeric.val, 0, sizeof(numeric.val));
		numeric.precision = 1;
		numeric.scale = 0;
		numeric.sign = 1; // positive
		return;
	}

	bool PositiveBit = (ExponentByte & 0x80) != 0;
	unsigned char ExponentOffset65 = (unsigned char)(ExponentByte & 0x7F);
	unsigned int MantissaSize = OraNumSize - 1; // minus exponent byte
	int Exponent;
	if (!PositiveBit
		&& (MantissaSize < 20
			|| (MantissaSize == 20 && OraVARNUM[21] == 102)))
		--MantissaSize; // ignore trailing 102 byte
	if (!PositiveBit)
		Exponent = 62 - ExponentOffset65; // ???, not found in Oracle docs, just expreriment
	else
		Exponent = ExponentOffset65 - 65;

	unsigned char* pOracleCodedDigits = OraVARNUM + 1 + 1;

	unsigned char OracleCodedDigits[128]; // this is enough for the biggest number Oracle can support
	memset(OracleCodedDigits, PositiveBit ? 1 : 101, sizeof(OracleCodedDigits));
	memcpy(OracleCodedDigits, pOracleCodedDigits, MantissaSize);

	int OracleScale = MantissaSize - 1 - Exponent;

	// SANumeric class does not support
	// negative scale, so we have to adjust:
	// we will increase scale till zero and
	// at the same time "virtually" increase mantissa
	int AdjustedOracleScale = OracleScale;
	unsigned int AdjustedMantissaSize = MantissaSize;
	while (AdjustedOracleScale < 0)
	{
		++AdjustedMantissaSize;
		++AdjustedOracleScale;
	}

	unsigned char Precision10 = (unsigned char)(AdjustedMantissaSize * 2);
	unsigned char Scale10 = (unsigned char)((AdjustedMantissaSize - 1
		- Exponent) * 2);

	// convert Oracle 100-based digits into little endian integer

	// to make conversion easier first convert
	// Oracle 100-based number into 10000-based little endian
	unsigned short Num10000[sizeof(OracleCodedDigits) / sizeof(short)];
	memset(Num10000, 0, sizeof(Num10000));
	int Num10000pos = 0;
	for (int i = AdjustedMantissaSize - 1; i >= 0; i -= 2)
	{
		int Num100 =
			PositiveBit ? OracleCodedDigits[i] - 1 :
			101 - OracleCodedDigits[i];
		assert(Num100 >= 0 && Num100 < 100);
		Num10000[Num10000pos] = (unsigned char)Num100;
		if (i > 0)
		{
			Num100 =
				PositiveBit ? OracleCodedDigits[i - 1] - 1 :
				101 - OracleCodedDigits[i - 1];
			Num10000[Num10000pos] = (unsigned short)(Num10000[Num10000pos]
				+ (Num100 * 100));
		}

		++Num10000pos;
	}

	numeric.precision = Precision10;
	numeric.scale = Scale10;
	// Now let us set sign
	// Oracle: The high-order bit of the exponent byte is the sign bit;
	// it is set for positive numbers.
	// SQLAPI++: numeric.sign is 1 for positive numbers, 0 for negative numbers
	numeric.sign = (unsigned char)(PositiveBit ? 1 : 0);

	// convert mantissa
	memset(numeric.val, 0, sizeof(numeric.val));
	int Num256pos = 0;
	while (!AllBytesAreZero(Num10000, sizeof(Num10000)))
	{
		unsigned short Reminder;
		LittleEndian10000BaseDivide(
			(unsigned int)(sizeof(Num10000) / sizeof(short)), Num10000,
			256, Num10000, &Reminder);

		assert(Reminder == (unsigned char)Reminder);
		// no truncation here
		numeric.val[Num256pos++] = (unsigned char)Reminder;
		if ((size_t)Num256pos == sizeof(numeric.val))
			break; // we have to truncate the number
	}
}

// extract two digits and convert them to 100-based number
// adjust pDigits to point to the digits net yet extracted
// if bLeadingZero is true then first digit is assumed to be zero, second is really extracted
static int Extract100BaseDigit(const SAChar*& pDigits,
	bool bLeadingZero = false)
{
	int n1 = 0;
	int n2 = 0;

	if (*pDigits != 0)
	{
		if (!bLeadingZero)
		{
			n1 = *pDigits - _TSA('0');
			++pDigits;
		}

		if (*pDigits != 0)
		{
			n2 = *pDigits - _TSA('0');
			++pDigits;
		}
	}

	assert(n1 >= 0 && n1 <= 9);
	assert(n2 >= 0 && n2 <= 9);
	int n = n1 * 10 + n2;

	return n;
}

/*static */
void IoraConnection::CnvtNumericToInternal(const SANumeric& numeric,
	OraVARNUM_t& Internal)
{
	if (AllBytesAreZero(numeric.val, sizeof(numeric.val)))
	{
		// special case in Orcale - zero
		Internal[0] = 1;
		Internal[1] = 0x80;
		return;
	}

	// first get numeric as a string, it will be easier to convert
	SAString s = numeric;

	// we need to convert digits to 100-base format
	// and normalize the number: xx.xxxx,
	// where 01 <= xx <= 99
	size_t nDecimalPointPos = s.Find(_TSA('.'));
	if (SIZE_MAX == nDecimalPointPos) // no decimal point
		nDecimalPointPos = s.GetLength(); // assumed
	else
		s.TrimRight(_TSA('0')); // trailing zeros after decimal point are not interesting for Oracle
	size_t nWherePrecStarts = s.FindOneOf(_TSA("123456789"));
	assert(nWherePrecStarts != SIZE_MAX);
	size_t nWhereDigitsStart = s.FindOneOf(_TSA("0123456789"));
	assert(nWhereDigitsStart != SIZE_MAX);

	const SAChar* sNumBuf = s;
	bool bPositive = *sNumBuf != _TSA('-');
	const SAChar* pDigits = sNumBuf + nWhereDigitsStart;

	// skip leading zeros
	while ((_TSA('0') == *pDigits || _TSA('.') == *pDigits)
		&& size_t(pDigits - sNumBuf) <= nDecimalPointPos)
		++pDigits;

	// this is the exponent in Oracle understanding,
	// but not Oracle-coded
	int nExponent = 0;
	unsigned int nVARNUMSize; // VARNUM actual size
	nVARNUMSize = 1; // at least the exponent byte

	int n, o; // normal number and Oracle-coded
	if (nWherePrecStarts > nDecimalPointPos) // [-].xxxxx or [-].000..0xxxxx
	{
		// move decimal point right until we normalize
		do
		{
			n = Extract100BaseDigit(pDigits);
			o = bPositive ? n + 1 : 101 - n;
			++nExponent;
		} while (n == 0 && *pDigits);

		if (nVARNUMSize + 1 < sizeof(Internal) / sizeof(Internal[0]))
			Internal[++nVARNUMSize] = (unsigned char)o;
	}
	else // [-]xxxx.xxxx or [-]xxxx
	{
		size_t nWholeDigits = nDecimalPointPos - nWherePrecStarts;
		n = Extract100BaseDigit(pDigits, nWholeDigits % 2 != 0);
		o = bPositive ? n + 1 : 101 - n;
		if (nVARNUMSize + 1 < sizeof(Internal) / sizeof(Internal[0]))
			Internal[++nVARNUMSize] = (unsigned char)o;

		// we might need to move decimal point left to normalize
		while (*pDigits && *pDigits != _TSA('.'))
		{
			n = Extract100BaseDigit(pDigits);
			o = bPositive ? n + 1 : 101 - n;
			if (nVARNUMSize + 1 < sizeof(Internal) / sizeof(Internal[0]))
				Internal[++nVARNUMSize] = (unsigned char)o;
			--nExponent;
		}

		if (*pDigits == _TSA('.'))
			++pDigits;
	}

	// these are to the right of the decimal point,
	// number has already been normalized, so
	// we only try to keep as much of precision as possible
	while (*pDigits && nVARNUMSize < sizeof(Internal) / sizeof(Internal[0]))
	{
		n = Extract100BaseDigit(pDigits);
		o = bPositive ? n + 1 : 101 - n;
		if (nVARNUMSize + 1 < sizeof(Internal) / sizeof(Internal[0]))
			Internal[++nVARNUMSize] = (unsigned char)o;
	}

	// normalize Oracle number - trailing zeros should not be present
	int oZero = bPositive ? 0 + 1 : 101 - 0;
	while (Internal[nVARNUMSize] == oZero)
		--nVARNUMSize;

	if (numeric.sign == 0) //	negative
	{
		// if a space is left for a trailing '102' byte
		// we must add it for negative numbers (only)
		if (nVARNUMSize + 1 < sizeof(Internal) / sizeof(Internal[0]))
			Internal[++nVARNUMSize] = 102;
	}

	// set VARNUM size byte
	Internal[0] = (unsigned char)nVARNUMSize;
	// set the exponent byte (and sign as well)
	Internal[1] = (unsigned char)(bPositive ? 193 - nExponent : 62 + nExponent);
}

//////////////////////////////////////////////////////////////////////
// ora8ExternalConnection Class
//////////////////////////////////////////////////////////////////////

oraExternalConnection::oraExternalConnection(
	SAConnection* pCon,
	OCIEnv* pOCIEnv,
	OCISvcCtx* pOCISvcCtx)
{
	m_bAttached = false;

	m_pCon = pCon;

	m_pOCIEnv = pOCIEnv;
	m_pOCISvcCtx = pOCISvcCtx;
}

void oraExternalConnection::Attach()
{
	Detach();	// if any

	if (m_pCon->isConnected())
		m_pCon->Disconnect();
	m_pCon->setClient(SA_Oracle_Client);

	assert(!m_pCon->isConnected());

	ISAConnection* pISAConnection = m_pCon->GetISAConnection();

	if (NULL != pISAConnection)
	{
		((IoraConnection*)pISAConnection)->Attach(*this);
		m_bAttached = true;
	}
}

void oraExternalConnection::Detach()
{
	if (!m_bAttached)
		return;

	assert(m_pCon->isConnected());

	ISAConnection* pISAConnection = m_pCon->GetISAConnection();

	if (NULL != pISAConnection)
	{
		((IoraConnection*)pISAConnection)->Detach();
		m_bAttached = false;
	}
}

oraExternalConnection::~oraExternalConnection()
{
	try
	{
		Detach();
	}
	catch (SAException&)
	{
	}
}

//////////////////////////////////////////////////////////////////////
// ora8API Class
//////////////////////////////////////////////////////////////////////

/*virtual */
ISAConnection* oraAPI::NewConnection(SAConnection* pConnection)
{
	return new IoraConnection(pConnection);
}


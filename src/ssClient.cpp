// ssClient.cpp: implementation of the IssClient class.
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include "ssClient.h"

#if !defined(SA_NO_OLEDB)
IsaAPI *newIssOleDbAPI();
#endif
#if !defined(SA_NO_SQLNCLI)
IsaAPI *newIssNCliAPI();
#endif

//////////////////////////////////////////////////////////////////////
// IssClient Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IssClient::IssClient()
{
	m_globalOLEDB.setAutoUnInitialize(true);
}

IssClient::~IssClient()
{
}

/*virtual */
void IssClient::Initialize()
{
	ISAClient::Initialize();

	m_globalOLEDB.setAutoUnInitialize(false);
}

/*virtual */
void IssClient::UnInitialize()
{
	ISAClient::UnInitialize();

	try
	{
		m_globalOLEDB.setClient(SA_Client_NotSpecified);
	}
	catch (SAException&)
	{
		// DO NOTHING!
	}
}

/*virtual */
IsaAPI *IssClient::QueryAPIInterface(SAOptions * pOptions)
{
	SAString s = pOptions->Option(_TSA("UseAPI"));

#if !defined(SA_NO_OLEDB)
	if (0 == s.CompareNoCase(_TSA("OLEDB")))
		return newIssOleDbAPI();
#endif

#if !defined(SA_NO_SQLNCLI)
	if (0 == s.CompareNoCase(_TSA("ODBC")))
		return newIssNCliAPI();
#endif

#if !defined(SA_NO_SQLNCLI)
	return newIssNCliAPI();
#else
#if !defined(SA_NO_OLEDB)
	return newIssOleDbAPI();
#else
	return NULL;
#endif
#endif
}

/*virtual */
SAPI *IssClient::QueryGlobalAPI(SAOptions * pOptions)
{
	SAString s = pOptions->Option(_TSA("UseAPI"));
	SAPI* pSAPI = NULL;

#if !defined(SA_NO_OLEDB)
	if (NULL == pSAPI && 0 == s.CompareNoCase(_TSA("OLEDB")))
		pSAPI = &m_globalOLEDB;
#endif

#if !defined(SA_NO_SQLNCLI)
	if (NULL == pSAPI && 0 == s.CompareNoCase(_TSA("ODBC")))
		pSAPI = ISAClient::QueryGlobalAPI(pOptions);
#endif

#if !defined(SA_NO_SQLNCLI)
	if (NULL == pSAPI)
		pSAPI = ISAClient::QueryGlobalAPI(pOptions);
#else
#if !defined(SA_NO_OLEDB)
	if (NULL == pSAPI)
		pSAPI = &m_globalOLEDB;
#endif
#endif
	return pSAPI;
}



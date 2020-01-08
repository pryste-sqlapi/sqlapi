// ssClient.cpp: implementation of the IssClient class.
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include "ssClient.h"

#if !defined(SA_NO_OLEDB)
IsaAPI *newIssOleDbAPI();
SAPI *globalIssOleDbAPI();
#endif
#if !defined(SA_NO_SQLNCLI)
IsaAPI *newIssNCliAPI();
SAPI *globalIssNCliAPI();
#endif

//////////////////////////////////////////////////////////////////////
// IssClient Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

IssClient::IssClient()
{
}

IssClient::~IssClient()
{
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
		pSAPI = globalIssOleDbAPI();
#endif

#if !defined(SA_NO_SQLNCLI)
	if (NULL == pSAPI && 0 == s.CompareNoCase(_TSA("ODBC")))
		pSAPI = globalIssNCliAPI();
#endif

#if !defined(SA_NO_SQLNCLI)
	if (NULL == pSAPI)
		pSAPI = globalIssNCliAPI();
#else
#if !defined(SA_NO_OLEDB)
	if (NULL == pSAPI)
		pSAPI = globalIssOleDbAPI();
#endif
#endif
	return pSAPI;
}



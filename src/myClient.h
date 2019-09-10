// myClient.h: interface for the IssClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__MYSQLCLIENT_H__)
#define __MYSQLCLIENT_H__

#include "ISAClient.h"

class ImyClient : public ISAClient  
{
public:
	ImyClient();
	virtual ~ImyClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__MYSQLCLIENT_H__)

// pgClient.h: interface for the IpgClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__PGCLIENT_H__)
#define __PGCLIENT_H__

#include "ISAClient.h"

class IpgClient : public ISAClient  
{
public:
	IpgClient();
	virtual ~IpgClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__PGCLIENT_H__)

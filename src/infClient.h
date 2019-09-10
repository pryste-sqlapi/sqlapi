// infClient.h: interface for the IodbcClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__INFCLIENT_H__)
#define __INFCLIENT_H__

#include "ISAClient.h"

class IinfClient : public ISAClient  
{
public:
	IinfClient();
	virtual ~IinfClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__INFCLIENT_H__)

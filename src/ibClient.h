// ibClient.h: interface for the IibClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__IBCLIENT_H__)
#define __IBCLIENT_H__

#include "ISAClient.h"

class IibClient : public ISAClient  
{
public:
	IibClient();
	virtual ~IibClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__IBCLIENT_H__)

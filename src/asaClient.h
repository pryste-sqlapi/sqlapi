// asaClient.h: interface for the IasaClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__ASACLIENT_H__)
#define __ASACLIENT_H__

#include "ISAClient.h"

class IasaClient : public ISAClient  
{
public:
	IasaClient();
	virtual ~IasaClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__ASACLIENT_H__)

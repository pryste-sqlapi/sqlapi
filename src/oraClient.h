// oraClient.h: interface for the IibClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__ORACLIENT_H__)
#define __ORACLIENT_H__

#include "ISAClient.h"

class IoraClient : public ISAClient  
{
public:
	IoraClient();
	virtual ~IoraClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__ORACLIENT_H__)

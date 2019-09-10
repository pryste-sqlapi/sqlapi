// sybClient.h: interface for the IsybClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__SYBCLIENT_H__)
#define __SYBCLIENT_H__

#include "ISAClient.h"

class IsybClient : public ISAClient  
{
public:
	IsybClient();
	virtual ~IsybClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__SYBCLIENT_H__)

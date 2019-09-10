// cubeSqlClient.h: interface for the IcubeSqlClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__CUBESQLCLIENT_H__)
#define __CUBESQLCLIENT_H__

#include "ISAClient.h"

class IcubeSqlClient : public ISAClient  
{
public:
	IcubeSqlClient();
	virtual ~IcubeSqlClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__CUBESQLCLIENT_H__)

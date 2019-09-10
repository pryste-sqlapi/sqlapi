// odbcClient.h: interface for the IodbcClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__ODBCCLIENT_H__)
#define __ODBCCLIENT_H__

#include "ISAClient.h"

class IodbcClient : public ISAClient  
{
public:
	IodbcClient();
	virtual ~IodbcClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__ODBCCLIENT_H__)

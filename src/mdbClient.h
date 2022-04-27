// mdbClient.h: interface for the ImdbClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__MARIADB_CLIENT_H__)
#define __MARIADB_CLIENT_H__

#include "ISAClient.h"

class ImdbClient : public ISAClient  
{
public:
	ImdbClient();
	virtual ~ImdbClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
};

#endif // !defined(__MARIADB_CLIENT_H__)

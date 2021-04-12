// duckdbClient.h: interface for the IduckdbClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__DUCKDB_CLIENT_H__)
#define __DUCKDB_CLIENT_H__

#include "ISAClient.h"

class IduckdbClient : public ISAClient  
{
public:
	IduckdbClient();
	virtual ~IduckdbClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
};

#endif // !defined(__DUCKDB_CLIENT_H__)

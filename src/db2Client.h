// db2Client.h: interface for the Idb2Client class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__DB2CLIENT_H__)
#define __DB2CLIENT_H__

#include "ISAClient.h"

class Idb2Client : public ISAClient  
{
public:
	Idb2Client();
	virtual ~Idb2Client();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);
};


#endif // !defined(__DB2CLIENT_H__)

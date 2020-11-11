// ibClient.h: interface for the IibClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__SBCLIENT_H__)
#define __SBCLIENT_H__

#include "ISAClient.h"

class IsbClient : public ISAClient  
{
public:
	IsbClient();
	virtual ~IsbClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
};

#endif // !defined(__SBCLIENT_H__)

// ssClient.h: interface for the IssClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__SSCLIENT_H__)
#define __SSCLIENT_H__

#include "ISAClient.h"

class IssClient : public ISAClient  
{
public:
	IssClient();
	virtual ~IssClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);

	virtual void Initialize();
	virtual void UnInitialize();

protected:
	SAPI m_globalOLEDB;
};


#endif // !defined(__SSCLIENT_H__)

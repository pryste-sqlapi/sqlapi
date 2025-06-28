// oledbClient.h: interface for the IoledbClient class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(__OLEDBCLIENT_H__)
#define __OLEDBCLIENT_H__

#include "ISAClient.h"

class IoledbClient : public ISAClient  
{
public:
	IoledbClient();
	virtual ~IoledbClient();

	virtual IsaAPI *QueryAPIInterface(SAOptions * pOptions);
	virtual SAPI *QueryGlobalAPI(SAOptions * pOptions);

	virtual void Initialize();
	virtual void UnInitialize();

protected:
	SAPI m_globalOLEDB;
};


#endif // !defined(__OLEDBCLIENT_H__)

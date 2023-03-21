// ora8API.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <oraAPI.h>

#ifdef SQLAPI_WINDOWS
static const SAChar* g_sORA8DLLNames = _TSA("oci.dll");
#else
#if defined (SQLAPI_AIX)
static const char* g_sORA8DLLNames = "libclntsh" SHARED_OBJ_EXT ":libclntsh.so";
#else
static const char* g_sORA8DLLNames = "libclntsh" SHARED_OBJ_EXT;
#endif
#endif

//////////////////////////////////////////////////////////////////////
// oraConnectionPool Class
//////////////////////////////////////////////////////////////////////

oraConnectionPool::oraConnectionPool()
{
	poolhp = NULL;
	poolName = NULL;
	poolNameLen = 0;
}

//////////////////////////////////////////////////////////////////////
// oraConnectionPools Class
//////////////////////////////////////////////////////////////////////

oraConnectionPools::oraConnectionPools()
{
	m_nCount = 0;
	m_pPools = NULL;
}

oraConnectionPools::oraConnectionPools(const oraConnectionPools&)
{

}

// disable assignment operator
oraConnectionPools& oraConnectionPools::operator = (const oraConnectionPools&)
{
	return *this;
}

oraConnectionPool& oraConnectionPools::operator[](int poolIndex)
{
	if (m_nCount < poolIndex)
	{
		sa_realloc((void**)&m_pPools, sizeof(oraConnectionPool*) * poolIndex);
		for (int i = m_nCount; i < poolIndex; ++i)
			m_pPools[i] = new oraConnectionPool();
		m_nCount = poolIndex;
	}

	return *m_pPools[poolIndex - 1];
}

void oraConnectionPools::Close(oraAPI& api)
{
	for (int i = 0; i < m_nCount; ++i)
	{
		if (NULL != m_pPools[i]->poolhp)
		{
			api.OCIConnectionPoolDestroy(m_pPools[i]->poolhp, NULL, OCI_DEFAULT);
			api.OCIHandleFree(m_pPools[i]->poolhp, OCI_HTYPE_CPOOL);
		}

		m_pPools[i]->poolhp = NULL;
		m_pPools[i]->poolName = NULL;
		m_pPools[i]->poolNameLen = 0;
		delete m_pPools[i];
	}

	free(m_pPools);
	m_nCount = 0;
	m_pPools = NULL;
}

//////////////////////////////////////////////////////////////////////
// oraSessionPool Class
//////////////////////////////////////////////////////////////////////

oraSessionPool::oraSessionPool()
{
	poolhp = NULL;
	poolName = NULL;
	poolNameLen = 0;
}

//////////////////////////////////////////////////////////////////////
// oraSessionPools Class
//////////////////////////////////////////////////////////////////////

oraSessionPools::oraSessionPools()
{
	m_nCount = 0;
	m_pPools = NULL;
}

oraSessionPools::oraSessionPools(const oraSessionPools&)
{

}

// disable assignment operator
oraSessionPools& oraSessionPools::operator = (const oraSessionPools&)
{
	return *this;
}

oraSessionPool& oraSessionPools::operator[](int poolIndex)
{
	if (m_nCount < poolIndex)
	{
		sa_realloc((void**)&m_pPools, sizeof(oraSessionPool*) * poolIndex);
		for (int i = m_nCount; i < poolIndex; ++i)
			m_pPools[i] = new oraSessionPool();
		m_nCount = poolIndex;
	}

	return *m_pPools[poolIndex - 1];
}

void oraSessionPools::Close(oraAPI& api)
{

	OCIError* errph;
	api.OCIHandleAlloc(api.m_pOCIEnv, (dvoid**)&errph, OCI_HTYPE_ERROR, 0, (dvoid**)0);

	for (int i = 0; i < m_nCount; ++i)
	{
		if (NULL != m_pPools[i]->poolhp)
		{
			api.OCISessionPoolDestroy(m_pPools[i]->poolhp, errph, OCI_DEFAULT);
			api.OCIHandleFree(m_pPools[i]->poolhp, OCI_HTYPE_SPOOL);
		}

		m_pPools[i]->poolhp = NULL;
		m_pPools[i]->poolName = NULL;
		m_pPools[i]->poolNameLen = 0;
		delete m_pPools[i];
	}

	api.OCIHandleFree(errph, OCI_HTYPE_ERROR);

	free(m_pPools);
	m_nCount = 0;
	m_pPools = NULL;
}

//////////////////////////////////////////////////////////////////////
// oraConnectionHandles Class
//////////////////////////////////////////////////////////////////////

oraConnectionHandles::oraConnectionHandles()
{
	m_pOCIEnv = NULL;
	m_pOCIError = NULL;
	m_pOCISvcCtx = NULL;
	m_pOCIServer = NULL;
	m_pOCISession = NULL;
	m_pOCIAuthInfo = NULL;
}

//////////////////////////////////////////////////////////////////////
// oraCommandHandles Class
//////////////////////////////////////////////////////////////////////

oraCommandHandles::oraCommandHandles()
{
	m_pOCIStmt = NULL;
	m_pOCIError = NULL;
	m_pOCIStmtImplRes = NULL;
}

OCIStmt*& oraCommandHandles::getStmtForFetch()
{
	return NULL == m_pOCIStmtImplRes ? m_pOCIStmt : m_pOCIStmtImplRes;
}

//////////////////////////////////////////////////////////////////////
// ora8API Class
//////////////////////////////////////////////////////////////////////

void oraAPI::LoadAPI()
{
	// 8.0.x calls
	this->OCIInitialize = (OCIInitialize_t)SALoadLibraryFunction(m_hLibrary, "OCIInitialize");	SALibraryFunctionAssert(this->OCIInitialize != NULL, _TSA("OCIInitialize"));
	this->OCIHandleAlloc = (OCIHandleAlloc_t)SALoadLibraryFunction(m_hLibrary, "OCIHandleAlloc");	SALibraryFunctionAssert(this->OCIHandleAlloc != NULL, _TSA("OCIHandleAlloc"));
	this->OCIHandleFree = (OCIHandleFree_t)SALoadLibraryFunction(m_hLibrary, "OCIHandleFree");	SALibraryFunctionAssert(this->OCIHandleFree != NULL, _TSA("OCIHandleFree"));
	this->OCIDescriptorAlloc = (OCIDescriptorAlloc_t)SALoadLibraryFunction(m_hLibrary, "OCIDescriptorAlloc");	SALibraryFunctionAssert(this->OCIDescriptorAlloc != NULL, _TSA("OCIDescriptorAlloc"));
	this->OCIDescriptorFree = (OCIDescriptorFree_t)SALoadLibraryFunction(m_hLibrary, "OCIDescriptorFree");	SALibraryFunctionAssert(this->OCIDescriptorFree != NULL, _TSA("OCIDescriptorFree"));
	this->OCIEnvInit = (OCIEnvInit_t)SALoadLibraryFunction(m_hLibrary, "OCIEnvInit");	SALibraryFunctionAssert(this->OCIEnvInit != NULL, _TSA("OCIEnvInit"));
	this->OCIServerAttach = (OCIServerAttach_t)SALoadLibraryFunction(m_hLibrary, "OCIServerAttach");	SALibraryFunctionAssert(this->OCIServerAttach != NULL, _TSA("OCIServerAttach"));
	this->OCIServerDetach = (OCIServerDetach_t)SALoadLibraryFunction(m_hLibrary, "OCIServerDetach");	SALibraryFunctionAssert(this->OCIServerDetach != NULL, _TSA("OCIServerDetach"));
	this->OCISessionBegin = (OCISessionBegin_t)SALoadLibraryFunction(m_hLibrary, "OCISessionBegin");	SALibraryFunctionAssert(this->OCISessionBegin != NULL, _TSA("OCISessionBegin"));
	this->OCISessionEnd = (OCISessionEnd_t)SALoadLibraryFunction(m_hLibrary, "OCISessionEnd");	SALibraryFunctionAssert(this->OCISessionEnd != NULL, _TSA("OCISessionEnd"));
	this->OCILogon = (OCILogon_t)SALoadLibraryFunction(m_hLibrary, "OCILogon");	SALibraryFunctionAssert(this->OCILogon != NULL, _TSA("OCILogon"));
	this->OCILogoff = (OCILogoff_t)SALoadLibraryFunction(m_hLibrary, "OCILogoff");	SALibraryFunctionAssert(this->OCILogoff != NULL, _TSA("OCILogoff"));
	this->OCIPasswordChange = (OCIPasswordChange_t)SALoadLibraryFunction(m_hLibrary, "OCIPasswordChange");	SALibraryFunctionAssert(this->OCIPasswordChange != NULL, _TSA("OCIPasswordChange"));
	this->OCIStmtPrepare = (OCIStmtPrepare_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtPrepare");	SALibraryFunctionAssert(this->OCIStmtPrepare != NULL, _TSA("OCIStmtPrepare"));
	this->OCIStmtPrepare2 = (OCIStmtPrepare2_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtPrepare2");
	this->OCIStmtRelease = (OCIStmtRelease_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtRelease");
	this->OCIBindByPos = (OCIBindByPos_t)SALoadLibraryFunction(m_hLibrary, "OCIBindByPos");	SALibraryFunctionAssert(this->OCIBindByPos != NULL, _TSA("OCIBindByPos"));
	this->OCIBindByName = (OCIBindByName_t)SALoadLibraryFunction(m_hLibrary, "OCIBindByName");	SALibraryFunctionAssert(this->OCIBindByName != NULL, _TSA("OCIBindByName"));
	this->OCIBindObject = (OCIBindObject_t)SALoadLibraryFunction(m_hLibrary, "OCIBindObject");	SALibraryFunctionAssert(this->OCIBindObject != NULL, _TSA("OCIBindObject"));
	this->OCIBindDynamic = (OCIBindDynamic_t)SALoadLibraryFunction(m_hLibrary, "OCIBindDynamic");	SALibraryFunctionAssert(this->OCIBindDynamic != NULL, _TSA("OCIBindDynamic"));
	this->OCIBindArrayOfStruct = (OCIBindArrayOfStruct_t)SALoadLibraryFunction(m_hLibrary, "OCIBindArrayOfStruct");	SALibraryFunctionAssert(this->OCIBindArrayOfStruct != NULL, _TSA("OCIBindArrayOfStruct"));
	this->OCIStmtGetPieceInfo = (OCIStmtGetPieceInfo_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtGetPieceInfo");	SALibraryFunctionAssert(this->OCIStmtGetPieceInfo != NULL, _TSA("OCIStmtGetPieceInfo"));
	this->OCIStmtSetPieceInfo = (OCIStmtSetPieceInfo_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtSetPieceInfo");	SALibraryFunctionAssert(this->OCIStmtSetPieceInfo != NULL, _TSA("OCIStmtSetPieceInfo"));
	this->OCIStmtExecute = (OCIStmtExecute_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtExecute");	SALibraryFunctionAssert(this->OCIStmtExecute != NULL, _TSA("OCIStmtExecute"));
	this->OCIDefineByPos = (OCIDefineByPos_t)SALoadLibraryFunction(m_hLibrary, "OCIDefineByPos");	SALibraryFunctionAssert(this->OCIDefineByPos != NULL, _TSA("OCIDefineByPos"));
	this->OCIDefineObject = (OCIDefineObject_t)SALoadLibraryFunction(m_hLibrary, "OCIDefineObject");	SALibraryFunctionAssert(this->OCIDefineObject != NULL, _TSA("OCIDefineObject"));
	this->OCIDefineDynamic = (OCIDefineDynamic_t)SALoadLibraryFunction(m_hLibrary, "OCIDefineDynamic");	SALibraryFunctionAssert(this->OCIDefineDynamic != NULL, _TSA("OCIDefineDynamic"));
	this->OCIDefineArrayOfStruct = (OCIDefineArrayOfStruct_t)SALoadLibraryFunction(m_hLibrary, "OCIDefineArrayOfStruct");	SALibraryFunctionAssert(this->OCIDefineArrayOfStruct != NULL, _TSA("OCIDefineArrayOfStruct"));
	this->OCIStmtFetch = (OCIStmtFetch_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtFetch");	SALibraryFunctionAssert(this->OCIStmtFetch != NULL, _TSA("OCIStmtFetch"));
	this->OCIStmtGetBindInfo = (OCIStmtGetBindInfo_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtGetBindInfo");	SALibraryFunctionAssert(this->OCIStmtGetBindInfo != NULL, _TSA("OCIStmtGetBindInfo"));
	this->OCIDescribeAny = (OCIDescribeAny_t)SALoadLibraryFunction(m_hLibrary, "OCIDescribeAny");	SALibraryFunctionAssert(this->OCIDescribeAny != NULL, _TSA("OCIDescribeAny"));
	this->OCIParamGet = (OCIParamGet_t)SALoadLibraryFunction(m_hLibrary, "OCIParamGet");	SALibraryFunctionAssert(this->OCIParamGet != NULL, _TSA("OCIParamGet"));
	this->OCIParamSet = (OCIParamSet_t)SALoadLibraryFunction(m_hLibrary, "OCIParamSet");	SALibraryFunctionAssert(this->OCIParamSet != NULL, _TSA("OCIParamSet"));
	this->OCITransStart = (OCITransStart_t)SALoadLibraryFunction(m_hLibrary, "OCITransStart");	SALibraryFunctionAssert(this->OCITransStart != NULL, _TSA("OCITransStart"));
	this->OCITransDetach = (OCITransDetach_t)SALoadLibraryFunction(m_hLibrary, "OCITransDetach");	SALibraryFunctionAssert(this->OCITransDetach != NULL, _TSA("OCITransDetach"));
	this->OCITransCommit = (OCITransCommit_t)SALoadLibraryFunction(m_hLibrary, "OCITransCommit");	SALibraryFunctionAssert(this->OCITransCommit != NULL, _TSA("OCITransCommit"));
	this->OCITransRollback = (OCITransRollback_t)SALoadLibraryFunction(m_hLibrary, "OCITransRollback");	SALibraryFunctionAssert(this->OCITransRollback != NULL, _TSA("OCITransRollback"));
	this->OCITransPrepare = (OCITransPrepare_t)SALoadLibraryFunction(m_hLibrary, "OCITransPrepare");	SALibraryFunctionAssert(this->OCITransPrepare != NULL, _TSA("OCITransPrepare"));
	this->OCITransForget = (OCITransForget_t)SALoadLibraryFunction(m_hLibrary, "OCITransForget");	SALibraryFunctionAssert(this->OCITransForget != NULL, _TSA("OCITransForget"));
	this->OCIErrorGet = (OCIErrorGet_t)SALoadLibraryFunction(m_hLibrary, "OCIErrorGet");	SALibraryFunctionAssert(this->OCIErrorGet != NULL, _TSA("OCIErrorGet"));
	this->OCILobAppend = (OCILobAppend_t)SALoadLibraryFunction(m_hLibrary, "OCILobAppend");	SALibraryFunctionAssert(this->OCILobAppend != NULL, _TSA("OCILobAppend"));
	this->OCILobAssign = (OCILobAssign_t)SALoadLibraryFunction(m_hLibrary, "OCILobAssign");	SALibraryFunctionAssert(this->OCILobAssign != NULL, _TSA("OCILobAssign"));
	this->OCILobCharSetForm = (OCILobCharSetForm_t)SALoadLibraryFunction(m_hLibrary, "OCILobCharSetForm");	SALibraryFunctionAssert(this->OCILobCharSetForm != NULL, _TSA("OCILobCharSetForm"));
	this->OCILobCharSetId = (OCILobCharSetId_t)SALoadLibraryFunction(m_hLibrary, "OCILobCharSetId");	SALibraryFunctionAssert(this->OCILobCharSetId != NULL, _TSA("OCILobCharSetId"));
	this->OCILobCopy = (OCILobCopy_t)SALoadLibraryFunction(m_hLibrary, "OCILobCopy");	SALibraryFunctionAssert(this->OCILobCopy != NULL, _TSA("OCILobCopy"));
	this->OCILobDisableBuffering = (OCILobDisableBuffering_t)SALoadLibraryFunction(m_hLibrary, "OCILobDisableBuffering");	SALibraryFunctionAssert(this->OCILobDisableBuffering != NULL, _TSA("OCILobDisableBuffering"));
	this->OCILobEnableBuffering = (OCILobEnableBuffering_t)SALoadLibraryFunction(m_hLibrary, "OCILobEnableBuffering");	SALibraryFunctionAssert(this->OCILobEnableBuffering != NULL, _TSA("OCILobEnableBuffering"));
	this->OCILobErase = (OCILobErase_t)SALoadLibraryFunction(m_hLibrary, "OCILobErase");	SALibraryFunctionAssert(this->OCILobErase != NULL, _TSA("OCILobErase"));
	this->OCILobClose = (OCILobClose_t)SALoadLibraryFunction(m_hLibrary, "OCILobClose");	SALibraryFunctionAssert(this->OCILobClose != NULL, _TSA("OCILobClose"));
	this->OCILobFileClose = (OCILobFileClose_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileClose");	SALibraryFunctionAssert(this->OCILobFileClose != NULL, _TSA("OCILobFileClose"));
	this->OCILobFileCloseAll = (OCILobFileCloseAll_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileCloseAll");	SALibraryFunctionAssert(this->OCILobFileCloseAll != NULL, _TSA("OCILobFileCloseAll"));
	this->OCILobFileExists = (OCILobFileExists_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileExists");	SALibraryFunctionAssert(this->OCILobFileExists != NULL, _TSA("OCILobFileExists"));
	this->OCILobFileGetName = (OCILobFileGetName_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileGetName");	SALibraryFunctionAssert(this->OCILobFileGetName != NULL, _TSA("OCILobFileGetName"));
	this->OCILobFileIsOpen = (OCILobFileIsOpen_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileIsOpen");	SALibraryFunctionAssert(this->OCILobFileIsOpen != NULL, _TSA("OCILobFileIsOpen"));
	this->OCILobFileOpen = (OCILobFileOpen_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileOpen");	SALibraryFunctionAssert(this->OCILobFileOpen != NULL, _TSA("OCILobFileOpen"));
	this->OCILobFileSetName = (OCILobFileSetName_t)SALoadLibraryFunction(m_hLibrary, "OCILobFileSetName");	SALibraryFunctionAssert(this->OCILobFileSetName != NULL, _TSA("OCILobFileSetName"));
	this->OCILobFlushBuffer = (OCILobFlushBuffer_t)SALoadLibraryFunction(m_hLibrary, "OCILobFlushBuffer");	SALibraryFunctionAssert(this->OCILobFlushBuffer != NULL, _TSA("OCILobFlushBuffer"));
	this->OCILobGetLength = (OCILobGetLength_t)SALoadLibraryFunction(m_hLibrary, "OCILobGetLength");	SALibraryFunctionAssert(this->OCILobGetLength != NULL, _TSA("OCILobGetLength"));
	this->OCILobGetLength2 = (OCILobGetLength2_t)SALoadLibraryFunction(m_hLibrary, "OCILobGetLength2"); //SALibraryFunctionAssert(this->OCILobGetLength != NULL, _TSA("OCILobGetLength"));
	this->OCILobIsEqual = (OCILobIsEqual_t)SALoadLibraryFunction(m_hLibrary, "OCILobIsEqual");	SALibraryFunctionAssert(this->OCILobIsEqual != NULL, _TSA("OCILobIsEqual"));
	this->OCILobLoadFromFile = (OCILobLoadFromFile_t)SALoadLibraryFunction(m_hLibrary, "OCILobLoadFromFile");	SALibraryFunctionAssert(this->OCILobLoadFromFile != NULL, _TSA("OCILobLoadFromFile"));
	this->OCILobLocatorIsInit = (OCILobLocatorIsInit_t)SALoadLibraryFunction(m_hLibrary, "OCILobLocatorIsInit");	SALibraryFunctionAssert(this->OCILobLocatorIsInit != NULL, _TSA("OCILobLocatorIsInit"));
	this->OCILobRead = (OCILobRead_t)SALoadLibraryFunction(m_hLibrary, "OCILobRead");	SALibraryFunctionAssert(this->OCILobRead != NULL, _TSA("OCILobRead"));
	this->OCILobRead2 = (OCILobRead2_t)SALoadLibraryFunction(m_hLibrary, "OCILobRead2");	// SALibraryFunctionAssert(this->OCILobRead2 != NULL, _TSA("OCILobRead2"));
	this->OCILobTrim = (OCILobTrim_t)SALoadLibraryFunction(m_hLibrary, "OCILobTrim");	SALibraryFunctionAssert(this->OCILobTrim != NULL, _TSA("OCILobTrim"));
	this->OCILobWrite = (OCILobWrite_t)SALoadLibraryFunction(m_hLibrary, "OCILobWrite");	SALibraryFunctionAssert(this->OCILobWrite != NULL, _TSA("OCILobWrite"));
	this->OCILobWrite2 = (OCILobWrite2_t)SALoadLibraryFunction(m_hLibrary, "OCILobWrite2");	// SALibraryFunctionAssert(this->OCILobWrite2 != NULL, _TSA("OCILobWrite2"));
	this->OCIBreak = (OCIBreak_t)SALoadLibraryFunction(m_hLibrary, "OCIBreak");	SALibraryFunctionAssert(this->OCIBreak != NULL, _TSA("OCIBreak"));
	this->OCIReset = (OCIReset_t)SALoadLibraryFunction(m_hLibrary, "OCIReset");	// SALibraryFunctionAssert(this->OCIReset != NULL, _TSA("OCIReset"));
	this->OCIServerVersion = (OCIServerVersion_t)SALoadLibraryFunction(m_hLibrary, "OCIServerVersion");	SALibraryFunctionAssert(this->OCIServerVersion != NULL, _TSA("OCIServerVersion"));
	this->OCIAttrGet = (OCIAttrGet_t)SALoadLibraryFunction(m_hLibrary, "OCIAttrGet");	SALibraryFunctionAssert(this->OCIAttrGet != NULL, _TSA("OCIAttrGet"));
	this->OCIAttrSet = (OCIAttrSet_t)SALoadLibraryFunction(m_hLibrary, "OCIAttrSet");	SALibraryFunctionAssert(this->OCIAttrSet != NULL, _TSA("OCIAttrSet"));
	this->OCISvcCtxToLda = (OCISvcCtxToLda_t)SALoadLibraryFunction(m_hLibrary, "OCISvcCtxToLda");	SALibraryFunctionAssert(this->OCISvcCtxToLda != NULL, _TSA("OCISvcCtxToLda"));
	this->OCILdaToSvcCtx = (OCILdaToSvcCtx_t)SALoadLibraryFunction(m_hLibrary, "OCILdaToSvcCtx");	SALibraryFunctionAssert(this->OCILdaToSvcCtx != NULL, _TSA("OCILdaToSvcCtx"));
	this->OCIResultSetToStmt = (OCIResultSetToStmt_t)SALoadLibraryFunction(m_hLibrary, "OCIResultSetToStmt");	SALibraryFunctionAssert(this->OCIResultSetToStmt != NULL, _TSA("OCIResultSetToStmt"));

	// 8.1.x (8i) calls
	this->OCIEnvCreate = (OCIEnvCreate_t)SALoadLibraryFunction(m_hLibrary, "OCIEnvCreate");
	this->OCIEnvNlsCreate = (OCIEnvNlsCreate_t)SALoadLibraryFunction(m_hLibrary, "OCIEnvNlsCreate");
	this->OCIDurationBegin = (OCIDurationBegin_t)SALoadLibraryFunction(m_hLibrary, "OCIDurationBegin");
	this->OCIDurationEnd = (OCIDurationEnd_t)SALoadLibraryFunction(m_hLibrary, "OCIDurationEnd");
	this->OCILobCreateTemporary = (OCILobCreateTemporary_t)SALoadLibraryFunction(m_hLibrary, "OCILobCreateTemporary");
	this->OCILobFreeTemporary = (OCILobFreeTemporary_t)SALoadLibraryFunction(m_hLibrary, "OCILobFreeTemporary");
	this->OCILobIsTemporary = (OCILobIsTemporary_t)SALoadLibraryFunction(m_hLibrary, "OCILobIsTemporary");

	this->OCIAQEnq = (OCIAQEnq_t)SALoadLibraryFunction(m_hLibrary, "OCIAQEnq");
	this->OCIAQDeq = (OCIAQDeq_t)SALoadLibraryFunction(m_hLibrary, "OCIAQDeq");
	this->OCIAQListen = (OCIAQListen_t)SALoadLibraryFunction(m_hLibrary, "OCIAQListen");
	this->OCISubscriptionRegister = (OCISubscriptionRegister_t)SALoadLibraryFunction(m_hLibrary, "OCISubscriptionRegister");
	this->OCISubscriptionPost = (OCISubscriptionPost_t)SALoadLibraryFunction(m_hLibrary, "OCISubscriptionPost");
	this->OCISubscriptionUnRegister = (OCISubscriptionUnRegister_t)SALoadLibraryFunction(m_hLibrary, "OCISubscriptionUnRegister");
	this->OCISubscriptionDisable = (OCISubscriptionDisable_t)SALoadLibraryFunction(m_hLibrary, "OCISubscriptionDisable");
	this->OCISubscriptionEnable = (OCISubscriptionEnable_t)SALoadLibraryFunction(m_hLibrary, "OCISubscriptionEnable");

	this->OCIDateTimeConstruct = (OCIDateTimeConstruct_t)SALoadLibraryFunction(m_hLibrary, "OCIDateTimeConstruct");
	this->OCIDateTimeGetDate = (OCIDateTimeGetDate_t)SALoadLibraryFunction(m_hLibrary, "OCIDateTimeGetDate");
	this->OCIDateTimeGetTime = (OCIDateTimeGetTime_t)SALoadLibraryFunction(m_hLibrary, "OCIDateTimeGetTime");
	this->OCIDateTimeGetTimeZoneOffset = (OCIDateTimeGetTimeZoneOffset_t)SALoadLibraryFunction(m_hLibrary, "OCIDateTimeGetTimeZoneOffset");

	this->OCINlsNumericInfoGet = (OCINlsNumericInfoGet_t)SALoadLibraryFunction(m_hLibrary, "OCINlsNumericInfoGet");

	this->OCIStmtFetch2 = (OCIStmtFetch2_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtFetch2");

	this->OCIStmtGetNextResult = (OCIStmtGetNextResult_t)SALoadLibraryFunction(m_hLibrary, "OCIStmtGetNextResult");

	this->OCIConnectionPoolCreate = (OCIConnectionPoolCreate_t)SALoadLibraryFunction(m_hLibrary, "OCIConnectionPoolCreate");
	this->OCIConnectionPoolDestroy = (OCIConnectionPoolDestroy_t)SALoadLibraryFunction(m_hLibrary, "OCIConnectionPoolDestroy");

    // Session Pooling
	this->OCISessionPoolCreate = (OCISessionPoolCreate_t)SALoadLibraryFunction(m_hLibrary, "OCISessionPoolCreate");
	this->OCISessionPoolDestroy = (OCISessionPoolDestroy_t)SALoadLibraryFunction(m_hLibrary, "OCISessionPoolDestroy");
	this->OCISessionGet = (OCISessionGet_t)SALoadLibraryFunction(m_hLibrary, "OCISessionGet");
	this->OCISessionRelease = (OCISessionRelease_t)SALoadLibraryFunction(m_hLibrary, "OCISessionRelease");

	// Direct Path
	this->OCIDirPathAbort = (OCIDirPathAbort_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathAbort");
	this->OCIDirPathDataSave = (OCIDirPathDataSave_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathDataSave");
	this->OCIDirPathFinish = (OCIDirPathFinish_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathFinish");
	this->OCIDirPathFlushRow = (OCIDirPathFlushRow_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathFlushRow");
	this->OCIDirPathPrepare = (OCIDirPathPrepare_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathPrepare");
	this->OCIDirPathLoadStream = (OCIDirPathLoadStream_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathLoadStream");
	this->OCIDirPathColArrayEntryGet = (OCIDirPathColArrayEntryGet_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathColArrayEntryGet");
	this->OCIDirPathColArrayEntrySet = (OCIDirPathColArrayEntrySet_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathColArrayEntrySet");
	this->OCIDirPathColArrayRowGet = (OCIDirPathColArrayRowGet_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathColArrayRowGet");
	this->OCIDirPathColArrayReset = (OCIDirPathColArrayReset_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathColArrayReset");
	this->OCIDirPathColArrayToStream = (OCIDirPathColArrayToStream_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathColArrayToStream");
	this->OCIDirPathStreamReset = (OCIDirPathStreamReset_t)SALoadLibraryFunction(m_hLibrary, "OCIDirPathStreamReset");
}

/*virtual */
void oraAPI::InitializeClient(const SAOptions* pOptions)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (!m_hLibrary)
	{
		SAString sErrorMessage, sLibName, sLibsList = pOptions->Option(_TSA("OCI8.LIBS"));
		if (0 == sLibsList.CompareNoCase(_TSA("STATIC")))
		{
			LoadStaticAPI();

			m_hLibrary = SQLAPI_STATIC_LIB_HANDLE;
		}
		else
		{
			if (sLibsList.IsEmpty())
				sLibsList = g_sORA8DLLNames;

			// load Oracle OCI8 API library
			m_hLibrary = SALoadLibraryFromList(sLibsList, sErrorMessage, sLibName,
#if defined(SQLAPI_AIX)
				RTLD_LAZY | RTLD_GLOBAL);
#elif defined(SQLAPI_SOLARIS)
				RTLD_NOW | RTLD_LOCAL | RTLD_GROUP);
#elif defined(SQLAPI_LINUX)
				RTLD_LAZY | RTLD_DEEPBIND);
#else
				RTLD_LAZY);
#endif
			if (!m_hLibrary)
				throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, (const SAChar*)sErrorMessage);

#ifdef SQLAPI_WINDOWS
			try
			{
				m_nORA8DLLVersionLoaded = SAGetFileVersionFromString(sLibName);
			}
			catch (SAException&)
			{
				// DO NOTHING!
			}
#endif

			LoadAPI();
		}

		if (this->OCIEnvCreate == NULL)	// use 8.0.x method of initialization
			this->OCIInitialize(OCI_THREADED | OCI_OBJECT, NULL, NULL, NULL, NULL);
		// else - in 8.1.x and higher OCIEnvCreate initializes and creates environment in one call
	}

	if (!m_pOCIEnv)
		InitEnv(pOptions);
}

void oraAPI::UnInitializeClient(const SAPI* pSAPI, const SAOptions* /*pOptions*/)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (NULL != m_pOCIEnv)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		SAFreeLibrary(m_hLibrary);
		m_hLibrary = NULL;
	}
}

oraAPI::oraAPI()
{
	m_hLibrary = NULL;

	ResetAPI();
}

/*virtual */
long oraAPI::GetClientVersion() const
{
	return m_nORA8DLLVersionLoaded;
}

void oraAPI::ResetAPI()
{
#ifdef SA_UNICODE
	m_bUseUCS2 = true;
#endif

	m_pOCIEnv = NULL;

	m_nORA8DLLVersionLoaded = 0l;

	// 8.0.x calls
	this->OCIInitialize = NULL;
	this->OCIHandleAlloc = NULL;
	this->OCIHandleFree = NULL;
	this->OCIDescriptorAlloc = NULL;
	this->OCIDescriptorFree = NULL;
	this->OCIEnvInit = NULL;
	this->OCIServerAttach = NULL;
	this->OCIServerDetach = NULL;
	this->OCISessionBegin = NULL;
	this->OCISessionEnd = NULL;
	this->OCILogon = NULL;
	this->OCILogoff = NULL;
	this->OCIPasswordChange = NULL;
	this->OCIStmtPrepare = NULL;
	this->OCIStmtPrepare2 = NULL;
	this->OCIStmtRelease = NULL;
	this->OCIBindByPos = NULL;
	this->OCIBindByName = NULL;
	this->OCIBindObject = NULL;
	this->OCIBindDynamic = NULL;
	this->OCIBindArrayOfStruct = NULL;
	this->OCIStmtGetPieceInfo = NULL;
	this->OCIStmtSetPieceInfo = NULL;
	this->OCIStmtExecute = NULL;
	this->OCIDefineByPos = NULL;
	this->OCIDefineObject = NULL;
	this->OCIDefineDynamic = NULL;
	this->OCIDefineArrayOfStruct = NULL;
	this->OCIStmtFetch = NULL;
	this->OCIStmtGetBindInfo = NULL;
	this->OCIDescribeAny = NULL;
	this->OCIParamGet = NULL;
	this->OCIParamSet = NULL;
	this->OCITransStart = NULL;
	this->OCITransDetach = NULL;
	this->OCITransCommit = NULL;
	this->OCITransRollback = NULL;
	this->OCITransPrepare = NULL;
	this->OCITransForget = NULL;
	this->OCIErrorGet = NULL;
	this->OCILobAppend = NULL;
	this->OCILobAssign = NULL;
	this->OCILobCharSetForm = NULL;
	this->OCILobCharSetId = NULL;
	this->OCILobCopy = NULL;
	this->OCILobDisableBuffering = NULL;
	this->OCILobEnableBuffering = NULL;
	this->OCILobErase = NULL;
	this->OCILobFileClose = NULL;
	this->OCILobFileCloseAll = NULL;
	this->OCILobFileExists = NULL;
	this->OCILobFileGetName = NULL;
	this->OCILobFileIsOpen = NULL;
	this->OCILobFileOpen = NULL;
	this->OCILobFileSetName = NULL;
	this->OCILobFlushBuffer = NULL;
	this->OCILobGetLength = NULL;
	this->OCILobGetLength2 = NULL;
	this->OCILobIsEqual = NULL;
	this->OCILobLoadFromFile = NULL;
	this->OCILobLocatorIsInit = NULL;
	this->OCILobRead = NULL;
	this->OCILobRead2 = NULL;
	this->OCILobTrim = NULL;
	this->OCILobWrite = NULL;
	this->OCILobWrite2 = NULL;
	this->OCIBreak = NULL;
	this->OCIReset = NULL;
	this->OCIServerVersion = NULL;
	this->OCIAttrGet = NULL;
	this->OCIAttrSet = NULL;
	this->OCISvcCtxToLda = NULL;
	this->OCILdaToSvcCtx = NULL;
	this->OCIResultSetToStmt = NULL;

	// 8.1.x (8i) calls
	this->OCIEnvCreate = NULL;
	this->OCIEnvNlsCreate = NULL;
	this->OCIDurationBegin = NULL;
	this->OCIDurationEnd = NULL;
	this->OCILobCreateTemporary = NULL;
	this->OCILobFreeTemporary = NULL;
	this->OCILobIsTemporary = NULL;

	this->OCIAQEnq = NULL;
	this->OCIAQDeq = NULL;
	this->OCIAQListen = NULL;
	this->OCISubscriptionRegister = NULL;
	this->OCISubscriptionPost = NULL;
	this->OCISubscriptionUnRegister = NULL;
	this->OCISubscriptionDisable = NULL;
	this->OCISubscriptionEnable = NULL;

	this->OCIDateTimeConstruct = NULL;
	this->OCIDateTimeGetDate = NULL;
	this->OCIDateTimeGetTime = NULL;
	this->OCIDateTimeGetTimeZoneOffset = NULL;

	this->OCINlsNumericInfoGet = NULL;

	this->OCIStmtFetch2 = NULL;

	this->OCIStmtGetNextResult = NULL;

	this->OCIConnectionPoolCreate = NULL;
	this->OCIConnectionPoolDestroy = NULL;

    // Session Pooling
    this->OCISessionPoolCreate = NULL;
    this->OCISessionPoolDestroy = NULL;
    this->OCISessionGet = NULL;
    this->OCISessionRelease = NULL;

	// Direct Path
	this->OCIDirPathAbort = NULL;
	this->OCIDirPathDataSave = NULL;
	this->OCIDirPathFinish = NULL;
	this->OCIDirPathFlushRow = NULL;
	this->OCIDirPathPrepare = NULL;
	this->OCIDirPathLoadStream = NULL;
	this->OCIDirPathColArrayEntryGet = NULL;
	this->OCIDirPathColArrayEntrySet = NULL;
	this->OCIDirPathColArrayRowGet = NULL;
	this->OCIDirPathColArrayReset = NULL;
	this->OCIDirPathColArrayToStream = NULL;
	this->OCIDirPathStreamReset = NULL;
}

void oraAPI::LoadStaticAPI()
{
#ifdef SA_STATIC_ORACLE
	// 8.0.x calls
	this->OCIInitialize = ::OCIInitialize;
	this->OCIHandleAlloc = ::OCIHandleAlloc;
	this->OCIHandleFree = ::OCIHandleFree;
	this->OCIDescriptorAlloc = ::OCIDescriptorAlloc;
	this->OCIDescriptorFree = ::OCIDescriptorFree;
	this->OCIEnvInit = ::OCIEnvInit;
	this->OCIServerAttach = ::OCIServerAttach;
	this->OCIServerDetach = ::OCIServerDetach;
	this->OCISessionBegin = ::OCISessionBegin;
	this->OCISessionEnd = ::OCISessionEnd;
	this->OCILogon = ::OCILogon;
	this->OCILogoff = ::OCILogoff;
	this->OCIPasswordChange = ::OCIPasswordChange;
	this->OCIStmtPrepare = ::OCIStmtPrepare;
	// comment OCIStmtPrepare2/OCIStmtRelease out if OCI library is old
	this->OCIStmtPrepare2 = ::OCIStmtPrepare2;
	this->OCIStmtRelease = ::OCIStmtRelease;
	this->OCIBindByPos = ::OCIBindByPos;
	this->OCIBindByName = ::OCIBindByName;
	this->OCIBindObject = ::OCIBindObject;
	this->OCIBindDynamic = ::OCIBindDynamic;
	this->OCIBindArrayOfStruct = ::OCIBindArrayOfStruct;
	this->OCIStmtGetPieceInfo = ::OCIStmtGetPieceInfo;
	this->OCIStmtSetPieceInfo = ::OCIStmtSetPieceInfo;
	this->OCIStmtExecute = ::OCIStmtExecute;
	this->OCIDefineByPos = ::OCIDefineByPos;
	this->OCIDefineObject = ::OCIDefineObject;
	this->OCIDefineDynamic = ::OCIDefineDynamic;
	this->OCIDefineArrayOfStruct = ::OCIDefineArrayOfStruct;
	this->OCIStmtFetch = ::OCIStmtFetch;
	this->OCIStmtGetBindInfo = ::OCIStmtGetBindInfo;
	this->OCIDescribeAny = ::OCIDescribeAny;
	this->OCIParamGet = ::OCIParamGet;
	this->OCIParamSet = ::OCIParamSet;
	this->OCITransStart = ::OCITransStart;
	this->OCITransDetach = ::OCITransDetach;
	this->OCITransCommit = ::OCITransCommit;
	this->OCITransRollback = ::OCITransRollback;
	this->OCITransPrepare = ::OCITransPrepare;
	this->OCITransForget = ::OCITransForget;
	this->OCIErrorGet = ::OCIErrorGet;
	this->OCILobAppend = ::OCILobAppend;
	this->OCILobAssign = ::OCILobAssign;
	this->OCILobCharSetForm = ::OCILobCharSetForm;
	this->OCILobCharSetId = ::OCILobCharSetId;
	this->OCILobCopy = ::OCILobCopy;
	this->OCILobDisableBuffering = ::OCILobDisableBuffering;
	this->OCILobEnableBuffering = ::OCILobEnableBuffering;
	this->OCILobErase = ::OCILobErase;
	this->OCILobClose = ::OCILobClose;
	this->OCILobFileClose = ::OCILobFileClose;
	this->OCILobFileCloseAll = ::OCILobFileCloseAll;
	this->OCILobFileExists = ::OCILobFileExists;
	this->OCILobFileGetName = ::OCILobFileGetName;
	this->OCILobFileIsOpen = ::OCILobFileIsOpen;
	this->OCILobFileOpen = ::OCILobFileOpen;
	this->OCILobFileSetName = ::OCILobFileSetName;
	this->OCILobFlushBuffer = ::OCILobFlushBuffer;
	this->OCILobGetLength = ::OCILobGetLength;
	// comment OCILobGetLength2 out if OCI library is old
	this->OCILobGetLength2 = ::OCILobGetLength2;
	this->OCILobIsEqual = ::OCILobIsEqual;
	this->OCILobLoadFromFile = ::OCILobLoadFromFile;
	this->OCILobLocatorIsInit = ::OCILobLocatorIsInit;
	this->OCILobRead = ::OCILobRead;
	// comment OCILobRead2 out if OCI library is old
	this->OCILobRead2 = ::OCILobRead2;
	this->OCILobTrim = ::OCILobTrim;
	this->OCILobWrite = ::OCILobWrite;
	//this->OCILobWrite2 = ::OCILobWrite2;
	this->OCIBreak = ::OCIBreak;
	this->OCIReset = ::OCIReset;
	this->OCIServerVersion = ::OCIServerVersion;
	this->OCIAttrGet = ::OCIAttrGet;
	this->OCIAttrSet = ::OCIAttrSet;
	this->OCISvcCtxToLda = ::OCISvcCtxToLda;
	this->OCILdaToSvcCtx = ::OCILdaToSvcCtx;
	this->OCIResultSetToStmt = ::OCIResultSetToStmt;

	// 8.1.x (8i) calls
	this->OCIEnvCreate = ::OCIEnvCreate;
#ifdef SA_UNICODE
	this->OCIEnvNlsCreate = ::OCIEnvNlsCreate;
#endif
	this->OCIDurationBegin = ::OCIDurationBegin;
	this->OCIDurationEnd = ::OCIDurationEnd;
	this->OCILobCreateTemporary = ::OCILobCreateTemporary;
	this->OCILobFreeTemporary = ::OCILobFreeTemporary;
	this->OCILobIsTemporary = ::OCILobIsTemporary;

	this->OCIAQEnq = ::OCIAQEnq;
	this->OCIAQDeq = ::OCIAQDeq;
	this->OCIAQListen = ::OCIAQListen;
	this->OCISubscriptionRegister = ::OCISubscriptionRegister;
	this->OCISubscriptionPost = ::OCISubscriptionPost;
	this->OCISubscriptionUnRegister = ::OCISubscriptionUnRegister;
	this->OCISubscriptionDisable = ::OCISubscriptionDisable;
	this->OCISubscriptionEnable = ::OCISubscriptionEnable;

	this->OCIDateTimeConstruct = ::OCIDateTimeConstruct;
	this->OCIDateTimeGetDate = ::OCIDateTimeGetDate;
	this->OCIDateTimeGetTime = ::OCIDateTimeGetTime;
	this->OCIDateTimeGetTimeZoneOffset = ::OCIDateTimeGetTimeZoneOffset;

	this->OCINlsNumericInfoGet = ::OCINlsNumericInfoGet;

	this->OCIStmtFetch2 = ::OCIStmtFetch2;

	this->OCIStmtGetNextResult = ::OCIStmtGetNextResult;

	this->OCIConnectionPoolCreate = ::OCIConnectionPoolCreate;
	this->OCIConnectionPoolDestroy = ::OCIConnectionPoolDestroy;

    // Session Pooling
    this->OCISessionPoolCreate = ::OCISessionPoolCreate;
    this->OCISessionPoolDestroy = ::OCISessionPoolDestroy;
    this->OCISessionGet = ::OCISessionGet;
    this->OCISessionRelease = ::OCISessionRelease;

	// Direct Path
	this->OCIDirPathAbort = ::OCIDirPathAbort;
	this->OCIDirPathDataSave = ::OCIDirPathDataSave;
	this->OCIDirPathFinish = ::OCIDirPathFinish;
	this->OCIDirPathFlushRow = ::OCIDirPathFlushRow;
	this->OCIDirPathPrepare = ::OCIDirPathPrepare;
	this->OCIDirPathLoadStream = ::OCIDirPathLoadStream;
	this->OCIDirPathColArrayEntryGet = ::OCIDirPathColArrayEntryGet;
	this->OCIDirPathColArrayEntrySet = ::OCIDirPathColArrayEntrySet;
	this->OCIDirPathColArrayRowGet = ::OCIDirPathColArrayRowGet;
	this->OCIDirPathColArrayReset = ::OCIDirPathColArrayReset;
	this->OCIDirPathColArrayToStream = ::OCIDirPathColArrayToStream;
	this->OCIDirPathStreamReset = ::OCIDirPathStreamReset;
#else
	throw SAException(SA_Library_Error, SA_Library_Error_LoadLibraryFails, -1, IDS_LOAD_LIBRARY_FAILS, IDS_LOAD_STATIC_LIBRARY_ERROR);
#endif // SA_STATIC_ORACLE
}

void oraAPI::InitEnv(const SAOptions* pOptions)
{
	assert(m_pOCIEnv == NULL);

	if (this->OCIEnvCreate == NULL) // use 8.0.x method of initialization
	{
		if (OCI_SUCCESS != this->OCIEnvInit(&m_pOCIEnv, OCI_DEFAULT, 0, (dvoid**)0))
		{
			m_pOCIEnv = NULL;
			throw SAException(SA_Library_Error, SA_Library_Error_ClientInitFails, -1, _TSA("OCIEnvInit != OCI_SUCCESS"));
		}

#ifdef SA_UNICODE
		m_bUseUCS2 = false;
#endif
	}
	else
	{
		ub2 charset = OCI_DEFAULT;
		SAString s;

#ifdef SA_UNICODE
		s = pOptions->Option(_TSA("UseUCS2"));
		if (NULL == this->OCIEnvNlsCreate ||
			0 == s.CompareNoCase(_TSA("No")) ||
			0 == s.CompareNoCase(_TSA("False")) ||
			0 == s.CompareNoCase(_TSA("0")))
			m_bUseUCS2 = false;
		else
			charset = OCI_UCS2ID;

		if (!m_bUseUCS2)
#endif
		{
			s = pOptions->Option(_TSA("NLS_CHAR"));
			charset = GetCharsetId(s);
		}

		if (OCI_SUCCESS != this->OCIEnvNlsCreate(&m_pOCIEnv,
			OCI_THREADED | OCI_OBJECT, NULL, NULL, NULL, NULL, 0,
			(dvoid**)0, charset, charset))
		{
			m_pOCIEnv = NULL;
			throw SAException(SA_Library_Error, SA_Library_Error_ClientInitFails, -1, _TSA("OCIEnvNlsCreate != OCI_SUCCESS"));
		}

	}

	assert(m_pOCIEnv != NULL);
}

void oraAPI::UnInitEnv()
{
	assert(m_pOCIEnv != NULL);

	connecionPools.Close(*this);

	sessionPools.Close(*this);

	this->OCIHandleFree(m_pOCIEnv, OCI_HTYPE_ENV);
	m_pOCIEnv = NULL;
}

#ifdef SA_UNICODE
bool oraAPI::UseUCS2()
{
	return m_bUseUCS2;
}
#endif

ub2 oraAPI::GetCharsetId(const SAString& sCharset)
{
	ub2 charset = OCI_DEFAULT;
	if (sCharset.IsEmpty())
		return charset;

	static const struct
	{
		const SAChar* sOCI_ATTR_CHARSET_ID_Name;
		ub2 ubOCI_ATTR_CHARSET_ID_Code;
	} ids[] =
	{
		{ _TSA("DefaultCharSet"), 0 },
		{ _TSA("US7ASCII"), 1 },
		{ _TSA("WE8DEC"), 2 },
		{ _TSA("WE8HP"), 3 },
		{ _TSA("US8PC437"), 4 },
		{ _TSA("WE8EBCDIC37"), 5 },
		{ _TSA("WE8EBCDIC500"), 6 },
		{ _TSA("WE8EBCDIC1140"), 7 },
		{ _TSA("WE8EBCDIC285"), 8 },
		{ _TSA("WE8EBCDIC1146"), 9 },
		{ _TSA("WE8PC850"), 10 },
		{ _TSA("D7DEC"), 11 },
		{ _TSA("F7DEC"), 12 },
		{ _TSA("S7DEC"), 13 },
		{ _TSA("E7DEC"), 14 },
		{ _TSA("SF7ASCII"), 15 },
		{ _TSA("NDK7DEC"), 16 },
		{ _TSA("I7DEC"), 17 },
		{ _TSA("NL7DEC"), 18 },
		{ _TSA("CH7DEC"), 19 },
		{ _TSA("YUG7ASCII"), 20 },
		{ _TSA("SF7DEC"), 21 },
		{ _TSA("TR7DEC"), 22 },
		{ _TSA("IW7IS960"), 23 },
		{ _TSA("IN8ISCII"), 25 },
		{ _TSA("WE8EBCDIC1148"), 27 },
		{ _TSA("WE8PC858"), 28 },
		{ _TSA("WE8ISO8859P1"), 31 },
		{ _TSA("EE8ISO8859P2"), 32 },
		{ _TSA("SE8ISO8859P3"), 33 },
		{ _TSA("NEE8ISO8859P4"), 34 },
		{ _TSA("CL8ISO8859P5"), 35 },
		{ _TSA("AR8ISO8859P6"), 36 },
		{ _TSA("EL8ISO8859P7"), 37 },
		{ _TSA("IW8ISO8859P8"), 38 },
		{ _TSA("WE8ISO8859P9"), 39 },
		{ _TSA("NE8ISO8859P10"), 40 },
		{ _TSA("TH8TISASCII"), 41 },
		{ _TSA("TH8TISEBCDIC"), 42 },
		{ _TSA("BN8BSCII"), 43 },
		{ _TSA("VN8VN3"), 44 },
		{ _TSA("VN8MSWIN1258"), 45 },
		{ _TSA("WE8ISO8859P15"), 46 },
		{ _TSA("WE8NEXTSTEP"), 50 },
		{ _TSA("AR8ASMO708PLUS"), 61 },
		{ _TSA("AR8EBCDICX"), 70 },
		{ _TSA("AR8XBASIC"), 72 },
		{ _TSA("EL8DEC"), 81 },
		{ _TSA("TR8DEC"), 82 },
		{ _TSA("WE8EBCDIC37C"), 90 },
		{ _TSA("WE8EBCDIC500C"), 91 },
		{ _TSA("IW8EBCDIC424"), 92 },
		{ _TSA("TR8EBCDIC1026"), 93 },
		{ _TSA("WE8EBCDIC871"), 94 },
		{ _TSA("WE8EBCDIC284"), 95 },
		{ _TSA("WE8EBCDIC1047"), 96 },
		{ _TSA("WE8EBCDIC1140C"), 97 },
		{ _TSA("WE8EBCDIC1145"), 98 },
		{ _TSA("WE8EBCDIC1148C"), 99 },
		{ _TSA("EEC8EUROASCI"), 110 },
		{ _TSA("EEC8EUROPA3"), 113 },
		{ _TSA("LA8PASSPORT"), 114 },
		{ _TSA("BG8PC437S"), 140 },
		{ _TSA("EE8PC852"), 150 },
		{ _TSA("RU8PC866"), 152 },
		{ _TSA("RU8BESTA"), 153 },
		{ _TSA("IW8PC1507"), 154 },
		{ _TSA("RU8PC855"), 155 },
		{ _TSA("TR8PC857"), 156 },
		{ _TSA("CL8MACCYRILLIC"), 158 },
		{ _TSA("CL8MACCYRILLICS"), 159 },
		{ _TSA("WE8PC860"), 160 },
		{ _TSA("IS8PC861"), 161 },
		{ _TSA("EE8MACCES"), 162 },
		{ _TSA("EE8MACCROATIANS"), 163 },
		{ _TSA("TR8MACTURKISHS"), 164 },
		{ _TSA("IS8MACICELANDICS"), 165 },
		{ _TSA("EL8MACGREEKS"), 166 },
		{ _TSA("IW8MACHEBREWS"), 167 },
		{ _TSA("EE8MSWIN1250"), 170 },
		{ _TSA("CL8MSWIN1251"), 171 },
		{ _TSA("ET8MSWIN923"), 172 },
		{ _TSA("BG8MSWIN"), 173 },
		{ _TSA("EL8MSWIN1253"), 174 },
		{ _TSA("IW8MSWIN1255"), 175 },
		{ _TSA("LT8MSWIN921"), 176 },
		{ _TSA("TR8MSWIN1254"), 177 },
		{ _TSA("WE8MSWIN1252"), 178 },
		{ _TSA("BLT8MSWIN1257"), 179 },
		{ _TSA("D8EBCDIC273"), 180 },
		{ _TSA("I8EBCDIC280"), 181 },
		{ _TSA("DK8EBCDIC277"), 182 },
		{ _TSA("S8EBCDIC278"), 183 },
		{ _TSA("EE8EBCDIC870"), 184 },
		{ _TSA("CL8EBCDIC1025"), 185 },
		{ _TSA("F8EBCDIC297"), 186 },
		{ _TSA("IW8EBCDIC1086"), 187 },
		{ _TSA("CL8EBCDIC1025X"), 188 },
		{ _TSA("D8EBCDIC1141"), 189 },
		{ _TSA("N8PC865"), 190 },
		{ _TSA("BLT8CP921"), 191 },
		{ _TSA("LV8PC1117"), 192 },
		{ _TSA("LV8PC8LR"), 193 },
		{ _TSA("BLT8EBCDIC1112"), 194 },
		{ _TSA("LV8RST104090"), 195 },
		{ _TSA("CL8KOI8R"), 196 },
		{ _TSA("BLT8PC775"), 197 },
		{ _TSA("DK8EBCDIC1142"), 198 },
		{ _TSA("S8EBCDIC1143"), 199 },
		{ _TSA("I8EBCDIC1144"), 200 },
		{ _TSA("F7SIEMENS9780X"), 201 },
		{ _TSA("E7SIEMENS9780X"), 202 },
		{ _TSA("S7SIEMENS9780X"), 203 },
		{ _TSA("DK7SIEMENS9780X"), 204 },
		{ _TSA("N7SIEMENS9780X"), 205 },
		{ _TSA("I7SIEMENS9780X"), 206 },
		{ _TSA("D7SIEMENS9780X"), 207 },
		{ _TSA("F8EBCDIC1147"), 208 },
		{ _TSA("WE8GCOS7"), 210 },
		{ _TSA("EL8GCOS7"), 211 },
		{ _TSA("US8BS2000"), 221 },
		{ _TSA("D8BS2000"), 222 },
		{ _TSA("F8BS2000"), 223 },
		{ _TSA("E8BS2000"), 224 },
		{ _TSA("DK8BS2000"), 225 },
		{ _TSA("S8BS2000"), 226 },
		{ _TSA("WE8BS2000"), 231 },
		{ _TSA("CL8BS2000"), 235 },
		{ _TSA("WE8BS2000L5"), 239 },
		{ _TSA("WE8DG"), 241 },
		{ _TSA("WE8NCR4970"), 251 },
		{ _TSA("WE8ROMAN8"), 261 },
		{ _TSA("EE8MACCE"), 262 },
		{ _TSA("EE8MACCROATIAN"), 263 },
		{ _TSA("TR8MACTURKISH"), 264 },
		{ _TSA("IS8MACICELANDIC"), 265 },
		{ _TSA("EL8MACGREEK"), 266 },
		{ _TSA("IW8MACHEBREW"), 267 },
		{ _TSA("US8ICL"), 277 },
		{ _TSA("WE8ICL"), 278 },
		{ _TSA("WE8ISOICLUK"), 279 },
		{ _TSA("EE8EBCDIC870C"), 301 },
		{ _TSA("EL8EBCDIC875S"), 311 },
		{ _TSA("TR8EBCDIC1026S"), 312 },
		{ _TSA("BLT8EBCDIC1112S"), 314 },
		{ _TSA("IW8EBCDIC424S"), 315 },
		{ _TSA("EE8EBCDIC870S"), 316 },
		{ _TSA("CL8EBCDIC1025S"), 317 },
		{ _TSA("TH8TISEBCDICS"), 319 },
		{ _TSA("AR8EBCDIC420S"), 320 },
		{ _TSA("CL8EBCDIC1025C"), 322 },
		{ _TSA("WE8MACROMAN8"), 351 },
		{ _TSA("WE8MACROMAN8S"), 352 },
		{ _TSA("TH8MACTHAI"), 353 },
		{ _TSA("TH8MACTHAIS"), 354 },
		{ _TSA("HU8CWI2"), 368 },
		{ _TSA("EL8PC437S"), 380 },
		{ _TSA("EL8EBCDIC875"), 381 },
		{ _TSA("EL8PC737"), 382 },
		{ _TSA("LT8PC772"), 383 },
		{ _TSA("LT8PC774"), 384 },
		{ _TSA("EL8PC869"), 385 },
		{ _TSA("EL8PC851"), 386 },
		{ _TSA("CDN8PC863"), 390 },
		{ _TSA("HU8ABMOD"), 401 },
		{ _TSA("AR8ASMO8X"), 500 },
		{ _TSA("AR8NAFITHA711T"), 504 },
		{ _TSA("AR8SAKHR707T"), 505 },
		{ _TSA("AR8MUSSAD768T"), 506 },
		{ _TSA("AR8ADOS710T"), 507 },
		{ _TSA("AR8ADOS720T"), 508 },
		{ _TSA("AR8APTEC715T"), 509 },
		{ _TSA("AR8NAFITHA721T"), 511 },
		{ _TSA("AR8HPARABIC8T"), 514 },
		{ _TSA("AR8NAFITHA711"), 554 },
		{ _TSA("AR8SAKHR707"), 555 },
		{ _TSA("AR8MUSSAD768"), 556 },
		{ _TSA("AR8ADOS710"), 557 },
		{ _TSA("AR8ADOS720"), 558 },
		{ _TSA("AR8APTEC715"), 559 },
		{ _TSA("AR8MSWIN1256"), 560 },
		{ _TSA("AR8MSAWIN"), 560 },
		{ _TSA("AR8NAFITHA721"), 561 },
		{ _TSA("AR8SAKHR706"), 563 },
		{ _TSA("AR8ARABICMAC"), 565 },
		{ _TSA("AR8ARABICMACS"), 566 },
		{ _TSA("AR8ARABICMACT"), 567 },
		{ _TSA("LA8ISO6937"), 590 },
		{ _TSA("WE8DECTST"), 798 },
		{ _TSA("JA16VMS"), 829 },
		{ _TSA("JA16EUC"), 830 },
		{ _TSA("JA16EUCYEN"), 831 },
		{ _TSA("JA16SJIS"), 832 },
		{ _TSA("JA16DBCS"), 833 },
		{ _TSA("JA16SJISYEN"), 834 },
		{ _TSA("JA16EBCDIC930"), 835 },
		{ _TSA("JA16MACSJIS"), 836 },
		{ _TSA("KO16KSC5601"), 840 },
		{ _TSA("KO16DBCS"), 842 },
		{ _TSA("KO16KSCCS"), 845 },
		{ _TSA("KO16MSWIN949"), 846 },
		{ _TSA("ZHS16CGB231280"), 850 },
		{ _TSA("ZHS16MACCGB231280"), 851 },
		{ _TSA("ZHS16GBK"), 852 },
		{ _TSA("ZHS16DBCS"), 853 },
		{ _TSA("ZHT32EUC"), 860 },
		{ _TSA("ZHT32SOPS"), 861 },
		{ _TSA("ZHT16DBT"), 862 },
		{ _TSA("ZHT32TRIS"), 863 },
		{ _TSA("ZHT16DBCS"), 864 },
		{ _TSA("ZHT16BIG5"), 865 },
		{ _TSA("ZHT16CCDC"), 866 },
		{ _TSA("ZHT16MSWIN950"), 867 },
		{ _TSA("AL24UTFFSS"), 870 },
		{ _TSA("UTF8"), 871 },
		{ _TSA("UTFE"), 872 },
		{ _TSA("AL32UTF8"), 873 },
		{ _TSA("WE16DECTST2"), 994 },
		{ _TSA("WE16DECTST"), 995 },
		{ _TSA("KO16TSTSET"), 996 },
		{ _TSA("JA16TSTSET2"), 997 },
		{ _TSA("JA16TSTSET"), 998 },
		{ _TSA("UTF16"), 1000 },
		{ _TSA("US16TSTFIXED"), 1001 },
		{ _TSA("JA16EUCFIXED"), 1830 },
		{ _TSA("JA16SJISFIXED"), 1832 },
		{ _TSA("JA16DBCSFIXED"), 1833 },
		{ _TSA("KO16KSC5601FIXED"), 1840 },
		{ _TSA("KO16DBCSFIXED"), 1842 },
		{ _TSA("ZHS16CGB231280FIXED"), 1850 },
		{ _TSA("ZHS16GBKFIXED"), 1852 },
		{ _TSA("ZHS16DBCSFIXED"), 1853 },
		{ _TSA("ZHT32EUCFIXED"), 1860 },
		{ _TSA("ZHT32TRISFIXED"), 1863 },
		{ _TSA("ZHT16DBCSFIXED"), 1864 },
		{ _TSA("ZHT16BIG5FIXED"), 1865 },
		{ _TSA("AL16UTF16"), 2000 },
		{ _TSA("AL16UCS2 "), 2001 } };

	if (0 == sa_istdigit(((const SAChar*)sCharset)[0]))
	{
		// first try to match a string representation
		for (size_t i = 0; i < sizeof(ids) / sizeof(ids[0]); ++i)
		{
			if (0 == sCharset.CompareNoCase(ids[i].sOCI_ATTR_CHARSET_ID_Name))
			{
				charset = ids[i].ubOCI_ATTR_CHARSET_ID_Code;
				break;
			}
		}
	}
	else
		charset = (ub2)sa_tstoi((const SAChar*)sCharset);

	return charset;
}

void oraAPI::Check(sword status, dvoid* hndlp, ub4 type, OCIStmt* pOCIStmt/* = NULL*/)
{
	Check(SAString(), status, hndlp, type, pOCIStmt);
}

// based on OCIError or OCIEnv
void oraAPI::Check(const SAString& sCommandText, sword status, dvoid* hndlp, ub4 type, OCIStmt* pOCIStmt/* = NULL*/)
{
	sb4 errcode, main_errcode = 0;
#ifdef SA_UNICODE
	utext bufWide[512];
#endif
	char buf[512];
	SAString sErr, s;
	ub4 recordno = 1;
	sword ret;
	int nErrPos = -1;
	OCIError* pOCIError = NULL;
	if (type == OCI_HTYPE_ERROR)
		pOCIError = (OCIError*)hndlp;

	switch (status)
	{
	case OCI_SUCCESS:
		break;
	case OCI_SUCCESS_WITH_INFO:
		break;
	case OCI_NEED_DATA:
	case OCI_NO_DATA:
	case OCI_STILL_EXECUTING:
	case OCI_ERROR:
		// According to Oracle Docs we should loop while ret == OCI_SUCCESS,
		// but we can loop forever under some conditions if we will check 
		// for OCI_SUCCESS. Oracle bug?
		//		do
	{
		ret = this->OCIErrorGet(hndlp, recordno, (text*)NULL, &errcode,
			(text*)buf, (ub4) sizeof(buf), type);

		if (ret == OCI_SUCCESS)
		{
			//				if(recordno == 1)
			main_errcode = errcode;
			//				if(recordno > 1)
			//					sErr += "\n";
#ifdef SA_UNICODE
			// ugly unicode hack
			if (strncmp(buf, "ORA-", 4))
			{
				ret = this->OCIErrorGet(hndlp, recordno, (text*)NULL, &errcode,
					(text*)bufWide, (ub4) sizeof(bufWide), type);
				if (ret == OCI_SUCCESS)
				{
					main_errcode = errcode;
					s.SetUTF16Chars(bufWide, SIZE_MAX);
					sErr += s;
				}
			}
			else
#endif
				sErr += buf;

			//				++recordno;
		}
		else
			assert(ret == OCI_NO_DATA);
	}
	//		while(ret == OCI_SUCCESS);

	if (pOCIStmt && pOCIError)
	{
		ub2 peo;
		ret = this->OCIAttrGet(pOCIStmt, OCI_HTYPE_STMT, &peo, NULL,
			OCI_ATTR_PARSE_ERROR_OFFSET, pOCIError);
		if (ret == OCI_SUCCESS)
			nErrPos = (int)peo;
	}

	throw SAException(SA_DBMS_API_Error, main_errcode, sCommandText, nErrPos, sErr);

	case OCI_INVALID_HANDLE:
		throw SAException(SA_DBMS_API_Error, main_errcode, sCommandText, nErrPos,
			_TSA("OCI_INVALID_HANDLE"));

	default:
		throw SAException(SA_DBMS_API_Error, main_errcode, sCommandText, nErrPos,
			_TSA("Unknown OCI result status %d"), status);
	}
}

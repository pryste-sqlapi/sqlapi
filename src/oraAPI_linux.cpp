// ora8API_linux.cpp
//
//////////////////////////////////////////////////////////////////////

#include "osdep.h"
#include <oraAPI.h>

#if defined (SQLAPI_AIX)
static const char *g_sORA8DLLNames = "libclntsh" SHARED_OBJ_EXT ":libclntsh.so";
#else
static const char *g_sORA8DLLNames = "libclntsh" SHARED_OBJ_EXT;
#endif

void oraAPI::LoadAPI()
{
	// 8.0.x calls
	this->OCIInitialize = (OCIInitialize_t)::dlsym(m_hLibrary, "OCIInitialize");	SALibraryFuncionAssert(this->OCIInitialize != NULL, _TSA("OCIInitialize"));
	this->OCIHandleAlloc = (OCIHandleAlloc_t)::dlsym(m_hLibrary, "OCIHandleAlloc");	SALibraryFuncionAssert(this->OCIHandleAlloc != NULL, _TSA("OCIHandleAlloc"));
	this->OCIHandleFree = (OCIHandleFree_t)::dlsym(m_hLibrary, "OCIHandleFree");	SALibraryFuncionAssert(this->OCIHandleFree != NULL, _TSA("OCIHandleFree"));
	this->OCIDescriptorAlloc = (OCIDescriptorAlloc_t)::dlsym(m_hLibrary, "OCIDescriptorAlloc");	SALibraryFuncionAssert(this->OCIDescriptorAlloc != NULL, _TSA("OCIDescriptorAlloc"));
	this->OCIDescriptorFree = (OCIDescriptorFree_t)::dlsym(m_hLibrary, "OCIDescriptorFree");	SALibraryFuncionAssert(this->OCIDescriptorFree != NULL, _TSA("OCIDescriptorFree"));
	this->OCIEnvInit = (OCIEnvInit_t)::dlsym(m_hLibrary, "OCIEnvInit");	SALibraryFuncionAssert(this->OCIEnvInit != NULL, _TSA("OCIEnvInit"));
	this->OCIServerAttach = (OCIServerAttach_t)::dlsym(m_hLibrary, "OCIServerAttach");	SALibraryFuncionAssert(this->OCIServerAttach != NULL, _TSA("OCIServerAttach"));
	this->OCIServerDetach = (OCIServerDetach_t)::dlsym(m_hLibrary, "OCIServerDetach");	SALibraryFuncionAssert(this->OCIServerDetach != NULL, _TSA("OCIServerDetach"));
	this->OCISessionBegin = (OCISessionBegin_t)::dlsym(m_hLibrary, "OCISessionBegin");	SALibraryFuncionAssert(this->OCISessionBegin != NULL, _TSA("OCISessionBegin"));
	this->OCISessionEnd = (OCISessionEnd_t)::dlsym(m_hLibrary, "OCISessionEnd");	SALibraryFuncionAssert(this->OCISessionEnd != NULL, _TSA("OCISessionEnd"));
	this->OCILogon = (OCILogon_t)::dlsym(m_hLibrary, "OCILogon");	SALibraryFuncionAssert(this->OCILogon != NULL, _TSA("OCILogon"));
	this->OCILogoff = (OCILogoff_t)::dlsym(m_hLibrary, "OCILogoff");	SALibraryFuncionAssert(this->OCILogoff != NULL, _TSA("OCILogoff"));
	this->OCIPasswordChange = (OCIPasswordChange_t)::dlsym(m_hLibrary, "OCIPasswordChange");	SALibraryFuncionAssert(this->OCIPasswordChange != NULL, _TSA("OCIPasswordChange"));
	this->OCIStmtPrepare = (OCIStmtPrepare_t)::dlsym(m_hLibrary, "OCIStmtPrepare");	SALibraryFuncionAssert(this->OCIStmtPrepare != NULL, _TSA("OCIStmtPrepare"));
	this->OCIBindByPos = (OCIBindByPos_t)::dlsym(m_hLibrary, "OCIBindByPos");	SALibraryFuncionAssert(this->OCIBindByPos != NULL, _TSA("OCIBindByPos"));
	this->OCIBindByName = (OCIBindByName_t)::dlsym(m_hLibrary, "OCIBindByName");	SALibraryFuncionAssert(this->OCIBindByName != NULL, _TSA("OCIBindByName"));
	this->OCIBindObject = (OCIBindObject_t)::dlsym(m_hLibrary, "OCIBindObject");	SALibraryFuncionAssert(this->OCIBindObject != NULL, _TSA("OCIBindObject"));
	this->OCIBindDynamic = (OCIBindDynamic_t)::dlsym(m_hLibrary, "OCIBindDynamic");	SALibraryFuncionAssert(this->OCIBindDynamic != NULL, _TSA("OCIBindDynamic"));
	this->OCIBindArrayOfStruct = (OCIBindArrayOfStruct_t)::dlsym(m_hLibrary, "OCIBindArrayOfStruct");	SALibraryFuncionAssert(this->OCIBindArrayOfStruct != NULL, _TSA("OCIBindArrayOfStruct"));
	this->OCIStmtGetPieceInfo = (OCIStmtGetPieceInfo_t)::dlsym(m_hLibrary, "OCIStmtGetPieceInfo");	SALibraryFuncionAssert(this->OCIStmtGetPieceInfo != NULL, _TSA("OCIStmtGetPieceInfo"));
	this->OCIStmtSetPieceInfo = (OCIStmtSetPieceInfo_t)::dlsym(m_hLibrary, "OCIStmtSetPieceInfo");	SALibraryFuncionAssert(this->OCIStmtSetPieceInfo != NULL, _TSA("OCIStmtSetPieceInfo"));
	this->OCIStmtExecute = (OCIStmtExecute_t)::dlsym(m_hLibrary, "OCIStmtExecute");	SALibraryFuncionAssert(this->OCIStmtExecute != NULL, _TSA("OCIStmtExecute"));
	this->OCIDefineByPos = (OCIDefineByPos_t)::dlsym(m_hLibrary, "OCIDefineByPos");	SALibraryFuncionAssert(this->OCIDefineByPos != NULL, _TSA("OCIDefineByPos"));
	this->OCIDefineObject = (OCIDefineObject_t)::dlsym(m_hLibrary, "OCIDefineObject");	SALibraryFuncionAssert(this->OCIDefineObject != NULL, _TSA("OCIDefineObject"));
	this->OCIDefineDynamic = (OCIDefineDynamic_t)::dlsym(m_hLibrary, "OCIDefineDynamic");	SALibraryFuncionAssert(this->OCIDefineDynamic != NULL, _TSA("OCIDefineDynamic"));
	this->OCIDefineArrayOfStruct = (OCIDefineArrayOfStruct_t)::dlsym(m_hLibrary, "OCIDefineArrayOfStruct");	SALibraryFuncionAssert(this->OCIDefineArrayOfStruct != NULL, _TSA("OCIDefineArrayOfStruct"));
	this->OCIStmtFetch = (OCIStmtFetch_t)::dlsym(m_hLibrary, "OCIStmtFetch");	SALibraryFuncionAssert(this->OCIStmtFetch != NULL, _TSA("OCIStmtFetch"));
	this->OCIStmtGetBindInfo = (OCIStmtGetBindInfo_t)::dlsym(m_hLibrary, "OCIStmtGetBindInfo");	SALibraryFuncionAssert(this->OCIStmtGetBindInfo != NULL, _TSA("OCIStmtGetBindInfo"));
	this->OCIDescribeAny = (OCIDescribeAny_t)::dlsym(m_hLibrary, "OCIDescribeAny");	SALibraryFuncionAssert(this->OCIDescribeAny != NULL, _TSA("OCIDescribeAny"));
	this->OCIParamGet = (OCIParamGet_t)::dlsym(m_hLibrary, "OCIParamGet");	SALibraryFuncionAssert(this->OCIParamGet != NULL, _TSA("OCIParamGet"));
	this->OCIParamSet = (OCIParamSet_t)::dlsym(m_hLibrary, "OCIParamSet");	SALibraryFuncionAssert(this->OCIParamSet != NULL, _TSA("OCIParamSet"));
	this->OCITransStart = (OCITransStart_t)::dlsym(m_hLibrary, "OCITransStart");	SALibraryFuncionAssert(this->OCITransStart != NULL, _TSA("OCITransStart"));
	this->OCITransDetach = (OCITransDetach_t)::dlsym(m_hLibrary, "OCITransDetach");	SALibraryFuncionAssert(this->OCITransDetach != NULL, _TSA("OCITransDetach"));
	this->OCITransCommit = (OCITransCommit_t)::dlsym(m_hLibrary, "OCITransCommit");	SALibraryFuncionAssert(this->OCITransCommit != NULL, _TSA("OCITransCommit"));
	this->OCITransRollback = (OCITransRollback_t)::dlsym(m_hLibrary, "OCITransRollback");	SALibraryFuncionAssert(this->OCITransRollback != NULL, _TSA("OCITransRollback"));
	this->OCITransPrepare = (OCITransPrepare_t)::dlsym(m_hLibrary, "OCITransPrepare");	SALibraryFuncionAssert(this->OCITransPrepare != NULL, _TSA("OCITransPrepare"));
	this->OCITransForget = (OCITransForget_t)::dlsym(m_hLibrary, "OCITransForget");	SALibraryFuncionAssert(this->OCITransForget != NULL, _TSA("OCITransForget"));
	this->OCIErrorGet = (OCIErrorGet_t)::dlsym(m_hLibrary, "OCIErrorGet");	SALibraryFuncionAssert(this->OCIErrorGet != NULL, _TSA("OCIErrorGet"));
	this->OCILobAppend = (OCILobAppend_t)::dlsym(m_hLibrary, "OCILobAppend");	SALibraryFuncionAssert(this->OCILobAppend != NULL, _TSA("OCILobAppend"));
	this->OCILobAssign = (OCILobAssign_t)::dlsym(m_hLibrary, "OCILobAssign");	SALibraryFuncionAssert(this->OCILobAssign != NULL, _TSA("OCILobAssign"));
	this->OCILobCharSetForm = (OCILobCharSetForm_t)::dlsym(m_hLibrary, "OCILobCharSetForm");	SALibraryFuncionAssert(this->OCILobCharSetForm != NULL, _TSA("OCILobCharSetForm"));
	this->OCILobCharSetId = (OCILobCharSetId_t)::dlsym(m_hLibrary, "OCILobCharSetId");	SALibraryFuncionAssert(this->OCILobCharSetId != NULL, _TSA("OCILobCharSetId"));
	this->OCILobCopy = (OCILobCopy_t)::dlsym(m_hLibrary, "OCILobCopy");	SALibraryFuncionAssert(this->OCILobCopy != NULL, _TSA("OCILobCopy"));
	this->OCILobDisableBuffering = (OCILobDisableBuffering_t)::dlsym(m_hLibrary, "OCILobDisableBuffering");	SALibraryFuncionAssert(this->OCILobDisableBuffering != NULL, _TSA("OCILobDisableBuffering"));
	this->OCILobEnableBuffering = (OCILobEnableBuffering_t)::dlsym(m_hLibrary, "OCILobEnableBuffering");	SALibraryFuncionAssert(this->OCILobEnableBuffering != NULL, _TSA("OCILobEnableBuffering"));
	this->OCILobErase = (OCILobErase_t)::dlsym(m_hLibrary, "OCILobErase");	SALibraryFuncionAssert(this->OCILobErase != NULL, _TSA("OCILobErase"));
	this->OCILobFileClose = (OCILobFileClose_t)::dlsym(m_hLibrary, "OCILobFileClose");	SALibraryFuncionAssert(this->OCILobFileClose != NULL, _TSA("OCILobFileClose"));
	this->OCILobFileCloseAll = (OCILobFileCloseAll_t)::dlsym(m_hLibrary, "OCILobFileCloseAll");	SALibraryFuncionAssert(this->OCILobFileCloseAll != NULL, _TSA("OCILobFileCloseAll"));
	this->OCILobFileExists = (OCILobFileExists_t)::dlsym(m_hLibrary, "OCILobFileExists");	SALibraryFuncionAssert(this->OCILobFileExists != NULL, _TSA("OCILobFileExists"));
	this->OCILobFileGetName = (OCILobFileGetName_t)::dlsym(m_hLibrary, "OCILobFileGetName");	SALibraryFuncionAssert(this->OCILobFileGetName != NULL, _TSA("OCILobFileGetName"));
	this->OCILobFileIsOpen = (OCILobFileIsOpen_t)::dlsym(m_hLibrary, "OCILobFileIsOpen");	SALibraryFuncionAssert(this->OCILobFileIsOpen != NULL, _TSA("OCILobFileIsOpen"));
	this->OCILobFileOpen = (OCILobFileOpen_t)::dlsym(m_hLibrary, "OCILobFileOpen");	SALibraryFuncionAssert(this->OCILobFileOpen != NULL, _TSA("OCILobFileOpen"));
	this->OCILobFileSetName = (OCILobFileSetName_t)::dlsym(m_hLibrary, "OCILobFileSetName");	SALibraryFuncionAssert(this->OCILobFileSetName != NULL, _TSA("OCILobFileSetName"));
	this->OCILobFlushBuffer = (OCILobFlushBuffer_t)::dlsym(m_hLibrary, "OCILobFlushBuffer");	SALibraryFuncionAssert(this->OCILobFlushBuffer != NULL, _TSA("OCILobFlushBuffer"));
	this->OCILobGetLength = (OCILobGetLength_t)::dlsym(m_hLibrary, "OCILobGetLength");	SALibraryFuncionAssert(this->OCILobGetLength != NULL, _TSA("OCILobGetLength"));
	this->OCILobGetLength2 = (OCILobGetLength2_t)::dlsym(m_hLibrary, "OCILobGetLength2"); //SALibraryFuncionAssert(this->OCILobGetLength != NULL, _TSA("OCILobGetLength"));
	this->OCILobIsEqual = (OCILobIsEqual_t)::dlsym(m_hLibrary, "OCILobIsEqual");	SALibraryFuncionAssert(this->OCILobIsEqual != NULL, _TSA("OCILobIsEqual"));
	this->OCILobLoadFromFile = (OCILobLoadFromFile_t)::dlsym(m_hLibrary, "OCILobLoadFromFile");	SALibraryFuncionAssert(this->OCILobLoadFromFile != NULL, _TSA("OCILobLoadFromFile"));
	this->OCILobLocatorIsInit = (OCILobLocatorIsInit_t)::dlsym(m_hLibrary, "OCILobLocatorIsInit");	SALibraryFuncionAssert(this->OCILobLocatorIsInit != NULL, _TSA("OCILobLocatorIsInit"));
	this->OCILobRead = (OCILobRead_t)::dlsym(m_hLibrary, "OCILobRead");	SALibraryFuncionAssert(this->OCILobRead != NULL, _TSA("OCILobRead"));
	this->OCILobRead2 = (OCILobRead2_t)::dlsym(m_hLibrary, "OCILobRead2");	// SALibraryFuncionAssert(this->OCILobRead2 != NULL, _TSA("OCILobRead2"));
	this->OCILobTrim = (OCILobTrim_t)::dlsym(m_hLibrary, "OCILobTrim");	SALibraryFuncionAssert(this->OCILobTrim != NULL, _TSA("OCILobTrim"));
	this->OCILobWrite = (OCILobWrite_t)::dlsym(m_hLibrary, "OCILobWrite");	SALibraryFuncionAssert(this->OCILobWrite != NULL, _TSA("OCILobWrite"));
	this->OCILobWrite2 = (OCILobWrite2_t)::dlsym(m_hLibrary, "OCILobWrite2");	// SALibraryFuncionAssert(this->OCILobWrite2 != NULL, _TSA("OCILobWrite2"));
	this->OCIBreak = (OCIBreak_t)::dlsym(m_hLibrary, "OCIBreak");	SALibraryFuncionAssert(this->OCIBreak != NULL, _TSA("OCIBreak"));
	this->OCIReset = (OCIReset_t)::dlsym(m_hLibrary, "OCIReset");	// SALibraryFuncionAssert(this->OCIReset != NULL, _TSA("OCIReset"));
	this->OCIServerVersion = (OCIServerVersion_t)::dlsym(m_hLibrary, "OCIServerVersion");	SALibraryFuncionAssert(this->OCIServerVersion != NULL, _TSA("OCIServerVersion"));
	this->OCIAttrGet = (OCIAttrGet_t)::dlsym(m_hLibrary, "OCIAttrGet");	SALibraryFuncionAssert(this->OCIAttrGet != NULL, _TSA("OCIAttrGet"));
	this->OCIAttrSet = (OCIAttrSet_t)::dlsym(m_hLibrary, "OCIAttrSet");	SALibraryFuncionAssert(this->OCIAttrSet != NULL, _TSA("OCIAttrSet"));
	this->OCISvcCtxToLda = (OCISvcCtxToLda_t)::dlsym(m_hLibrary, "OCISvcCtxToLda");	SALibraryFuncionAssert(this->OCISvcCtxToLda != NULL, _TSA("OCISvcCtxToLda"));
	this->OCILdaToSvcCtx = (OCILdaToSvcCtx_t)::dlsym(m_hLibrary, "OCILdaToSvcCtx");	SALibraryFuncionAssert(this->OCILdaToSvcCtx != NULL, _TSA("OCILdaToSvcCtx"));
	this->OCIResultSetToStmt = (OCIResultSetToStmt_t)::dlsym(m_hLibrary, "OCIResultSetToStmt");	SALibraryFuncionAssert(this->OCIResultSetToStmt != NULL, _TSA("OCIResultSetToStmt"));

	// 8.1.x (8i) calls
	this->OCIEnvCreate = (OCIEnvCreate_t)::dlsym(m_hLibrary, "OCIEnvCreate");
	this->OCIEnvNlsCreate = (OCIEnvNlsCreate_t)::dlsym(m_hLibrary, "OCIEnvNlsCreate");
	this->OCIDurationBegin = (OCIDurationBegin_t)::dlsym(m_hLibrary, "OCIDurationBegin");
	this->OCIDurationEnd = (OCIDurationEnd_t)::dlsym(m_hLibrary, "OCIDurationEnd");
	this->OCILobCreateTemporary = (OCILobCreateTemporary_t)::dlsym(m_hLibrary, "OCILobCreateTemporary");
	this->OCILobFreeTemporary = (OCILobFreeTemporary_t)::dlsym(m_hLibrary, "OCILobFreeTemporary");
	this->OCILobIsTemporary = (OCILobIsTemporary_t)::dlsym(m_hLibrary, "OCILobIsTemporary");

	this->OCIAQEnq = (OCIAQEnq_t)::dlsym(m_hLibrary, "OCIAQEnq");
	this->OCIAQDeq = (OCIAQDeq_t)::dlsym(m_hLibrary, "OCIAQDeq");
	this->OCIAQListen = (OCIAQListen_t)::dlsym(m_hLibrary, "OCIAQListen");
	this->OCISubscriptionRegister = (OCISubscriptionRegister_t)::dlsym(m_hLibrary, "OCISubscriptionRegister");
	this->OCISubscriptionPost = (OCISubscriptionPost_t)::dlsym(m_hLibrary, "OCISubscriptionPost");
	this->OCISubscriptionUnRegister = (OCISubscriptionUnRegister_t)::dlsym(m_hLibrary, "OCISubscriptionUnRegister");
	this->OCISubscriptionDisable = (OCISubscriptionDisable_t)::dlsym(m_hLibrary, "OCISubscriptionDisable");
	this->OCISubscriptionEnable = (OCISubscriptionEnable_t)::dlsym(m_hLibrary, "OCISubscriptionEnable");

	this->OCIDateTimeConstruct = (OCIDateTimeConstruct_t)::dlsym(m_hLibrary, "OCIDateTimeConstruct");
	this->OCIDateTimeGetDate = (OCIDateTimeGetDate_t)::dlsym(m_hLibrary, "OCIDateTimeGetDate");
	this->OCIDateTimeGetTime = (OCIDateTimeGetTime_t)::dlsym(m_hLibrary, "OCIDateTimeGetTime");
	this->OCIDateTimeGetTimeZoneOffset = (OCIDateTimeGetTimeZoneOffset_t)::dlsym(m_hLibrary, "OCIDateTimeGetTimeZoneOffset");

	this->OCINlsNumericInfoGet = (OCINlsNumericInfoGet_t)::dlsym(m_hLibrary, "OCINlsNumericInfoGet");

	this->OCIStmtFetch2 = (OCIStmtFetch2_t)::dlsym(m_hLibrary, "OCIStmtFetch2");

	this->OCIStmtGetNextResult = (OCIStmtGetNextResult_t)::dlsym(m_hLibrary, "OCIStmtGetNextResult");

	this->OCIConnectionPoolCreate = (OCIConnectionPoolCreate_t)::dlsym(m_hLibrary, "OCIConnectionPoolCreate");
	this->OCIConnectionPoolDestroy = (OCIConnectionPoolDestroy_t)::dlsym(m_hLibrary, "OCIConnectionPoolDestroy");

	// Direct Path
	this->OCIDirPathAbort = (OCIDirPathAbort_t)::dlsym(m_hLibrary, "OCIDirPathAbort");
	this->OCIDirPathDataSave = (OCIDirPathDataSave_t)::dlsym(m_hLibrary, "OCIDirPathDataSave");
	this->OCIDirPathFinish = (OCIDirPathFinish_t)::dlsym(m_hLibrary, "OCIDirPathFinish");
	this->OCIDirPathFlushRow = (OCIDirPathFlushRow_t)::dlsym(m_hLibrary, "OCIDirPathFlushRow");
	this->OCIDirPathPrepare = (OCIDirPathPrepare_t)::dlsym(m_hLibrary, "OCIDirPathPrepare");
	this->OCIDirPathLoadStream = (OCIDirPathLoadStream_t)::dlsym(m_hLibrary, "OCIDirPathLoadStream");
	this->OCIDirPathColArrayEntryGet = (OCIDirPathColArrayEntryGet_t)::dlsym(m_hLibrary, "OCIDirPathColArrayEntryGet");
	this->OCIDirPathColArrayEntrySet = (OCIDirPathColArrayEntrySet_t)::dlsym(m_hLibrary, "OCIDirPathColArrayEntrySet");
	this->OCIDirPathColArrayRowGet = (OCIDirPathColArrayRowGet_t)::dlsym(m_hLibrary, "OCIDirPathColArrayRowGet");
	this->OCIDirPathColArrayReset = (OCIDirPathColArrayReset_t)::dlsym(m_hLibrary, "OCIDirPathColArrayReset");
	this->OCIDirPathColArrayToStream = (OCIDirPathColArrayToStream_t)::dlsym(m_hLibrary, "OCIDirPathColArrayToStream");
	this->OCIDirPathStreamReset = (OCIDirPathStreamReset_t)::dlsym(m_hLibrary, "OCIDirPathStreamReset");
}

/*virtual */
void oraAPI::InitializeClient(const SAOptions *pOptions)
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
			
			// WARNING:
			// adding RTLD_GLOBAL flag may "hang" the application later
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

			LoadAPI();
		}

		if (this->OCIEnvCreate == NULL)	// use 8.0.x method of initialization
			this->OCIInitialize(OCI_THREADED | OCI_OBJECT, NULL, NULL, NULL, NULL);
		// else - in 8.1.x and higher OCIEnvCreate initializes and creates environment in one call
	}

	if (!m_pOCIEnv)
		InitEnv(pOptions);
}

void oraAPI::UnInitializeClient(const SAPI *pSAPI)
{
	SACriticalSectionScope scope(&m_loaderMutex);

	if (NULL != m_pOCIEnv)
		UnInitEnv();

	if (!pSAPI->isUnloadAPI())
		return;

	ResetAPI();

	if (m_hLibrary && m_hLibrary != SQLAPI_STATIC_LIB_HANDLE)
	{
		::dlclose(m_hLibrary);
		m_hLibrary = NULL;
	}
}


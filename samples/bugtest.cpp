#include <stdlib.h>

#ifdef WIN32
#define _CRT_SECURE_NO_WARNINGS
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#include <conio.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <locale.h>

#ifdef WIN32
#include <windows.h>
#include <tchar.h>
#endif

#include <SQLAPI.h>
#include <samisc.h>

#include <iostream>
#include <string>

#include <vector>
#include <thread>
typedef struct {
	SAString data;
	size_t offset;
} FromStringWriterData;

size_t FromStringWriter(SAPieceType_t& ePieceType,
	void* pBuf, size_t nLen, void* pAddlData);

void IntoStringReader(
	SAPieceType_t ePieceType,
	void* pBuf,
	size_t nLen,
	size_t nBlobSize,
	void* pAddlData);

static FILE* pFile = NULL;
size_t nTotalBound;
size_t FromFileWriter(SAPieceType_t& ePieceType,
	void* pBuf, size_t nLen, void* pAddlData)
{
	if (ePieceType == SA_FirstPiece)
	{
		const char* sFilename = (const char*)pAddlData;
		pFile = fopen(sFilename, "rb");
		if (!pFile)
			SAException::throwUserException(-1, _TSA("Can not open file '%s'"),
				(const SAChar*)SAString(sFilename));
		nTotalBound = 0;
	}

	size_t nRead = fread(pBuf, 1, nLen, pFile);
	nTotalBound += nRead;

	// show progress
	printf("%ld bytes of file bound\n", nTotalBound);

	if (feof(pFile))
	{
		if (ePieceType == SA_FirstPiece)
			ePieceType = SA_OnePiece;
		else
			ePieceType = SA_LastPiece;

		fclose(pFile);
		pFile = NULL;
	}
	return nRead;
}

SAString ReadWholeFile(const char* sFilename, bool binaryData)
{
	SAString s;
	FILE* pFile = fopen(sFilename, binaryData ? "rb" : "rt");

	if (!pFile)
		SAException::throwUserException(-1, _TSA("Error opening file '%s'\n"),
			(const SAChar*)SAString(sFilename));

	fseek(pFile, 0L, SEEK_END);
	size_t fsz = ftell(pFile);
	char* sBuf = (char*)s.GetBinaryBuffer(fsz);
	fseek(pFile, 0L, SEEK_SET);

	size_t toRead = fsz;
	size_t totalRead = 0l;
	do
	{
		size_t nRead = fread(sBuf + totalRead, 1, toRead, pFile);
		if (nRead > 0)
			totalRead += nRead;
	} while (!feof(pFile));

	fclose(pFile);
	s.ReleaseBinaryBuffer(fsz);
	return s;
}

SAString ReadWholeTextFile(const SAChar* szFilename)
{
	SAString s(szFilename);
	char szBuf[32 * 1024];
	FILE* pFile = fopen(s.GetMultiByteChars(), "rb");

	if (!pFile)
		SAException::throwUserException(-1, _TSA("Error opening file '%s'\n"),
			(const SAChar*)SAString(szFilename));

	s.Empty();

	do
	{
		size_t nRead = fread(szBuf, 1, sizeof(szBuf), pFile);
		s += SAString(szBuf, nRead);
	} while (!feof(pFile));

	fclose(pFile);
	return s;
}

void WriteWholeFile(const char* sFilename, const SAString& data)
{
	FILE* pFile = fopen(sFilename, "wb");
	size_t n, written = 0, len = data.GetBinaryLength();
	const void* pData = (const void*)data;

	sa_tprintf(_TSA("PRGLEN: %ld\n"), len);

	if (!pFile)
		SAException::throwUserException(-1, _TSA("Error opening file '%s'\n"),
			(const SAChar*)SAString(sFilename));

	while (len > written) {
		n = fwrite((const char*)pData + written, 1, sa_min(1024, len - written), pFile);
		if (n <= 0)
			break;
		written += n;
	}

	fclose(pFile);
}

size_t nTotalRead;

void IntoFileReader(
	SAPieceType_t ePieceType,
	void* pBuf,
	size_t nLen,
	size_t nBlobSize,
	void* pAddlData)
{
	const char* sFilename = (const char*)pAddlData;

	if (ePieceType == SA_FirstPiece || ePieceType == SA_OnePiece)
	{
		nTotalRead = 0;

		pFile = fopen(sFilename, "wb");
		if (!pFile)
			SAException::throwUserException(-1, _TSA("Can not open file '%s' for writing"),
				(const SAChar*)SAString(sFilename));
	}

	fwrite(pBuf, 1, nLen, pFile);

	nTotalRead += nLen;

	if (ePieceType == SA_LastPiece || ePieceType == SA_OnePiece)
	{
		fclose(pFile);
		pFile = NULL;
		printf("%s : %ld bytes of %ld read\n",
			sFilename, nTotalRead, nBlobSize);
	}
}

//#include "Scrollable_Cursor.cpp"

void sqlapi_trace(
	SATraceInfo_t traceInfo, //!< Tracing into label.
	SAConnection* pCon, //!< Related SAConnection or NULL.
	SACommand* pCmd, //!< Related SACommand or NULL.
	const SAChar* szTraceInfo, //!< Tracing text.
	void* pData //!< User provided data.
)
{
	printf("TRACE: %S\n", szTraceInfo);
}

#ifndef HIWORD
#define HIWORD(x) (((sa_int32_t)x >> 16) & 0x0000FFFF)
#define LOWORD(x) ((sa_int32_t)(0x0000FFFF & x))
#endif

using namespace std;

void printVersion(SAConnection& con, const char* remark)
{
	long lClientVersion = con.ClientVersion();
	if (NULL != remark)
		cout << remark << endl;
	cout << "ClientVersion = " << HIWORD(lClientVersion) << "." << LOWORD(lClientVersion) << endl;
	long lServerVersion = con.ServerVersion();
	cout << "Server Version = " << HIWORD(lServerVersion) << "." << LOWORD(lServerVersion) << " " << con.ServerVersionString().GetMultiByteChars() << std::endl;
}

void threads_test()
{
	const auto& threadFunction = [](uint64_t counter)
		{
			try
			{
				SAConnection con;
				con.setOption(_TSA("UseConnectionPool")) = _TSA("1");
				con.Connect(_TSA("localhost/free"), _TSA("pcodefr_user"), _TSA("pcodefreaov"), SA_Oracle_Client);
				cout << "Connected." << endl;
				printVersion(con, "After connection:");

				SACommand cmd(&con, _TSA("delete from t1"));
				cmd.Execute();
				cmd.setCommandText(_TSA("insert into t1(t2, t3) values(:1, :2)"));
				printf("Removed %ld\n", counter);

				for (int i = 0; i < 100; ++i)
				{
					SAString s; s.Format(_TSA("New row %d"), i);
					cmd.Param(1).setAsString() = s;
					cmd.Param(2).setAsBytes() = SAString(_TSA('x'), i * 2);

					cmd.Execute();
				}
				printf("Inserted %ld\n", counter);

				for (int i = 0; i < 100; ++i)
				{
					SACommand query(&con, _TSA("select * from t1"));

					//printf("Execute %d\n", i + 1);
					query.Execute();

					if (query.isResultSet())
					{
						while (query.FetchNext())
						{
							//printf("Fetched %d - %d\n", i, j);
							for (int k = 1; k <= query.FieldCount(); ++k)
							{
								SAField& f = query.Field(k);
								//printf("%s = %s\n", f.Name().GetMultiByteChars(),
								//	f.isNull() ? "NULL" : f.asString().GetMultiByteChars());
							}
							//cmd.Cancel();
						}

						//cmd.UnExecute();
					}

					printf("Selected %ld - %d\n", counter, i);
				}
			}
			catch (SAException& x)
			{
				printf("ERROR:\n%s\n", x.ErrText().GetMultiByteChars());
			}
		};


	std::vector<std::thread> threads;
	for (std::uint64_t i = 0; i < 10; ++i)
		threads.emplace_back(threadFunction, i);

	for (std::uint64_t i = 0; i < threads.size(); ++i)
		threads[i].join();
}

int main(int argc, char** argv)
{
#if defined(_DEBUG) && defined(WIN32)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	//SAGlobals::SetTraceFunction(SATraceInfo_t::SA_Trace_QueryText, sqlapi_trace, NULL);

	setlocale(LC_ALL, "");

	SAConnection con;

	try
	{
		//con.setClient(SA_ODBC_Client);
		//printVersion(con, "Before connection:");

		//con.setOption(_TSA("UseAPI")) = _TSA("OLEDB"); // force SQLAPI to use OLEDB instead of ODBC
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("CompactEdition.4.0");
		//con.setClient(SA_SQLServer_Client);

		/*
		con.setOption(_TSA("DBPROP_INIT_TIMEOUT")) = _TSA("5"); // 5 second DB connect time out - not network connect time out!
		con.setOption(_TSA("CreateDatabase")) = _TSA("TRUE");
		con.setOption(_TSA("DBPROP_SSCE_ENCRYPTDATABASE")) = _TSA("VARIANT_TRUE");
		con.setOption(_TSA("DBPROP_SSCE_MAXBUFFERSIZE")) = _TSA("102400"); // what is the maximum size possible? "The largest amount of memory, in kilobytes, that SQL Server Compact Edition can use before it starts flushing changes to disk. The default value is 640 kilobytes."
		con.setOption(_TSA("DBPROP_SSCE_MAX_DATABASE_SIZE")) = _TSA("4091");
		con.setOption(_TSA("DBPROP_SSCE_TEMPFILE_MAX_SIZE")) = _TSA("4091");
		con.setOption(_TSA("DBPROP_SSCE_DEFAULT_LOCK_ESCALATION")) = _TSA("250000");  // http://msdn.microsoft.com/en-us/library/ms172010(SQL.100).aspx
		con.setOption(_TSA("DBPROP_SSCE_AUTO_SHRINK_THRESHOLD")) = _TSA("100"); // disable auto shrink
		con.setOption(_TSA("DBPROP_SSCE_DEFAULT_LOCK_TIMEOUT")) = _TSA("500"); // 0.5 seconds
		*/
		//con.Connect(_TSA("D:\\1a0f1652-1e85-4048-8b8f-1574793ab8bd.sdf"), _TSA("sa"), _TSA("{F084AF71-AA6F-45c2-A0C3-5160070C0F52}"));

		//con.setOption(_TSA("SQLNCLI.LIBS")) = _TSA("sqlsrv32.dll");

		//con.Connect(_TSA("server=demo12"), _TSA("DBA"), _TSA("sql"), SA_SQLAnywhere_Client);
		//con.Connect(_TSA("server=demo17"), _TSA("DBA"), _TSA("sql"), SA_SQLAnywhere_Client);
		//con.Connect(_TSA("ol_ids_1410"), _TSA("informix"), _TSA("java"), SA_Informix_Client);
		//con.Connect(_TSA("bedlam-wx\\sql2017,49805@test"), _TSA(""), _TSA(""), SA_SQLServer_Client);		
		//con.setOption(_TSA("UseAPI")) = _TSA("OLEDB");
		//con.setOption(_TSA("SQLNCLI.LIBS")) = _TSA("sqlncli11.dll");
		//con.Connect(_TSA("bedlam-m\\sql2014en@test"), _TSA(""), _TSA(""), SA_SQLServer_Client);
		//con.Connect(_TSA("Driver=SQLite3 ODBC Driver;Database=d:\\sqlite.db;"), _TSA(""), _TSA(""), SA_ODBC_Client);
		//con.Connect(_TSA("ora111"), _TSA("sys"), _TSA("java"), SA_Oracle_Client);
		//con.Connect(_TSA("ora1221"), _TSA(""), _TSA(""), SA_Oracle_Client);
		//con.Connect(_TSA("localhost@test"), _TSA("postgres"), _TSA("java"), SA_PostgreSQL_Client);

		//con.setOption(_TSA("CS_SEC_ENCRYPTION")) = _TSA("CS_TRUE");
		//api.setClient(SA_Sybase_Client);
		//con.Connect(_TSA("xxx@master"), _TSA("sa"), _TSA("java1970"), SA_Sybase_Client);

		//con.Connect(_TSA("SAMPLE"), _TSA("db2admin"), _TSA("java"), SA_DB2_Client);
		//con.Connect(_TSA("DSN=SAMPLE;TraceFileName=d:\\db2.log;Trace=1;TraceFlush=1"), _TSA(""), _TSA(""), SA_DB2_Client);

		//con.setOption(_TSA("IBASE.LIBS")) = _TSA("fbclient.dll");
		//con.Connect(_TSA("localhost/ibxe3:d:/Test_xe3.gdb"), _TSA("SYSDBA"), _TSA("masterkey"), SA_InterBase_Client);

		//con.setOption(_TSA("IBASE.LIBS")) = _TSA("fbclient.dll");
		//con.Connect(_TSA("localhost:d:/Firebird/3.0.2-x64/test.gdb"), _TSA("SYSDBA"), _TSA("masterkey"), SA_InterBase_Client);
		//con.Connect(_TSA("xnet://d:/Firebird/3.0.2-x64/test.gdb"), _TSA("SYSDBA"), _TSA("masterkey"), SA_InterBase_Client);

		//SAString sVer = con.ServerVersionString();

		//con.setOption(SACON_OPTION_APPNAME) = _TSA("SQLAPI");
		//con.Connect(_TSA("localhost@test2"), _TSA("admin"), _TSA("admin"), SA_CubeSQL_Client);

		//con.Connect(_TSA("Server=(localdb)\\MSSQLLocalDB;AttachDbFileName=D:\\TEST.MDF"), _TSA(""), _TSA(""), SA_SQLServer_Client);

		//con.setAutoCommit(SAAutoCommit_t::SA_AutoCommitOff);
		//con.setOption(_TSA("MYSQL.LIBS")) = _TSA("D:\\mysql\\5.7.18-winx64\\lib\\libMySQL.dll");
		//long x = con.ClientVersion();

		//con.Connect(_TSA("localhost@test"), _TSA("root"), _TSA(""), SA_MySQL_Client);

		//con.setOption(_TSA("SQLNCLI.LIBS")) = _TSA("sqlncli11.dll");
		//con.setOption(_TSA("SQLNCLI.LIBS")) = _TSA("sqlsrv32.dll");
		//con.Connect(_TSA("bedlam-m\\sql2014en@test"), _TSA(""), _TSA(""), SA_SQLServer_Client);
		//con.Connect(_TSA("SQL2014EN"), _TSA(""), _TSA(""), SA_ODBC_Client);
		//con.setOption(_TSA("UseAPI")) = ("OLEDB");
		//con.Connect(_TSA("bedlam-m\\sql2017@test"), _TSA(""), _TSA(""), SA_SQLServer_Client);
		//con.Connect(_TSA("kdx"), _TSA("yas"), _TSA("java"), SA_Oracle_Client);

		//con.setOption(_TSA("LIBPQ.LIBS")) = _TSA("sqlite3.dll");
		//con.Connect(_TSA("localhost@test"), _TSA("postgres"), _TSA("java"), SA_PostgreSQL_Client);

		//con.setOption(_TSA("UseAPI")) = ("OLEDB");
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("SQLOLEDB");
		//con.Connect(_TSA("d:/test.db"), _TSA(""), _TSA(""), SA_SQLite_Client);

		//con.Connect(_TSA("localhost@license"), _TSA("LICENSE_USER"), _TSA("LICENSE_USER"), SA_MySQL_Client);

		//con.setOption(_TSA("OCI_ATTR_DEFAULT_LOBPREFETCH_SIZE")) = _TSA("2000");
		//con.setOption(_TSA("OCI_ATTR_LOBPREFETCH_LENGTH")) = _TSA("1");
		//con.setOption(_TSA("OCI_ATTR_LOBPREFETCH_SIZE")) = _TSA("4000");
		//con.Connect(_TSA("localhost/kdx"), _TSA("PCODEFR_OWNER"), _TSA("pcodefreaov"), SA_Oracle_Client);

		//con.Connect(_TSA("localhost@test"), _TSA("postgres"), _TSA("java"), SA_PostgreSQL_Client);
		//con.setOption(_TSA("UseAPI")) = ("OLEDB");
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("SQLOLEDB");
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("SQLNCLI11");
		//con.setOption(_TSA("SSPROP_AUTH_MODE")) = _TSA("ActiveDirectoryIntegrated");
		//con.setOption("SSPROP_INIT_TRUST_SERVER_CERTIFICATE") = _TSA("VARIANT_TRUE");
		//con.Connect(_TSA("bedlam-m\\SQL2019@test"), _TSA(""), _TSA(""), SA_SQLServer_Client);			
		//con.Connect(_TSA("TEST"), _TSA(""), _TSA(""), SA_DB2_Client);

		//con.setOption(_TSA("IBASE.LIBS")) = _TSA("fbclient.dll");
		//con.Connect(_TSA("localhost:employee"), _TSA("SYSDBA"), _TSA("masterkey"), SA_InterBase_Client);			

		//con.setOption(_TSA("OLEDBProvider")) = _TSA("MSOLEDBSQL19");
		//con.setOption(_TSA("SSPROP_INIT_ENCRYPT")) = _TSA("no");
		//con.Connect(_TSA("localhost@test"), _TSA("sa"), _TSA("Java_1970"), SA_SQLServer_Client);
		//con.Connect(_TSA("MSSQL22"), _TSA("sa"), _TSA("Java_1970"), SA_ODBC_Client);
		//con.Connect(_TSA("localhost/XEPDB1"), _TSA("yas"), _TSA("java$"), SA_Oracle_Client);
		//con.Connect(_TSA("test"), _TSA("sysdba"), _TSA("masterkey"), SA_InterBase_Client);
		//con.Connect(_TSA("localhost@test"), _TSA("root"), _TSA(""), SA_MariaDB_Client);
		//con.setOption(_TSA("NLS_CHAR")) = _TSA("ZHS16GBK");
		//con.Connect(_TSA("localhost/KDX"), _TSA("STRATEGIE_OWNER"), _TSA("strategieeaov"), SA_Oracle_Client);

		//con.Connect(_TSA("localhost@test"), _TSA("ßüäö"), _TSA("java"), SA_PostgreSQL_Client);

		//con.Connect(_TSA("localhost/XEPDB1"), _TSA("yas"), _TSA("java$$$"), SA_Oracle_Client);
		//con.Connect(_TSA("test.db"), _TSA(""), _TSA(""), SA_SQLite_Client);

		//con.Connect(_TSA("bedlam-m,1433@test;Encrypt=Optional"), _TSA("sa"), _TSA("Java_1970"), SA_SQLServer_Client);
		//con.setOption(_TSA("MYSQL_OPT_CONNECT_TIMEOUT")) = _TSA("3");
		//con.Connect(_TSA("localhost,13306@test"), _TSA("root"), _TSA(""), SA_MySQL_Client);
		//con.Connect(_TSA("localhost@test"), _TSA("postgres"), _TSA("java"), SA_PostgreSQL_Client);
		//con.Connect(_TSA(""), _TSA(""), _TSA(""), SA_DuckDB_Client);
		//con.setOption(_TSA("ODBCUseNumeric")) = _TSA("1");
		//con.setOption(_TSA("ODBCUseBigint")) = _TSA("1");
		//con.Connect(_TSA("MSAccess"), _TSA(""), _TSA(""), SA_ODBC_Client);
		//con.Connect(_TSA("server=bedlam"), _TSA("sa"), _TSA("java1970"), SA_SQLAnywhere_Client);
		//con.Connect(_TSA("localhost/XEPDB1"), _TSA("yas"), _TSA("java"), SA_Oracle_Client);
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("Microsoft.ACE.OLEDB.16.0");
		//con.Connect(_TSA("Microsoft.ACE.OLEDB.12.0!D:\\src\\SQLAPI\\Sample.accdb@"), _TSA("Admin"), _TSA(""), SA_OLEDB_Client);
		//con.Connect(_TSA("OraOLEDB.Oracle!localhost/freepdb1@"), _TSA("yas"), _TSA("java"), SA_OLEDB_Client);
		//con.Connect(_TSA("localhost/freepdb1"), _TSA("yas"), _TSA("java"), SA_Oracle_Client);
		//con.Connect(_TSA("localhost/free"), _TSA("pcodefr_user"), _TSA("pcodefreaov"), SA_Oracle_Client);
		//con.Connect(_TSA("tcp:127.0.0.1,1433@test3;Encrypt=Optional"), _TSA("sa"), _TSA("Java_1970"), SA_SQLServer_Client);
		//con.setOption(_TSA("UseAPI")) = _TSA("OLEDB");
		//con.setOption(_TSA("OLEDBProvider")) = _TSA("SQLOLEDB");
		//con.setOption(_TSA("SSPROP_INIT_ENCRYPT")) = _TSA("no");
		//con.setOption(_TSA("SQL_COPT_SS_BCP")) = _TSA("SQL_BCP_ON");
		//con.Connect(_TSA("tcp:127.0.0.1,1433@test;Encrypt=Optional"), _TSA("sa"), _TSA("Java_1970"), SA_SQLServer_Client);
		/*con.Connect(_TSA("DSN=MSSQL;Encrypt=Optional"), _TSA("sa"), _TSA("Java_1970"), SA_ODBC_Client,
			[](SAConnection& con, SAConnectionHandlerType_t eHandlerType) {
				if (eHandlerType == SAConnectionHandlerType_t::SA_PreConnectHandler && con.Client() == SA_ODBC_Client)
				{
					ssNCliAPI* pAPI = (ssNCliAPI*)con.NativeAPI();
					ssNCliConnectionHandles* pConHandles = (ssNCliConnectionHandles*)con.NativeHandles();

					SAString sOption = con.Option(_TSA("SQL_COPT_SS_BCP"));
					if (!sOption.IsEmpty())
					{
						void* attrVal = (void*)(0 == sOption.CompareNoCase(_TSA("SQL_BCP_ON")) ? SQL_BCP_ON : SQL_BCP_ON);
						pAPI->Check(pAPI->SQLSetConnectAttrW(pConHandles->m_hdbc, SQL_COPT_SS_BCP, attrVal, SQL_IS_INTEGER), SQL_HANDLE_DBC, pConHandles->m_hdbc);
					}
				}
			});
			*/
		con.Connect(_TSA("localhost@test"), _TSA("postgres"), _TSA("java"), SA_PostgreSQL_Client);
		//con.Connect(_TSA("TEST"), _TSA("db2inst1"), _TSA("password"), SA_DB2_Client);

		cout << "Connected." << endl;
		printVersion(con, "After connection:");

SACommand cmd(&con);

cmd.setCommandText("echo_result_tester", SA_CmdStoredProc);
cmd.Execute();

SAParam* p = &cmd.Param(_T("outint"));
printf("%s = %s\n", p->Name().GetMultiByteChars(),
	p->isNull() ? "NULL" : p->asString().GetMultiByteChars());
p = &cmd.Param(_T("outbig"));
printf("%s = %s\n", p->Name().GetMultiByteChars(),
	p->isNull() ? "NULL" : p->asString().GetMultiByteChars());
p = &cmd.Param(_T("outChar"));
printf("%s = %s\n", p->Name().GetMultiByteChars(),
	p->isNull() ? "NULL" : p->asString().GetMultiByteChars());
p = &cmd.Param(_T("outvarchar"));
printf("%s = %s\n", p->Name().GetMultiByteChars(),
	p->isNull() ? "NULL" : p->asString().GetMultiByteChars());

		if (cmd.isResultSet())
		{
			while (cmd.FetchNext())
			{
				for (int k = 1; k <= cmd.FieldCount(); ++k)
				{
					SAField& f = cmd.Field(k);
					printf("%s = %s\n", f.Name().GetMultiByteChars(),
						f.isNull() ? "NULL" : f.asString().GetMultiByteChars());
				}
			}
		}

		/*
		cmd.setOption(_TSA("UsePrepared")) = _TSA("1");
		cmd.setCommandText(_TSA("select f2, :param11 from t1 where f1=:param1 or f1=1"));
		
		for (int i = 0; i < 10; ++i)
		{
			cmd.Param(_TSA("param1")).setAsLong() = i;
			cmd.Param(_TSA("param11")).setAsLong() = i * 10;
			printf("Execute %d\n", i + 1);

			cmd.Execute();
			while (cmd.FetchNext())
			{
				for (int k = 1; k <= cmd.FieldCount(); ++k)
				{
					SAField& f = cmd.Field(k);
					printf("%s = %s\n", f.Name().GetMultiByteChars(),
						f.isNull() ? "NULL" : f.asString().GetMultiByteChars());
				}
			}
		}
		*/

		printf("OK\n");
	}
	catch (SAException& x)
	{
		printf("ERROR:\n%s\n", x.ErrText().GetMultiByteChars());
	}

	SAGlobals::UnInitialize();

#if defined(_DEBUG) && defined(WIN32)
	_CrtDumpMemoryLeaks();
#endif
	return 0;
}


size_t FromStringWriter(SAPieceType_t& ePieceType,
	void* pBuf, size_t nLen, void* pAddlData)
{
	FromStringWriterData* data = (FromStringWriterData*)pAddlData;
	size_t toWrite = sa_min(nLen, data->data.GetBinaryLength() - data->offset);

	if (toWrite > 0)
		memcpy(pBuf, (const void*)(data->data), toWrite);
	else
		toWrite = 0l;

	if (toWrite < nLen)
		ePieceType = SA_LastPiece;

	data->offset += toWrite;

	return toWrite;
}

void IntoStringReader(
	SAPieceType_t ePieceType,
	void* pBuf,
	size_t nLen,
	size_t nBlobSize,
	void* pAddlData)
{
	SAString* data = (SAString*)pAddlData;
	size_t oldLen = data->GetBinaryLength();
	memcpy((char*)data->GetBinaryBuffer(oldLen + nLen) + oldLen, pBuf, nLen);
	data->ReleaseBinaryBuffer(oldLen + nLen);
}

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

void t1FetchAll(SACommand& cmd) {
	printf("\nStart fetching table t1\n");

	cmd.setCommandText("select f2 from t1 order by f1");
	cmd.Execute();

	while (cmd.FetchNext())
	{
		printf("%s\n", cmd.Field(1).asString().GetMultiByteChars());
	}

	printf("End fetching table t1\n");
}

int main2()
{
	SAOptions saOptions;
	const SAString saStringOption("TheOption");
	const SAString saStringValue("TheValue");

	saOptions.setOption(saStringOption) = saStringValue;

	using Options = std::vector<std::pair<SAString, SAString>>;
	const Options options{
		{ "UseSessionPool", "1" },
		{ "UseSessionPool_Timeout", "10000" },
		{ "UseSessionPool_Min", "10" },
		{ "UseSessionPool_Max", "100" },
		{ "UseSessionPool_Incr", "10" },
	};

	for (const Options::value_type& option : options)
		saOptions.setOption(option.first) = option.second;

	const auto& threadFunction = [&saOptions, &saStringOption](std::uint64_t counter)
	{
		std::cout << "Run thread #" << counter << std::endl;
		saOptions.Option(saStringOption);
	};

	std::vector<std::thread> threads;
	for (std::uint64_t i = 0; i < 350; ++i)
		threads.emplace_back(threadFunction, i);

	for (std::uint64_t i = 0; i < threads.size(); ++i)
		threads[i].join();

	return 0;
}

int main3(int argc, char* argv[]) {
	SAConnection con;
	try {
		con.Connect(_TSA("test.sqlite"), _TSA(""), _TSA(""), SA_SQLite_Client);

		{
			SACommand sqlCreate(&con, _TSA("CREATE TABLE IF NOT EXISTS fetch (a VARCHAR(32), b VARCHAR(32))"));
			sqlCreate.Execute();
			con.Commit();
		}

		{
			SACommand sqlDrop(&con, _TSA("DELETE FROM fetch"));
			sqlDrop.Execute();
			con.Commit();
		}

		{
			SACommand sqlInsert(&con, _TSA("INSERT INTO fetch (a,b) VALUES (:1, :2)"));
			sqlInsert << _TSA("a1") << _TSA("b1");
			sqlInsert.Execute();
			sqlInsert << _TSA("a2") << _TSA("b2");
			sqlInsert.Execute();
			con.Commit();
		}

		{
			SACommand sqlQuery(&con, _TSA("SELECT a, b FROM fetch ORDER BY a ASC, b ASC"));
			sqlQuery.Execute();
			while (sqlQuery.FetchNext()) {
				SAString aValue = sqlQuery[1].asString();
				SAString bValue = sqlQuery[2].asString();
				std::cout << "AValue: "
					<< std::string(aValue.GetMultiByteChars(),
						aValue.GetLength()) << "; BValue: "
					<< std::string(bValue.GetMultiByteChars(),
						bValue.GetLength()) << std::endl;
			}
		}

	}
	catch (SAException& x) {
		printf("ERROR:\n%s\n", x.ErrText().GetMultiByteChars());
	}

	return 1;
}

#include <string>
#include <map>
#include <iostream>
#include <fstream>
#include <string>
#include <SQLAPI.h>

void testUnicodeLower()
{
	try
	{
		SAConnection connection;
		printf("Connect to Oracle...\n");
		connection.Connect(_TSA("kdx"), _TSA("yas"), _TSA("java"), SA_Oracle_Client);
#if defined(SA_UNICODE)
		connection.setOption("OCI_ATTR_CHARSET_FORM") = SAString(_TSA("SQLCS_IMPLICIT"));
#endif

		const std::size_t fileSize = 4382592;
		std::string characters;
		characters.resize(fileSize);
		{
			const std::string fileName("Unicode.txt");
			std::ifstream in(fileName, std::ios::in | std::ios::binary);
			if (!in.is_open())
				throw std::runtime_error("Opening of " + fileName + " failed!");
			in.read((char*)characters.data(), fileSize);
			if (in.fail() && !in.eof())
				throw std::runtime_error("Reading from " + fileName + " failed!");
		}

		using CharacterInfos = std::map<std::size_t, std::pair<std::size_t, std::size_t>>;
		const CharacterInfos characterInfos{
			{ 1, { 128, 4000 } }, // 1 iteration
			{ 2, { 1920, 2000 } }, // 1 iteration
			{ 3, { 61440, 1333 } }, // 138+1 iterations (last has 366 bytes, 122 characters)
			{ 4, { 1048576, 1000 } }, // 1048+1 iterations (last has 2304 bytes, 576 characters)
		};

		const auto& toTextSAString = [](const std::string& p_str) -> SAString
		{
#if defined(SA_UNICODE)
			SAString result;
			result.SetUTF8Chars(p_str.c_str(), p_str.size());
			return result;
#else
			return SAString(p_str.c_str(), p_str.size());
#endif
		};

		std::size_t index = 0U;
		for (const CharacterInfos::value_type& characterInfo : characterInfos)
		{
			const std::size_t bytesPerCharacter = characterInfo.first;
			const std::size_t numberOfCharacters = characterInfo.second.first;
			const std::size_t characterLimit = characterInfo.second.second;
			for (std::size_t c = 0; c < numberOfCharacters;)
			{
				const std::size_t charactersToAdd = std::min(numberOfCharacters - c, characterLimit);
				c += charactersToAdd;
				const std::size_t bytesToAdd = charactersToAdd * bytesPerCharacter;
				const std::string input = characters.substr(index, bytesToAdd);
				index += bytesToAdd;

				SACommand command(&connection, _TSA("SELECT LOWER(:1) AS RESULT__ FROM DUAL"));
				// command.setOption("PreFetchRows") = toTextSAString("100"); // --> this line determines if "ORA-01406: fetched column value was truncated" is triggered!
				SAString sInput = toTextSAString(input);
				//command.Param(1).setAsCLob() = sInput;
				command.Param(1).setAsString() = sInput;
				std::cout << "Input size: " << sInput.GetLength() << "... ";
				command.Execute();
				std::cout << "executed ... output size = " << command.Field("RESULT__").FieldSize() << " ... ";
				if (command.FetchNext())
				{
					std::cout << "fetched ... " << std::endl;
					const SAString result = command.Field("RESULT__").asString();
					if (result.GetLength() < 50U || 0 != result.CompareNoCase(sInput))
					{
						std::cout << "Incorrect result!" << std::endl;
						std::cout << "IN: " << sInput.GetMultiByteChars() << std::endl;
						std::cout << "OUT(" << result.GetLength() << "): " << result.GetMultiByteChars() << std::endl;
					}
				}

			}
		}
		connection.Disconnect();

	}
	catch (const SAException& e)
	{
		std::cout << "An exception occurred!" << std::endl;
#if defined(SA_UNICODE)
		std::cout << e.ErrText().GetUTF8Chars() << std::endl;
#else
		std::cout << e.ErrText().GetMultiByteChars() << std::endl;
#endif
	}
}

int main()
{
	setlocale(LC_ALL, "");

	try
	{
		testUnicodeLower();
		return EXIT_SUCCESS;
	}
	catch (const std::exception& e) {
		std::cout << e.what() << std::endl;
	}
	return EXIT_FAILURE;
}

int mainX(int argc, char** argv)
{
#if defined(_DEBUG) && defined(WIN32)
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	setlocale(LC_ALL, "");

	SAGlobals::Initialize();

	SAString s1(_TSA("111"));
	SAString s2(s1);
	SAString s3;
	s3 = s1;
	s3 = _TSA("222");
	SAString s4;
	SAString s5(s4);

	// main block
	{
		//SAPI api;

		SACommand cmd;

		SAConnection con;

		//con.setAPI(&api);

		//api.setClient(SA_SQLServer_Client);

		cmd.setConnection(&con);

		try
		{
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
			//con.Connect(_TSA("ol_informix1210"), _TSA("yas"), _TSA("Cthdthjr"), SA_Informix_Client);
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
			//con.Connect(_TSA("localhost@test"), _TSA("root"), _TSA(""), SA_MySQL_Client);
			//con.Connect(_TSA("d:/test.db"), _TSA(""), _TSA(""), SA_SQLite_Client);

			//con.setOption(_TSA("UseAPI")) = ("OLEDB");
			//mssqlsnapshot(con);
			//con.Disconnect();
			//mssqlsnapshot(con);

			//con.setOption(_TSA("ODBCUseNumeric")) = _TSA("1");

			//con.Connect(_TSA("bedlam-m\\SQL2017@test"), _TSA("sa"), _TSA("java"), SA_SQLServer_Client);

			//con.setOption(_TSA("CharacterSet")) = _TSA("utf8mb4");
			//con.Connect(_TSA("localhost@test"), _TSA("root"), _TSA(""), SA_MySQL_Client);
			con.Connect(_TSA("kdx"), _TSA("yas"), _TSA("java"), SA_Oracle_Client);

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

			/*
			CREATE OR REPLACE PROCEDURE PR1(v_In IN VARCHAR2, v_Out OUT CLOB) IS
			BEGIN
			v_Out := 'test';
			END;
			/
			for (int i = 0;; ++i)
			{
				cmd.setCommandText(_TSA("PR1"));
				cmd.Param(_TSA("v_In")).setAsString() = _TSA("test");
				cmd.Execute();
				SAString res = cmd.Param(_TSA("v_Out")).asCLob();
				printf("RESULT(%6d):\n%s\n", i, res.GetMultiByteChars());
			}
						*/

			cmd.setCommandText(_TSA("select * from t1"));
			cmd.Execute();
			while (cmd.FetchNext())
			{
				for (int i = 1; i <= cmd.FieldCount(); ++i)
					printf("%s = %s\n", cmd[i].Name().GetMultiByteChars(), cmd[i].asString().GetMultiByteChars());
				printf("\n\n");
			}
		}
		catch (SAException& x)
		{
			printf("ERROR:\n%s\n", x.ErrText().GetMultiByteChars());
		}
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
	SAString* data = (SAString*)pAddlData;
	memcpy(pBuf, (const void*)(*data), nLen);
	ePieceType = SA_LastPiece;
	return nLen;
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


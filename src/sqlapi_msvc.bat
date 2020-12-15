@echo off

rem Register Environment variables for MSVC
rem call "C:\Program Files (x86)\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT"
rem call "C:\Program Files\Microsoft Visual Studio .NET\VC7\Bin\VCVARS32.BAT"
rem call "C:\Program Files\Microsoft Visual Studio .NET 2003\VC7\Bin\VCVARS32.BAT"
rem call "C:\Program Files\Microsoft Visual Studio 8\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 8\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86_amd64
rem call "c:\Program Files (x86)\Microsoft Visual Studio 14.0\VC\vcvarsall.bat" x86
rem call "c:\Program Files (x86)\Microsoft Visual Studio 14.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x86_X64
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" amd64

rem ***********************************
rem Special build configuration defines
rem ***********************************
rem CFG=(release|debug)
rem CFG_LINK=(dynamic|static)
rem SA_DEFINE=SA_NO_TRIAL
rem ***********************************
rem SA_64BIT		build 64-bit version
rem ***********************************
rem SA_CLIENT_ALL	build all DBMS support
rem SA_CLIENT_IBASE	build InterBase/Firebird support
rem SA_CLIENT_ODBC	build ODBC support
rem SA_CLIENT_ORACLE	build Oracle support
rem SA_CLIENT_MSSQL	build MS SQLServer support
rem SA_CLIENT_SQLBASE	build SQLBase support
rem SA_CLIENT_INFORMIX	build Informix support
rem SA_CLIENT_DB2	build DB2 support
rem SA_CLIENT_SYBASE	build Sybase support
rem SA_CLIENT_MYSQL	build MySQL support
rem SA_CLIENT_PGSQL	build PostgreSQL support
rem SA_CLIENT_SQLITE	build SQLite support
rem SA_CLIENT_ASA	build SQL Anywhere support
rem SA_CLIENT_CUBESQL   build CubeSQL support
rem ***********************************
rem SA_RUNTIME=(dynamic|static)	build with static/dynamic RTL/LIBC
rem SA_UNICODE		build UNICODE version
rem SA_NO_OLEDB		disable MSSQL OLEDB client
rem SA_NO_SQLNCLI	disable MSSQL SQLNCLI client
rem ***********************************
rem Some features
rem SA_PARAM_USE_DEFAULT	Use default parameter values with procedures (by default they are NULL)
rem ***********************************
rem Link SQLAPI++ with real DBMS include files (don't use includes provided by SQLAPI++)
rem SA_INCLUDES_SYBASE	specify Sybase include folder
rem ***********************************
rem Link SQLAPI++ with DBMS client libraries (don't load them at runtime, experimental)
rem SA_STATIC_INFORMIX	with Informix ODBC/CLI
rem SA_STATIC_DB2	with DB2 CLI
rem SA_STATIC_ORACLE	with Oracle OCI
rem SA_STATIC_MYSQL	with MySQL client library
rem SA_STATIC_SQLITE	with SQLite client library
rem SA_STATIC_SYBASE	with Sybase Open Client library
rem SA_STATIC_PGSQL	with PostgreSQL libpq
rem SA_STATIC_CUBESQL	with CubeSQL sources
rem ***********************************
rem SA_MANIFEST_EMB	with embedded manifest
rem SA_STRING_EXT	Use some modern SAString modifications
rem SA_THROW_WRONG_DATA_EXCEPTION Throw SAException when value assigned is not correct
rem ***********************************
rem SA_USE_PCH		Use precompiled headers
rem ***********************************
rem SA_SYBASE_LARGE_IDENTIFIERS  turn off OCS compatibility mode
rem ***********************************
rem SA_CUBESQL_SRCDIR folder with CubeSQL SDK sources
rem ***********************************
rem SA_INFORMIX_ODBC64
rem SA_DB2_ODBC64
rem ***********************************
rem SA_USE_OLD_MYSQL_H	Use old MySQL headers (for old compilers)
rem ***********************************

set SA_OPTIONS=SA_CLIENT_ALL=1 SA_64BIT=1 SA_DEFINE=SA_NO_TRIAL SA_USE_PCH=1 SA_UNICODE=1

echo ---------------------------------
echo --- Building SQLAPI++ release ---
echo ---------------------------------
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo -------------------------------
echo --- Building SQLAPI++ debug ---
echo -------------------------------
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


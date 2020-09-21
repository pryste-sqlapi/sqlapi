@echo off
set path=D:\MinGW\latest\bin;%PATH%
rem set path=D:\MinGW\5.1.0-tdm64\bin;%PATH%
rem set path=D:\MinGW\5.1.0-tdm\bin;%PATH%
rem set path=D:\MinGW\4.9.2-tdm64\bin;%PATH%
rem set path=d:\mingw\4.7.2\bin;%PATH%
rem set path=d:\mingw\4.6.2\bin;%PATH%
rem set path=d:\mingw\4.5.1\bin;%PATH%
rem set path=d:\mingw\4.4.1\bin;%PATH%
rem set path=d:\mingw\3.4.2\bin;%PATH%
rem set path=c:\Dev-Cpp\bin;%PATH%
rem set PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%
rem set path=c:\mingw\bin;%PATH%
rem set path=C:\Program Files (x86)\CodeBlocks\MinGW\bin;%PATH%

rem ***********************************
rem Special build configuration defines
rem ***********************************
rem CFG=(release|debug)
rem CFG_LINK=(dynamic|static)
rem SA_DEFINE=SA_NO_TRIAL
rem ***********************************
rem SA_64BIT		build 64-bit version
rem SA_32BIT		build 32-bit version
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
rem SA_CLIENT_CUBESQL build CubeSQL support
rem ***********************************
rem SA_UNICODE		build UNICODE version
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

set SA_OPTIONS=SA_CLIENT_ALL=1 SA_DEFINE=SA_NO_TRIAL SA_USE_PCH=1 SA_32BIT=1 SA_UNICODE=1

echo ------------------------
echo --- Building release ---
echo -----------------------
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all	
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all	

echo ----------------------
echo --- Building debug ---
echo ----------------------
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all	
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all	

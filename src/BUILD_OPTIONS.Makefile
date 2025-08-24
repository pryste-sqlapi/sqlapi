# ***********************************
# SA_CLIENT_ALL	build all DBMS support
# SA_CLIENT_IBASE	build InterBase/Firebird support
# SA_CLIENT_ODBC	build ODBC support
# SA_CLIENT_ORACLE	build Oracle support
# SA_CLIENT_SQLBASE	build SQLBase support
# SA_CLIENT_MSSQL	build MS SQLServer support
# SA_CLIENT_INFORMIX	build Informix support
# SA_CLIENT_DB2	build DB2 support
# SA_CLIENT_SYBASE	build Sybase support
# SA_CLIENT_MYSQL	build MySQL support
# SA_CLIENT_MARIADB	build MariaDB support
# SA_CLIENT_PGSQL	build PostgreSQL support
# SA_CLIENT_SQLITE	build SQLite support
# SA_CLIENT_ASA	build SQL Anywhere support
# SA_CLIENT_CUBESQL   build CubeSQL support
# SA_CLIENT_DUCKDB	build DuckDB support
# SA_CLIENT_OLEDB build OLEDB support

SA_CLIENT_ALL=1

# ***********************************
# SA_RUNTIME=(dynamic|static)	build with static/dynamic RTL/LIBC
# SA_USE_PCH		Use precompiled headers
# SA_MANIFEST_EMB	with embedded manifest (Windows)
# SA_UNICODE		build UNICODE version
# SA_USE_STL		compile with STL
# SA_CPP_STD		compile with option that set C++ language version (for example c++11)
# SA_USE_MSC_CRTDBG use MSVC CRT debug header (for built-in memory leak detection)
# SA_USE_CLR		build .NET wrapper with MSVS C++/CLI 
# SA_USE_PTHREAD	build thread safe library (Linux/Unix: with pthread library)
# SA_CPPFLAGS		additional C++ preprocessor options
# SA_CFLAGS			additional C preprocessor options
# SA_LDFLAGS		additional linking options
# SA_INTERNAL_STRTOULL
# SA_DISABLE_ATOMIC_HEADER	disable <atomic> using for SAString thread-safe
# SA_USE_PTHREAD_FOR_ATOMIC	use SAMutex for SAString thread-safe (when atomic is disabled)

#SA_USE_PCH=1

# ***********************************
# Features
# SA_PARAM_USE_DEFAULT	Use default parameter values with procedures (by default they are NULL)
# SA_STRING_EXT	Use some modern SAString modifications
# SA_THROW_WRONG_DATA_EXCEPTION Throw SAException when value assigned is not correct
# SA_STR_SAFE_CONVERT_DATA Use mutex for SAString data convertion
# SA_MYSQL_CACHE_KILL_CRED - cache MySQL/MariaDB connection credentials for KILL command  

SA_STRING_EXT=1
SA_MYSQL_CACHE_KILL_CRED=1

# ***********************************
# Link SQLAPI++ with DBMS client libraries (don't load them at runtime, experimental)
# SA_STATIC_INFORMIX	with Informix ODBC/CLI
# SA_STATIC_DB2	with DB2 CLI
# SA_STATIC_ORACLE	with Oracle OCI
# SA_STATIC_MYSQL	with MySQL client library
# SA_STATIC_MARIADB	with MariaDB client library
# SA_STATIC_SQLITE	with SQLite client library
# SA_STATIC_SYBASE	with Sybase Open Client library
# SA_STATIC_PGSQL	with PostgreSQL libpq
# SA_STATIC_CUBESQL	with CubeSQL sources
# SA_STATIC_ODBC	with ODBC library
# SA_STATIC_MSSQL	with SQLServer ODBC library

# ***********************************
# Link SQLAPI++ with real DBMS include files (don't use includes provided by SQLAPI++)
# SA_INCLUDES_SYBASE	specify Sybase include folder
# SA_INCLUDES_ODBC	specify ODBC include folder (-I<PATH>)
# SA_INCLUDES_DB2     specify DB2 include folder  (-I<PATH>)
# SA_INCLUDES_INFORMIX    specify Informix include folder  (-I<PATH>)

# ***********************************
# SA_SYBASE_LARGE_IDENTIFIERS  turn off OCS compatibility mode

# ***********************************
# SA_NO_OLEDB		disable MSSQL OLEDB client
# SA_NO_SQLNCLI	disable MSSQL SQLNCLI client

# ***********************************
# SA_CUBESQL_SRCDIR folder with CubeSQL SDK sources

# ***********************************
# SA_INFORMIX_ODBC64
# SA_DB2_ODBC64

# ***********************************
# SA_USE_OLD_MYSQL_H	Use old MySQL headers (for old compilers)

# ***********************************
# SA_ODBC_SQL_WCHART_CONVERT (0|1) user UTF-16 or wchar_t for SQLWCHAR data type (Linux/Unix)

SA_ODBC_SQL_WCHART_CONVERT=0

# SQLAPI build options configuration
# ***********************************

# Special vendor platform suffix, defined by default in Makefile as 'win' or 'linux'
# Can be modified here to change the vendors SDK folders structure
#SA_INCLUDE_SUFFIX=win

# Build InterBase/Firebird support
# ***********************************
#SA_CLIENT_IBASE=1
SA_INCLUDES_IBASE_DIR=../vendors/ibase/include

# Build ODBC support
# ***********************************
SA_CLIENT_ODBC=1
SA_INCLUDES_ODBC_DIR=../vendors/odbc/$(SA_INCLUDE_SUFFIX)/include
# SA_ODBC_SQL_WCHART_CONVERT (0|1) user UTF-16 or wchar_t for SQLWCHAR data type (Linux/Unix)
SA_ODBC_SQL_WCHART_CONVERT=0
# ***********************************
# Link with ODBC library
#SA_STATIC_ODBC=1
#SA_STATIC_ODBC_DIR=../vendors/odbc/$(SA_INCLUDE_SUFFIX)/lib

# Build Oracle support
# ***********************************
SA_CLIENT_ORACLE=1
SA_INCLUDES_ORACLE_DIR=../vendors/oracle/$(SA_INCLUDE_SUFFIX)/include
# ***********************************
# Link with Oracle OCI
#SA_STATIC_ORACLE=1
#SA_STATIC_ORACLE_DIR=../vendors/oracle/$(SA_INCLUDE_SUFFIX)/lib

# Build SQLBase support
# ***********************************
#SA_CLIENT_SQLBASE=1
SA_INCLUDES_SQLBASE_DIR=../vendors/sqlbase/include

# Build MS SQLServer support
# ***********************************
SA_CLIENT_MSSQL=1
SA_INCLUDES_MSSQL_DIR=../vendors/mssql/$(SA_INCLUDE_SUFFIX)/include
# Disable MSSQL OLEDB client
#SA_NO_OLEDB=1
# Disable MSSQL SQLNCLI client
#SA_NO_SQLNCLI=1
# ***********************************
# Link with SQLServer ODBC library
#SA_STATIC_MSSQL=1
#SA_STATIC_MSSQL_DIR=../vendors/mssql/$(SA_INCLUDE_SUFFIX)/lib

# Build Informix support
# ***********************************
#SA_CLIENT_INFORMIX=1
SA_INCLUDES_INFORMIX_DIR=../vendors/informix/include
# Special option for 64-bit ODBC types used with Informix
#SA_INFORMIX_ODBC64=1
# ***********************************
# Link with Informix ODBC/CLI
#SA_STATIC_INFORMIX=1
#SA_STATIC_INFORMIX_DIR=../vendors/informix/lib

# Build DB2 support
# ***********************************
#SA_CLIENT_DB2=1
SA_INCLUDES_DB2_DIR=../vendors/db2/$(SA_INCLUDE_SUFFIX)/include
# Special option for 64-bit ODBC types used with DB2
#SA_DB2_ODBC64=1
# Link with DB2 CLI
#SA_STATIC_DB2=1
#SA_STATIC_DB2_DIR=../vendors/db2/$(SA_INCLUDE_SUFFIX)/lib

# Build Sybase ASE support
# ***********************************
#SA_CLIENT_SYBASE=1
SA_INCLUDES_SYBASE_DIR=../vendors/sybase/include
# Turn off OCS compatibility mode
#SA_SYBASE_LARGE_IDENTIFIERS=1
# Link with Sybase Open Client library
#SA_STATIC_SYBASE=1
#SA_STATIC_SYBASE_DIR=../vendors/sybase/$(SA_INCLUDE_SUFFIX)/lib

# Build MySQL support
# ***********************************
#SA_CLIENT_MYSQL=1
SA_INCLUDES_MYSQL_DIR=../vendors/mysql/include
# Cache MySQL/MariaDB connection credentials for KILL command  
SA_MYSQL_CACHE_KILL_CRED=1
# Link with MySQL Client library
#SA_STATIC_MYSQL=1
#SA_STATIC_MYSQL_DIR=../vendors/mysql/$(SA_INCLUDE_SUFFIX)/lib

# Build MariaDB support
# ***********************************
SA_CLIENT_MARIADB=1
SA_INCLUDES_MARIADB_DIR=../vendors/mariadb/$(SA_INCLUDE_SUFFIX)/include
# Link with MariaDB Client library
#SA_STATIC_MARIADB=1
#SA_STATIC_MARIADBL_DIR=../vendors/mariadb/$(SA_INCLUDE_SUFFIX)/lib

# Build PostgreSQL support
# ***********************************
SA_CLIENT_PGSQL=1
SA_INCLUDES_PGSQL_DIR=../vendors/pgsql/include
# Link with PostgreSQL libpq
#SA_STATIC_PGSQL=1
#SA_STATIC_PGSQL_DIR=../vendors/pqsql/$(SA_INCLUDE_SUFFIX)/lib

# Build SQLite support
# ***********************************
#SA_CLIENT_SQLITE=1
SA_INCLUDES_SQLITE_DIR=../vendors/sqlite/include
# Link with SQLite library
#SA_STATIC_SQLITE=1

# Build SQL Anywhere  support
# ***********************************
#SA_CLIENT_ASA=1
SA_INCLUDES_ASA_DIR=../vendors/asa/include
# Link with SQLite library
#SA_STATIC_ASA=1
#SA_STATIC_ASA_DIR=../vendors/asa/$(SA_INCLUDE_SUFFIX)/lib

# Build CubeSQL  support
# ***********************************
#SA_CLIENT_CUBESQL=1
SA_INCLUDES_CUBESQL_DIR=../vendors/cubesql/include
# Link with CubeSQL library
#SA_STATIC_CUBESQL=1
# Folder with CubeSQL SDK sources (defaults: "C:/Program Files/SQLabs/cubeSQL/Clients/C SDK/sdk" or "/opt/cubesql/clients/C SDK/sdk")
#SA_CUBESQL_SRCDIR=../vendors/cubesql/src

# Build DuckDB support
# ***********************************
#SA_CLIENT_DUCKDB=1
SA_INCLUDES_DUCKDB_DIR=../vendors/duckdb/include

# Build OLEDB support
# ***********************************
SA_CLIENT_OLEDB=1

# Common build options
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

# Features
# ***********************************
# SA_PARAM_USE_DEFAULT	Use default parameter values with procedures (by default they are NULL)
# SA_STRING_EXT	Use some modern SAString modifications
# SA_THROW_WRONG_DATA_EXCEPTION Throw SAException when value assigned is not correct
# SA_STR_SAFE_CONVERT_DATA Use mutex for SAString data convertion
SA_STRING_EXT=1

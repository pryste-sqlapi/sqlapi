# SQLAPI++

SQLAPI++ is a C++ library for accessing SQL databases. It provides a single API
over the native client libraries of each database, so the same code works with
Oracle, SQL Server, DB2, PostgreSQL, MySQL and the others listed below.

SQLAPI++ loads the database client libraries at run time. Your application needs
the client software for the databases it connects to, but no other drivers,
OLE DB providers or ODBC configuration.

## Supported databases

Oracle, Microsoft SQL Server (ODBC and OLE DB), IBM DB2, Informix, SAP/Sybase ASE,
SQL Anywhere, InterBase/Firebird, SQLBase, MySQL, MariaDB, PostgreSQL, SQLite,
cubeSQL, DuckDB, and any database through ODBC or OLE DB.

Platforms: Windows, Linux and other Unix systems, and macOS.

## Example

```cpp
#include <stdio.h>
#include <SQLAPI.h>

int main()
{
    SAConnection con;
    SACommand cmd(&con, _TSA("select id, name from employees"));

    try
    {
        con.Connect(_TSA("test"), _TSA("tester"), _TSA("tester"), SA_Oracle_Client);

        cmd.Execute();
        while (cmd.FetchNext())
        {
            printf("%d: %s\n",
                cmd.Field(_TSA("id")).asInt32(),
                cmd.Field(_TSA("name")).asString().GetMultiByteChars());
        }
    }
    catch (SAException& x)
    {
        printf("%s\n", x.ErrText().GetMultiByteChars());
    }
    return 0;
}
```

More examples are in [`samples/`](samples/) (start with `step1.cpp` … `step7.cpp`)
and in the [tutorial](https://www.sqlapi.com/HowTo/).

## Building

The makefiles and build scripts are in [`src/`](src/). Pass build options on the
`make` (or `nmake`) command line:

```sh
# Linux, all databases, 64-bit, release, shared library
cd src
make SA_CLIENT_ALL=1 SA_64BIT=1 CFG=release CFG_LINK=dynamic

# macOS
make -f Makefile.clang SQLAPI_OS=SQLAPI_OSX SA_CLIENT_ALL=1 CFG=release
```

```bat
rem Windows, Visual Studio developer command prompt
cd src
nmake /f Makefile.mvc SA_CLIENT_ALL=1 SA_64BIT=1 CFG=release CFG_LINK=dynamic
```

Ready-made scripts for each compiler are in `src/` as well (`sqlapi_gcc`,
`sqlapi_msvc.bat`, `sqlapi_mingw.bat`, `sqlapi_bcc.bat`, …), and
[`src/BUILD_OPTIONS.Makefile`](src/BUILD_OPTIONS.Makefile) describes every option.
See [Building SQLAPI++](https://www.sqlapi.com/ApiDoc/build-lib/) and
[Compiling & Linking](https://www.sqlapi.com/ApiDoc/build-app/) for details.

## Documentation

- [Documentation and class reference](https://www.sqlapi.com/ApiDoc/)
- [Server-specific guides](https://www.sqlapi.com/ApiDoc/servers/)
- [FAQ](https://www.sqlapi.com/Support/faq/)
- [Release notes](doc/ReadMe.txt)

## Support and contributing

Report bugs and ask questions in [GitHub Issues](../../issues). Pull requests are
welcome: see [CONTRIBUTING.md](CONTRIBUTING.md). To report a security problem,
see [SECURITY.md](SECURITY.md).

Customers whose prepaid upgrade period runs past January 1, 2027 can keep using
email support at support@sqlapi.com until that period ends.

## License

SQLAPI++ is released under the [MIT License](LICENSE).

Third-party files keep their own licenses:

- `src/utf8.c`, `src/utf8.h`: Copyright (c) 2007 Alexey Vatchenko, ISC-style
  license (see the file headers).
- `include/<database>/`: client API headers published by the database vendors,
  under their own terms.

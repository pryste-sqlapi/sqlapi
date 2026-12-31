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

The build needs the header files of each database's client SDK. They are not in
this repository: the scripts in [`vendors/`](vendors/) download them from the
vendors, under the vendors' own licenses. Run the script once, then build in
[`src/`](src/):

```sh
# Linux and macOS: download the SDK headers
cd vendors
sh getAll.sh
cd ../src

# Linux, 64-bit, release, shared library
make SA_64BIT=1 CFG=release CFG_LINK=dynamic

# macOS
make -f Makefile.clang SQLAPI_OS=SQLAPI_OSX CFG=release
```

```bat
rem Windows, Visual Studio developer command prompt
cd vendors
call getAll.cmd
cd ..\src
nmake /f Makefile.mvc SA_64BIT=1 CFG=release CFG_LINK=dynamic
```

[`src/BUILD_OPTIONS.Makefile`](src/BUILD_OPTIONS.Makefile) lists the databases to
build and where their headers are. To leave a database out, comment out its
`SA_CLIENT_...=1` line. InterBase/Firebird, SQLBase, Informix, DB2, Sybase ASE and
SQL Anywhere are off by default, and `getAll` does not download their SDKs: get the
SDK yourself, put its headers in the folder named in that file, and uncomment the
line.

Ready-made scripts for each compiler are in `src/` as well (`sqlapi_gcc`,
`sqlapi_msvc.bat`, `sqlapi_mingw.bat`, `sqlapi_bcc.bat`, …).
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

The MIT License also applies to the earlier versions tagged in this repository
(5.0.0 to 5.5.0). It replaces the shareware license in their `doc/license.txt`.
Those tags no longer include the database SDK headers, so you need to supply them
to build an old version.

Third-party files keep their own licenses:

- `src/utf8.c`, `src/utf8.h`: Copyright (c) 2007 Alexey Vatchenko, ISC-style
  license (see the file headers).

# Contributing to SQLAPI++

Thanks for helping improve SQLAPI++. Bug reports, fixes and support for new
database versions are all welcome.

## Reporting a bug

Open a [GitHub issue](../../issues) and include:

- SQLAPI++ version (see `doc/ReadMe.txt`), compiler and operating system
- the database server and client library versions
- a short code sample that shows the problem, and the full error text

For security problems, follow [SECURITY.md](SECURITY.md) instead of opening a
public issue.

## Pull requests

- Keep each pull request to one change, and describe what it fixes and how you
  tested it (which databases, compilers and platforms).
- Follow the style of the surrounding code: tabs for indentation, the existing
  naming (`SAConnection`, `SACommand`, `m_` members) and the `_TSA()` macro for
  string literals.
- The library has to keep building with the compilers it supports (MSVC, MinGW,
  Embarcadero C++, gcc, clang), so avoid compiler-specific features unless they
  are guarded.
- Add a line describing the change under the next version in `doc/ReadMe.txt`,
  in the same form as the existing entries (`-- Oracle: ...`).

## License of contributions

By submitting a contribution you agree that it is licensed under the
[MIT License](LICENSE), the same license as the rest of SQLAPI++.

@echo off

set ANAME=sqlapi%SUBVER%-%SQLAPI_VERSION%.exe

if exist %DSTDIR%\%ANAME% del /f /q %DSTDIR%\%ANAME%
%SEVENZIP% a -r -sfx7z.sfx %DSTDIR%\%ANAME% %SRCDIR%
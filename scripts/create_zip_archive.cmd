@echo off

set ANAME=sqlapi%SUBVER%-%SQLAPI_VERSION%.zip

if exist %DSTDIR%\%ANAME% del /f /q %DSTDIR%\%ANAME%
%SEVENZIP% a -r -tZIP %DSTDIR%\%ANAME% %SRCDIR%
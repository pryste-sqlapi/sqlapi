@echo off
echo ------------------------------------------------
echo ------ Copy include files ... ------------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.h %DSTDIR%\


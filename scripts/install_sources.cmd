@echo off
echo ------------------------------------------------
echo ------ Copy source files ... ------------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.h %DSTDIR%\
copy %SRCDIR%\*.cpp %DSTDIR%\
if exist %SRCDIR%\*.c copy %SRCDIR%\*.c %DSTDIR%\
copy %SRCDIR%\*.rc %DSTDIR%\
copy %SRCDIR%\*.bat %DSTDIR%\
copy %SRCDIR%\sqlapi_* %DSTDIR%\
copy %SRCDIR%\Makefile %DSTDIR%\
copy %SRCDIR%\Makefile.* %DSTDIR%\

mkdir %DSTDIR%\build
copy  %SRCDIR%\build\*.*  %DSTDIR%\build\



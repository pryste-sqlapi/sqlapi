@echo off
echo ------------------------------------------------
echo ------ Copy samples files ... ------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.cpp %DSTDIR%\
copy %SRCDIR%\*.bat %DSTDIR%\
copy %SRCDIR%\*.txt %DSTDIR%\
copy %SRCDIR%\sqltest_* %DSTDIR%\
copy %SRCDIR%\Makefile %DSTDIR%\
copy %SRCDIR%\Makefile.* %DSTDIR%\

mkdir %DSTDIR%\build
copy  %SRCDIR%\build\*.*  %DSTDIR%\build\



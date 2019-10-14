@echo off

call settings.cmd

echo ----------------------------------
echo --- Install distribution files ---
echo ----------------------------------

set MDSTDIR=.\SQLAPI
if exist %MDSTDIR% rmdir /s /q %MDSTDIR%

set DSTDIR=.\SQLAPI\include
set SRCDIR=..\include
call install_headers.cmd

set DSTDIR=.\SQLAPI\src
set SRCDIR=..\src
call install_sources.cmd

set DSTDIR=.\SQLAPI\samples
set SRCDIR=..\samples
call install_samples.cmd

set DSTDIR=.\SQLAPI
copy ..\doc\*.* %DSTDIR%\
mkdir %DSTDIR%\bin
mkdir %DSTDIR%\lib
copy ..\lib\index.txt %DSTDIR%\lib\index.txt
copy ..\bin\index.txt %DSTDIR%\bin\index.txt

rem set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_CLIENT_ALL=1
rem call install_build.cmd

set SUBVER=_src
set SRCDIR=.\SQLAPI
set DSTDIR=..\
call create_zip_archive.cmd


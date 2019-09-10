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

set SA_OPTIONS_BASE=SA_DEFINE=SA_TRIAL SA_CLIENT_ALL=1 SA_USE_PCH=1
call install_build.cmd

if exist %MDSTDIR%\src rmdir /s /q %MDSTDIR%\src

set SUBVER=_trial
set SRCDIR=.\SQLAPI
set DSTDIR=..\
call create_archive.cmd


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
set SRCDIR=..\doc\Examples
call install_examples.cmd

set DSTDIR=.\SQLAPI\doc
set SRCDIR=..\doc
call install_docs.cmd

set DSTDIR=.\SQLAPI
copy ..\doc\*.txt %DSTDIR%\
mkdir %DSTDIR%\bin
mkdir %DSTDIR%\lib
copy ..\lib\index.txt %DSTDIR%\lib\index.txt
copy ..\bin\index.txt %DSTDIR%\bin\index.txt



set SAVE_PATH=%PATH%
cd .\SQLAPI\src

set SA_OPTIONS=SA_DEFINE=SA_TRIAL SA_CLIENT_ALL=1 SA_USE_PCH=1 SA_64BIT=1
set SA_SAMPLE_OPTIONS=SA_64BIT=1

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder) XE7 x86-64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=SA_DEFINE=SA_TRIAL SA_CLIENT_ALL=1 SA_USE_PCH=1
set SA_SAMPLE_OPTIONS=

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder) XE7 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd


set PATH=%SAVE_PATH%
cd ..\..\

if exist %MDSTDIR%\src rmdir /s /q %MDSTDIR%\src

set SUBVER=_trial_bcc-cbxe7
set SRCDIR=.\SQLAPI
set DSTDIR=..\
call create_archive.cmd


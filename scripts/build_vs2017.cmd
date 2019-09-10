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


set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_CLIENT_ALL=1 SA_USE_PCH=1

set SAVE_PATH=%PATH%
cd .\SQLAPI\src

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2017 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\x86_64
set PATH=%SAVE_PATH%
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2017 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=
set PATH=%SAVE_PATH%
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

set PATH=%SAVE_PATH%
cd ..\..\

rem if exist %MDSTDIR%\src rmdir /s /q %MDSTDIR%\src

set SUBVER=_trial_vs2015
set SRCDIR=.\SQLAPI
set DSTDIR=..\
call create_archive.cmd


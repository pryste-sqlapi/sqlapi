@echo off

rem Register Environment variables for Borland C++ (modern bcc64x compiler)
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\23.0"
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\37.0"
PATH=%BCCDIR%\Bin64;%BCCDIR%\Bin

rem ***********************************
rem Special build configuration defines
rem ***********************************
rem SA_DEFINE=SA_NO_TRIAL
rem ***********************************
rem CFG=(release|debug)
rem CFG_LINK=(dynamic|static)
rem ***********************************
rem SA_32BIT		build 32-bit version
rem SA_64BIT		build 64-bit version
rem ***********************************
rem SA_UNICODE		build UNICODE version
rem ***********************************
rem
rem !!! More options can be found and defined in $(SA_BUILD_OPTIONS) file

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_64BIT=1 SA_UNICODE=1 SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile

echo ------------------------------------------
echo --- Building SQLAPI++ release
echo ------------------------------------------
make /f Makefile.bccx CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bccx CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo ------------------------------------------
echo --- Building SQLAPI++ debug
echo ------------------------------------------
make /f Makefile.bccx CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bccx CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


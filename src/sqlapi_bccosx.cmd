@echo off

rem Register Environment variables for Borland C++
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\14.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\16.0"
rem PATH=%BCCDIR%\Bin;%PATH%
rem Borland C++ 5.0 tools can fail because of too long %PATH% variable
PATH=%BCCDIR%\Bin

rem ***********************************
rem Special build configuration defines
rem ***********************************
rem SA_DEFINE=SA_NO_TRIAL
rem ***********************************
rem CFG=(release|debug)
rem CFG_LINK=(dynamic|static)
rem ***********************************
rem SA_UNICODE		build UNICODE version
rem ***********************************
rem !!! More options description can be found and defined in $(SA_BUILD_OPTIONS) file

set SYSROOT="D:\yas\Documents\Embarcadero\Studio\SDKs\MacOSX10.10.3.sdk"

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_UNICODE=1 SA_SYSROOT=%SYSROOT% SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile

echo ------------------------------------------
echo --- Building SQLAPI++ release
echo ------------------------------------------
make /f Makefile.bccosx CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
rem make /f Makefile.bccosx CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo ------------------------------------------
echo --- Building SQLAPI++ debug
echo ------------------------------------------
rem make /f Makefile.bccosx CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
rem make /f Makefile.bccosx CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


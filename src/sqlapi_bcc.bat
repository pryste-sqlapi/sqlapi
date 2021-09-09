@echo off

rem Register Environment variables for Borland C++
set BCCDIR=D:\Borland\BCC55
rem set BCCDIR="C:\Program Files\Borland\BDS\4.0"
rem set BCCDIR="C:\Program Files\CodeGear\RAD Studio\5.0"
rem set BCCDIR="C:\Program Files\CodeGear\RAD Studio\6.0"
rem set BCCDIR="C:\Program Files\Embarcadero\RAD Studio\8.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\8.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\9.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\10.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\11.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\12.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\14.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\19.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\20.0"
rem set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\21.0"
rem set BCCDIR="C:\Program Files (x86)\Borland\CBuilder6"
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
rem SA_32BIT		build 32-bit version
rem SA_64BIT		build 64-bit version
rem ***********************************
rem SA_UNICODE		build UNICODE version
rem ***********************************
rem !!! More options can be found and defined in $(SA_BUILD_OPTIONS) file

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_32BIT=1 SA_USE_OLD_MYSQL_H=1 SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile

echo ------------------------------------------
echo --- Building SQLAPI++ release
echo ------------------------------------------
make /f Makefile.bcc CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo ------------------------------------------
echo --- Building SQLAPI++ debug
echo ------------------------------------------
make /f Makefile.bcc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


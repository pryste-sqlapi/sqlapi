@echo off

rem Run this batch form the command prompt using a batch included with the Intel compiler,
rem which properly sets all the build environment for use with the Intel Compiler.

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
rem ***************************************
rem !!! More options description can be found and defined in $(SA_BUILD_OPTIONS) file

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_32BIT=1 SA_UNICODE=1 SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile

echo ---------------------------------
echo --- Building SQLAPI++ release ---
echo ---------------------------------
nmake /nologo /f Makefile.icl CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nnmake /nologo /f Makefile.icl CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo -------------------------------
echo --- Building SQLAPI++ debug ---
echo -------------------------------
nmake /nologo /f Makefile.icl CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.icl CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


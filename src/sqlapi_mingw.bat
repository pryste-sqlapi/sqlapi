@echo off
rem set path=c:\Dev-Cpp\bin;%PATH%
rem set PATH=C:\Program Files\CodeBlocks\MinGW\bin;%PATH%
rem set path=C:\Program Files (x86)\CodeBlocks\MinGW\bin;%PATH%
rem set path=c:\mingw\bin;%PATH%
rem set PATH=C:\mingw-w64\i686-8.1.0-posix-dwarf-rt_v6-rev0\mingw32\bin;%PATH%
rem set PATH=C:\mingw-w64\x86_64-8.1.0-posix-seh-rt_v6-rev0\mingw64\bin;%PATH%
rem set path=d:\mingw\9.2\bin;%PATH%
rem set PATH=C:\mingw-w64\x86_64-4.8.5-posix-seh-rt_v4-rev0\mingw64\bin;%PATH%
rem set PATH=C:\mingw-w64\winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5\mingw64\bin;%PATH%
set PATH=C:\mingw-w64\winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5\mingw32\bin;%PATH%


rem ***************************************
rem Special build configuration defines
rem ***************************************
rem SA_DEFINE=SA_NO_TRIAL
rem ***************************************
rem CFG=(release|debug)
rem CFG_LINK=(dynamic|static)
rem ***************************************
rem SA_32BIT		build 32-bit version
rem SA_64BIT		build 64-bit version
rem ***************************************
rem SA_UNICODE		build UNICODE version
rem ***************************************
rem !!! More options can be found and defined in $(SA_BUILD_OPTIONS) file

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_32BIT=1 SA_UNICODE=1 SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile

echo ------------------------
echo --- Building release ---
echo -----------------------
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all	
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all	

echo ----------------------
echo --- Building debug ---
echo ----------------------
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all	
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all	

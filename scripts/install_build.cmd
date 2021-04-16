@echo off
set SAVE_PATH=%PATH%

cd .\SQLAPI\src

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1 SA_USE_PCH=1
set SA_SAMPLE_OPTIONS=SA_64BIT=1

echo -----------------------------------------------------------
echo --- Compile mingw-w64-x86_64-4.8.5-posix-seh-rt_v4-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-x86_64-4.8.5-posix-seh-rt_v4-rev0
set PATH=d:\mingw-w64\x86_64-4.8.5-posix-seh-rt_v4-rev0\mingw64\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile mingw-w64-x86_64-8.1.0-posix-seh-rt_v6-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-x86_64-8.1.0-posix-seh-rt_v6-rev0
set PATH=D:\mingw-w64\x86_64-8.1.0-posix-seh-rt_v6-rev0\mingw64\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder) XE versions x86_64 ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cbxe4\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\11.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe5\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\12.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe6\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\14.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe7\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe8\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\16.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cb102\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\19.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1

set DSTDIR=..\bcc-cb103\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\20.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_USE_OLD_MYSQL_H=1 SA_64BIT=1 SA_USE_PCH=1

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2005 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2005\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=""
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 8\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2008 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2008\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1 SA_USE_PCH=1

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2010 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2010\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2012 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2012\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2013 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2013\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2017 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2017\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2019 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2019\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE%
set SA_SAMPLE_OPTIONS=

echo -----------------------------------------------------------
echo --- Compile mingw-w64-i686-4.8.5-posix-dwarf-rt_v4-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-i686-4.8.5-posix-dwarf-rt_v4-rev0
set PATH=D:\mingw-w64\i686-4.8.5-posix-dwarf-rt_v4-rev0\mingw32\bin;%SAVE_PATH%
set INCLUDE=
set LIB=
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile mingw-w64-i686-8.1.0-posix-dwarf-rt_v6-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-i686-8.1.0-posix-dwarf-rt_v6-rev0
set PATH=D:\mingw-w64\i686-8.1.0-posix-dwarf-rt_v6-rev0\mingw32\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile MinGW g++ 9.2.0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-i686-9.2.0
set PATH=D:\MinGW\9.2\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder) XE versions ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cbxe4
set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\11.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe5
set BCCDIR="C:\Program Files (x86)\Embarcadero\RAD Studio\12.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe6
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\14.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe7
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cbxe8
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\16.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cb102
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\19.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set DSTDIR=..\bcc-cb103
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\20.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_USE_OLD_MYSQL_H=1

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2005 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2005
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 8\VC\vcvarsall.bat"
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2008 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2008
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE%

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2010 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2010
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2012 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2012
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2013 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2013
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2017 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2017
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2019 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2019
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_USE_OLD_MYSQL_H=1

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 6 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs6
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\VC98\Bin\VCVARS32.BAT"
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile MinGW g++ 3.4 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-i686-3.4
set PATH=D:\MinGW\3.4\bin;%SAVE_PATH%
set INCLUDE=
set LIB=
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ 5.5 version ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-55
set BCCDIR=D:\Borland\BCC55
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set PATH=%SAVE_PATH%
cd ..\..\


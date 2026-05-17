@echo off
set SAVE_PATH=%PATH%

cd .\SQLAPI\src

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1 SA_USE_PCH=1
set SA_SAMPLE_OPTIONS=SA_64BIT=1

echo -----------------------------------------------------------
echo --- Compile mingw-w64-x86_64-4.8.5-posix-seh-rt_v4-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-x86_64-4.8.5-posix-seh-rt_v4-rev0
set PATH=C:\mingw-w64\x86_64-4.8.5-posix-seh-rt_v4-rev0\mingw64\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile mingw-w64-x86_64-8.1.0-posix-seh-rt_v6-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-x86_64-8.1.0-posix-seh-rt_v6-rev0
set PATH=C:\mingw-w64\x86_64-8.1.0-posix-seh-rt_v6-rev0\mingw64\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5 version ---
echo -----------------------------------------------------------
set DSTDIR=..\winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5
set PATH=C:\mingw-w64\winlibs-x86_64-posix-seh-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5\mingw64\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder XE) x86_64 ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cbxe7\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1
set SA_SAMPLE_OPTIONS=SA_64BIT=1

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder 10.4) x86_64 ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cb104\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\21.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder 13.0) x86_64 ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cb130\x86_64
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\37.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2010 x86_64 version ---
echo -----------------------------------------------------------
set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1 SA_USE_PCH=1
set DSTDIR=..\vs2010\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86_amd64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2017 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2017\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2019 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2019\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2022 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2022\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2026 x86_64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2026\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2026 arm64 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2026\arm64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64_arm64
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2026 x86_64 version ---
echo -----------------------------------------------------------
set SA_OPTIONS=%SA_OPTIONS_BASE% SA_64BIT=1 SA_USE_PCH=1 SA_USE_CLR=1
set DSTDIR=..\vs2026clr\x86_64
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x64
call ..\..\install_build_msvc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE%
set SA_SAMPLE_OPTIONS=

echo -----------------------------------------------------------
echo --- Compile mingw-w64-i686-4.8.5-posix-dwarf-rt_v4-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-i686-4.8.5-posix-dwarf-rt_v4-rev0
set PATH=C:\mingw-w64\i686-4.8.5-posix-dwarf-rt_v4-rev0\mingw32\bin;%SAVE_PATH%
set INCLUDE=
set LIB=
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile mingw-w64-i686-8.1.0-posix-dwarf-rt_v6-rev0 version ---
echo -----------------------------------------------------------
set DSTDIR=..\mingw-w64-i686-8.1.0-posix-dwarf-rt_v6-rev0
set PATH=C:\mingw-w64\i686-8.1.0-posix-dwarf-rt_v6-rev0\mingw32\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5
echo -----------------------------------------------------------
set DSTDIR=..\winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5
set PATH=C:\mingw-w64\winlibs-i686-posix-dwarf-gcc-15.2.0-mingw-w64ucrt-13.0.0-r5\mingw32\bin;%SAVE_PATH%
call ..\..\install_build_mingw.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder XE) x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cbxe7
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\15.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder 10.4) x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cb104
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\21.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

echo -----------------------------------------------------------
echo --- Compile Borland C++ (C++Builder 13.0) x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\bcc-cb130
set BCCDIR="C:\Program Files (x86)\Embarcadero\Studio\37.0"
set PATH=%BCCDIR%\Bin;%SAVE_PATH%
call ..\..\install_build_bcc.cmd

set SA_OPTIONS=%SA_OPTIONS_BASE% SA_32BIT=1 SA_USE_PCH=1 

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
echo --- Compile Microsoft Visual Studio 2017 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2017
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2019 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2019
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2022 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2022
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2026 x86 version ---
echo -----------------------------------------------------------
set DSTDIR=..\vs2026
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd

echo -----------------------------------------------------------
echo --- Compile Microsoft Visual Studio 2026 x86 version ---
echo -----------------------------------------------------------
set SA_OPTIONS=%SA_OPTIONS_BASE% SA_32BIT=1 SA_USE_PCH=1 SA_USE_CLR=1
set DSTDIR=..\vs2026clr
set PATH=%SAVE_PATH%
set INCLUDE=
set LIB=
set LIBPATH=
set __VSCMD_PREINIT_PATH=
set WindowsSdkDir=
set VSINSTALLDIR=
set VCToolsVersion=
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
call ..\..\install_build_msvc.cmd


set PATH=%SAVE_PATH%
cd ..\..\


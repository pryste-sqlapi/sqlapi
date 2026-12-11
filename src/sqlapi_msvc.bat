@echo off

rem Register Environment variables for MSVC
rem call "C:\Program Files\Microsoft Visual Studio 8\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 10.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 11.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio 12.0\VC\vcvarsall.bat" x86_amd64
rem call "c:\Program Files (x86)\Microsoft Visual Studio 14.0\VC\vcvarsall.bat" x86
rem call "c:\Program Files (x86)\Microsoft Visual Studio 14.0\VC\vcvarsall.bat" x86_amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2017\Community\VC\Auxiliary\Build\vcvarsall.bat" x86_X64
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2017\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86_X64
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvarsall.bat" amd64
rem call "C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" amd64
rem call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" amd64
rem call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x86
rem call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" amd64
rem call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" x86_arm64
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvarsall.bat" amd64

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

rem Sample SAException delivered from std::exception
rem set CPPDEFS=-DSQLAPI_EXCEPTION_DELIVERED_FROM=std::exception -DSQLAPI_EXCEPTION_HAS_CUSTOM_MEMBERS="inline virtual const char* what() const { return ErrText().GetMultiByteChars(); };"

set SA_OPTIONS=SA_DEFINE=SA_NO_TRIAL SA_64BIT=1 SA_USE_PCH=1 SA_UNICODE=1 SA_BUILD_OPTIONS=BUILD_OPTIONS_VS.Makefile

echo ---------------------------------
echo --- Building SQLAPI++ release ---
echo ---------------------------------
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all

echo -------------------------------
echo --- Building SQLAPI++ debug ---
echo -------------------------------
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all


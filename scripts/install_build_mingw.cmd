@echo off
if defined DSTDIR (
mkdir %DSTDIR%\bin
mkdir %DSTDIR%\lib
)

mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all

mingw32-make -f Makefile.mingw CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean

cd ..\samples
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all
mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all

mingw32-make -f Makefile.mingw CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean

if defined DSTDIR (
move ..\bin\*.dll %DSTDIR%\bin
move ..\bin\*.exe %DSTDIR%\bin
move ..\lib\*.a %DSTDIR%\lib
)

cd ..\src

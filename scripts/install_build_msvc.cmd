@echo off
if defined DSTDIR (
mkdir %DSTDIR%\bin
mkdir %DSTDIR%\lib
copy ..\..\..\lib\index_msvc.txt %DSTDIR%\lib\index.txt
copy ..\..\..\bin\index_msvc.txt %DSTDIR%\bin\index.txt
)

nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all
nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all

nmake /nologo /f Makefile.mvc CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean

cd ..\samples
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all
nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all

nmake /nologo /f Makefile.mvc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean

if defined DSTDIR (
move ..\bin\*.dll %DSTDIR%\bin
move ..\bin\*.pdb %DSTDIR%\bin
move ..\bin\*.exe %DSTDIR%\bin
if exist ..\bin\*.manifest move ..\bin\*.manifest %DSTDIR%\bin
move ..\lib\*.lib %DSTDIR%\lib
)

cd ..\src


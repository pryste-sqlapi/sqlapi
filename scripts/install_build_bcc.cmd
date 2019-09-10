@echo off
if defined DSTDIR (
mkdir %DSTDIR%\bin
mkdir %DSTDIR%\lib
)

make /f Makefile.bcc CFG=release CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=static %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=debug CFG_LINK=static %SA_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all
make /f Makefile.bcc CFG=debug CFG_LINK=dynamic %SA_OPTIONS% SA_UNICODE=1 safe_clean all
make /f Makefile.bcc CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean all

make /f Makefile.bcc CFG=debug CFG_LINK=static %SA_OPTIONS% SA_UNICODE=1 safe_clean

cd ..\samples
make /f Makefile.bcc CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=dynamic %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all
make /f Makefile.bcc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean all

make /f Makefile.bcc CFG=release CFG_LINK=static %SA_SAMPLE_OPTIONS% SA_UNICODE=1 safe_clean

if defined DSTDIR (
move ..\bin\*.dll %DSTDIR%\bin
move ..\bin\*.exe %DSTDIR%\bin
if exist ..\bin\*.tds move ..\bin\*.tds %DSTDIR%\bin
if exist ..\lib\*.lib move ..\lib\*.lib %DSTDIR%\lib
if exist ..\lib\*.a move ..\lib\*.a %DSTDIR%\lib
)

cd ..\src

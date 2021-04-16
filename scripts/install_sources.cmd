@echo off
echo ------------------------------------------------
echo ------ Copy source files ... ------------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.h %DSTDIR%\
copy %SRCDIR%\*.cpp %DSTDIR%\
if exist %SRCDIR%\*.c copy %SRCDIR%\*.c %DSTDIR%\
copy %SRCDIR%\*.rc %DSTDIR%\
copy %SRCDIR%\*.bat %DSTDIR%\
copy %SRCDIR%\sqlapi_* %DSTDIR%\
copy %SRCDIR%\Makefile %DSTDIR%\
copy %SRCDIR%\Makefile.* %DSTDIR%\
copy %SRCDIR%\*.Makefile %DSTDIR%\

mkdir %DSTDIR%\build
copy  %SRCDIR%\build\*.*  %DSTDIR%\build\

if exist %DSTDIR%\*.APS del %DSTDIR%\*.APS
if exist %DSTDIR%\*.idb del %DSTDIR%\*.idb
if exist %DSTDIR%\*.ncb del %DSTDIR%\*.ncb
if exist %DSTDIR%\*.opt del %DSTDIR%\*.opt
if exist %DSTDIR%\*.plg del %DSTDIR%\*.plg
if exist %DSTDIR%\*.lib del %DSTDIR%\*.lib
if exist %DSTDIR%\*.dll del %DSTDIR%\*.dll
if exist %DSTDIR%\*.res del %DSTDIR%\*.res

if exist %DSTDIR%\*.gch del %DSTDIR%\*.gch
if exist %DSTDIR%\*.\#?? del %DSTDIR%\*.\#??
if exist "%DSTDIR%\*.#??" del "%DSTDIR%\*.#??"
if exist %DSTDIR%\*.pch del %DSTDIR%\*.pch
if exist %DSTDIR%\*.obj del %DSTDIR%\*.obj
if exist %DSTDIR%\*.o del %DSTDIR%\*.o
if exist %DSTDIR%\*.a del %DSTDIR%\*.a
if exist %DSTDIR%\*.lib del %DSTDIR%\*.lib
if exist %DSTDIR%\*.pdb del %DSTDIR%\*.pdb
if exist %DSTDIR%\*.dll del %DSTDIR%\*.dll
if exist %DSTDIR%\*.res del %DSTDIR%\*.res
if exist %DSTDIR%\*.ilk del %DSTDIR%\*.ilk
if exist %DSTDIR%\*.idb del %DSTDIR%\*.idb
if exist %DSTDIR%\*.exp del %DSTDIR%\*.exp
if exist %DSTDIR%\*.exe del %DSTDIR%\*.exe
if exist %DSTDIR%\*.tds del %DSTDIR%\*.tds
if exist %DSTDIR%\*.ilc del %DSTDIR%\*.il*
if exist %DSTDIR%\*.ncb del %DSTDIR%\*.ncb
if exist %DSTDIR%\*.opt del %DSTDIR%\*.opt
if exist %DSTDIR%\*.plg del %DSTDIR%\*.plg
if exist %DSTDIR%\*.manifest del %DSTDIR%\*.manifest



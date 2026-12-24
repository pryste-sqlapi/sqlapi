@echo off

set SDK_URL=https://github.com/FirebirdSQL/firebird/releases/download/v5.0.4/Firebird-5.0.4.1812-0-windows-x64.zip

curl -s -L %SDK_URL% --output fb.zip

mkdir tmp
cd tmp
tar -xf ../fb.zip *.h *.lib

robocopy /S /NP /NJH /NJS /NFL /NDL ".\include\firebird" ..\include
robocopy /S /NP /NJH /NJS /NFL /NDL ".\lib" ..\lib

cd ..
rmdir /q /s tmp
del /q /s fb.zip


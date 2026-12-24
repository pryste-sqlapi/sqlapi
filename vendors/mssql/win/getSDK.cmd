@echo off

set SDK_URL=https://go.microsoft.com/fwlink/?linkid=2378279
set SDK_OLEDB_URL=https://go.microsoft.com/fwlink/?linkid=2389952

curl -s -L %SDK_URL% --output msodbcsql.msi
curl -s -L %SDK_OLEDB_URL% --output msoledbsql.msi

mkdir tmp

msiexec /a msodbcsql.msi /qn TARGETDIR="%CD%\tmp"
msiexec /a msoledbsql.msi /qn TARGETDIR="%CD%\tmp"

cd tmp

for /r %%d in (*.h) do move "%%d" ..\include
for /r %%d in (x64\*.lib) do move "%%d" ..\lib

cd ..
rmdir /q /s tmp
del /q /s msodbcsql.msi msoledbsql.msi


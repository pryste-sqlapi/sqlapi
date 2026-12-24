@echo off

set SDK_URL=https://github.com/cubesql/sdk/archive/refs/tags/odbc-v1.3.1.zip

curl -s -L %SDK_URL% --output cubesql.zip

mkdir tmp
cd tmp
tar -xf ../cubesql.zip *.h

copy /y sdk-odbc-v1.3.1\C_SDK\cubesql.h ..\include

cd ..
rmdir /q /s tmp
del /q /s cubesql.zip


@echo off

set SDK_URL=https://www.sqlite.org/2026/sqlite-amalgamation-3550000.zip

curl -s -L %SDK_URL% --output sqlite.zip

mkdir tmp
cd tmp
tar -xf ../sqlite.zip

for /r %%d in (*.h) do move "%%d" ..\include
for /r %%d in (*.c) do move "%%d" ..\lib

cd ..
rmdir /q /s tmp
del /q /s sqlite.zip


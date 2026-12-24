@echo off

set SDK_URL=https://download.oracle.com/otn_software/nt/instantclient/2326400/instantclient-sdk-windows.x64-23.26.4.0.0.zip

curl -s -L %SDK_URL% --output oci.zip

mkdir tmp
cd tmp
tar -xf ../oci.zip
for /r %%d in (*.h) do move "%%d" ..\include
for /r %%d in (*.lib) do move "%%d" ..\lib
cd ..
rmdir /q /s tmp
del /q /s oci.zip


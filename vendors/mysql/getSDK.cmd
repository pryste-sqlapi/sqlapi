@echo off

set SDK_URL=https://dev.mysql.com/get/Downloads/MySQL-26.10/mysql-26.10.0.1-winx64.zip

curl -s -L %SDK_URL% --output mysql.zip

mkdir tmp
cd tmp
tar -xf ../mysql.zip *.h *.lib

robocopy /S /NP "mysql-26.10.0.1-winx64\include" ..\include
robocopy /S /NP "mysql-26.10.0.1-winx64\lib" ..\lib

cd ..
rmdir /q /s tmp
del /q /s mysql.zip


@echo off

set SDK_URL=https://dlm.mariadb.com/Connectors/c/connector-c-3.4.12/windows-amd64/mariadb-connector-c-3.4.12-win64.msi

curl -s -L %SDK_URL% --output mariadb.msi

mkdir tmp

msiexec /a mariadb.msi /qn TARGETDIR="%CD%\tmp"

robocopy /S /NP "tmp/MariaDB/MariaDB Connector C 64-bit/include" ./include
robocopy /S /NP "tmp/MariaDB/MariaDB Connector C 64-bit/lib" ./lib

rmdir /q /s tmp
del /q /s mariadb.msi


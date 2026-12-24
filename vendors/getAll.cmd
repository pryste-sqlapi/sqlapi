@echo off

cd oracle/win
call getSDK.cmd
cd ../..

cd mssql/win
call getSDK.cmd
cd ../..

cd mariadb/win
call getSDK.cmd
cd ../..

cd pgsql
call getSDK.cmd
cd ..


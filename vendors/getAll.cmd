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

cd mysql
call getSDK.cmd
cd ..

cd sqlite
call getSDK.cmd
cd ..

cd cubesql
call getSDK.cmd
cd ..

cd duckdb
call getSDK.cmd
cd ..

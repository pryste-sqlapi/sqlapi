#!/bin/sh

cd oracle/linux
sh getSDK.sh
cd ../..

cd mssql/linux
sh getSDK.sh
cd ../..

cd odbc/linux
sh getSDK.sh
cd ../..

cd mariadb/linux
sh getSDK.sh
cd ../..

cd pgsql
sh getSDK.sh
cd ..

cd mysql
sh getSDK.sh
cd ..

cd sqlite
sh getSDK.sh
cd ..

cd cubesql
sh getSDK.sh
cd ..

cd duckdb
sh getSDK.sh
cd ..
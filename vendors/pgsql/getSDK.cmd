@echo off

set SDK_URL=https://sbp.enterprisedb.com/getfile.jsp?fileid=1260821

curl -s -L %SDK_URL% --output pgsql.zip

mkdir tmp
cd tmp
tar -xf ../pgsql.zip pgsql/include/libpq-fe.h pgsql/include/postgres_ext.h pgsql/include/libpq/libpq-fs.h pgsql/lib/libpq.lib

copy /y pgsql\include\libpq-fe.h ..\include
copy /y pgsql\include\postgres_ext.h ..\include
copy /y pgsql\include\libpq\libpq-fs.h ..\include
copy /y pgsql\lib\libpq.lib ..\lib

cd ..
rmdir /q /s tmp
del /q /s pgsql.zip


#!/bin/sh

export SDK_URL="https://sbp.enterprisedb.com/getfile.jsp?fileid=1260821"

curl -s -L $SDK_URL -o pgsql.zip

unzip -qq -o pgsql.zip pgsql/include/libpq-fe.h pgsql/include/postgres_ext.h pgsql/include/libpq/libpq-fs.h pgsql/lib/libpq.lib -d tmp

cp tmp/pgsql/include/libpq-fe.h ./include
cp tmp/pgsql/include/postgres_ext.h ./include
cp tmp/pgsql/include/libpq/libpq-fs.h ./include
cp tmp/pgsql/lib/libpq.lib ./lib

rm -rf tmp
rm -f pgsql.zip


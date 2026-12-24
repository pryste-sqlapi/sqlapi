#!/bin/sh

export SDK_URL="https://packages.microsoft.com/debian/13/prod/pool/main/m/msodbcsql18/msodbcsql18_18.7.2.1-1_amd64.deb"
export ODBC_SDK="http://ftp.de.debian.org/debian/pool/main/u/unixodbc/unixodbc-dev_2.3.14-2_amd64.deb"

curl -s -L $SDK_URL -o msodbcsql.deb
curl -s -L $ODBC_SDK -o odbc.deb

mkdir tmp
cd tmp

ar -x ../msodbcsql.deb data.tar.xz
tar -xf data.tar.xz
rm -f data.tar.xz

ar -x ../odbc.deb data.tar.xz
tar -xf data.tar.xz
rm -f data.tar.xz

cd ..
rm -f msodbcsql.deb odbc.deb

for f in `find ./tmp -name *.h`; do mv -f $f ./include/; done
rm -rf tmp


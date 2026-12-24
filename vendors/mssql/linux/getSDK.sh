#!/bin/sh

export SDK_URL="https://packages.microsoft.com/debian/13/prod/pool/main/m/msodbcsql18/msodbcsql18_18.7.2.1-1_amd64.deb"
export ODBC_SDK="http://ftp.de.debian.org/debian/pool/main/u/unixodbc/unixodbc-dev_2.3.14-2_amd64.deb"

curl $SDK_URL -o msodbcsql.deb
dpkg-deb -x msodbcsql.deb tmp/

curl $ODBC_SDK -o odbc.deb
dpkg-deb -x odbc.deb tmp/

rm -f msodbcsql.deb odbc.deb

for f in `find ./tmp -name *.h`; do mv -f $f ./include/; done
rm -rf tmp


#!/bin/sh

export SDK_URL="http://ftp.de.debian.org/debian/pool/main/libi/libiodbc2/libiodbc2-dev_3.52.16-6_amd64.deb"

curl -s -L $SDK_URL -o odbc.deb

mkdir tmp
cd tmp

ar -x ../odbc.deb data.tar.xz
tar -xf data.tar.xz
rm -f data.tar.xz

cd ..
rm -f odbc.deb

for f in `find ./tmp -name *.h`; do mv -f $f ./include/; done
rm -rf tmp


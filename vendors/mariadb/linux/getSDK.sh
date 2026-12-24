#!/bin/sh

export SDK_URL="https://dlm.mariadb.com/Connectors/c/connector-c-3.4.12/debian-12-amd64/mariadb-connector-c-3.4.12-debian12.tar.gz"

curl -s -L $SDK_URL -o mariadb.deb

mkdir tmp
cd tmp

tar -zxf ../mariadb.deb
cp -r mariadb-connector-c-3.4.12-debian12/include/mariadb/* ../include/

cd ..
rm -f mariadb.deb
rm -rf tmp


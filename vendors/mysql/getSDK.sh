#!/bin/sh

export SDK_URL="https://dev.mysql.com/get/Downloads/MySQL-26.10/mysql-26.10.0.1-winx64.zip"

curl -s -L $SDK_URL -o mysql.zip

unzip -qq -o mysql.zip *.h *.lib -d tmp

cp -r tmp/mysql-26.10.0.1-winx64/include/* ./include/
cp -r tmp/mysql-26.10.0.1-winx64/lib/* ./lib/

rm -rf tmp
rm -f mysql.zip


#!/bin/sh

export SDK_URL="https://github.com/cubesql/sdk/archive/refs/tags/odbc-v1.3.1.zip"

curl -s -L $SDK_URL -o cubesql.zip

unzip -qq -o cubesql.zip *.h -d tmp

cp tmp/sdk-odbc-v1.3.1/C_SDK/cubesql.h ./include/

rm -rf tmp
rm -f cubesql.zip


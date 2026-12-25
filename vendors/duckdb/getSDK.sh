#!/bin/sh

export SDK_URL="https://github.com/duckdb/duckdb/releases/download/v2.0.1/libduckdb-src.zip"

curl -s -L $SDK_URL -o duckdb.zip

unzip -qq -o duckdb.zip *.h -d include

rm -f cubesql.zip


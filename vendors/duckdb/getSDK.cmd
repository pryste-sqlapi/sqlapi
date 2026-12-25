@echo off

set SDK_URL=https://github.com/duckdb/duckdb/releases/download/v2.0.1/libduckdb-src.zip

curl -s -L %SDK_URL% --output duckdb.zip

cd include
tar -xf ../duckdb.zip *.h

cd ..
del /q /s duckdb.zip


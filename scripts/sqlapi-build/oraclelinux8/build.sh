#!/bin/bash

test -d sqlapi || git clone file:///repo/sqlapi sqlapi
cd sqlapi
git pull
cd scripts
export GCC_VER=
export PKGSFX=-oraclelinux8-amd64
export BUILD_OPTIONS="SA_USE_PTHREAD=1"
sh ./build_trial_gcc.sh
ls  -al /usr/src/sqlapi/*.tar.gz
cp -v /usr/src/sqlapi/*.tar.gz /repo/sqlapi
cd /usr/src

test -d test || mkdir test
cd test
tar -zxf /usr/src/sqlapi/*.tar.gz
cd SQLAPI/bin
./sqltests


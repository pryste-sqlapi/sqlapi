#!/bin/bash

test -d sqlapi || git clone file:///repo/sqlapi sqlapi
cd sqlapi
git pull
cd scripts
#export GCC_VER=-10
export PKGSFX=-debian-latest
sh ./build_trial_gcc.sh
sh ./build_pro_srconly.sh
ls  -al /usr/src/sqlapi/*.tar.gz
cp -v /usr/src/sqlapi/*.tar.gz /output
cd /usr/src

test -d test || mkdir test
cd test
tar -zxf /usr/src/sqlapi/*.tar.gz
cd SQLAPI/bin
./sqltests


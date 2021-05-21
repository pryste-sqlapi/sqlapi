#!/bin/bash

test -d sqlapi || git clone file:///repo/sqlapi sqlapi
cd sqlapi
git pull
cd scripts
export GCC_VER=-10
export PKGSFX=-ubuntu-latest-amd64
sh ./build_trial_gcc.sh
ls  -al /usr/src/sqlapi/*.tar.gz
cp -v /usr/src/sqlapi/*.tar.gz /repo/sqlapi

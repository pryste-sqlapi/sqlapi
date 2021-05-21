#!/bin/bash

test -d sqlapi || git clone file:///repo/sqlapi sqlapi
cd sqlapi
git pull
cd scripts
export GCC_VER=-10.2
sh ./build_trial_gcc.sh
cp /usr/src/sqlapi/*.tar.gz /repo

#!/bin/bash

git clone /repo/sqlapi sqlapi
cd sqlapi/scripts
./build_trial_gcc.sh
cp /usr/src/sqlapi/*.tar.gz /repo

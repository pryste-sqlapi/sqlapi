#!/bin/sh

./build_pro.sh > build_pro.log 2>&1

./build_trial.sh > build_trial.log 2>&1

./build_pro_srconly.sh > build_pro_srconly.log 2>&1

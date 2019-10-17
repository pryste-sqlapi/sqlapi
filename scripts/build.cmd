@echo off

udate +"Start time: %%H:%%M:%%S"

call build_pro.cmd > build_pro.log 2>&1

call build_trial.cmd > build_trial.log 2>&1

call build_pro_srconly.cmd > build_pro_srconly.log 2>&1

udate +"End time: %%H:%%M:%%S"

pause

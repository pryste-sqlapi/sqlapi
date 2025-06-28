https://www.ibm.com/docs/en/db2/12.1.0?topic=system-windows

docker run -h db2server --name db2server --restart=always --detach --privileged=true -p  50000:50000 --env-file env_list.txt -v C:/Users/<user name>/Docker:/database icr.io/db2_community/db2


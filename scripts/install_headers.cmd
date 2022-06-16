@echo off
echo ------------------------------------------------
echo ------ Copy include files ... ------------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.h %DSTDIR%\

mkdir %DSTDIR%\db2_win
copy %SRCDIR%\db2_win\*.h %DSTDIR%\db2_win\

mkdir %DSTDIR%\db2_linux
copy %SRCDIR%\db2_linux\*.h %DSTDIR%\db2_linux\

mkdir %DSTDIR%\ibase
copy %SRCDIR%\ibase\*.h %DSTDIR%\ibase\

mkdir %DSTDIR%\informix
copy %SRCDIR%\informix\*.h %DSTDIR%\informix\

mkdir %DSTDIR%\mysql
copy %SRCDIR%\mysql\*.h %DSTDIR%\mysql\

mkdir %DSTDIR%\mysql\mysql
copy %SRCDIR%\mysql\mysql\*.h %DSTDIR%\mysql\mysql

mkdir %DSTDIR%\mariadb
copy %SRCDIR%\mariadb\*.h %DSTDIR%\mariadb\

mkdir %DSTDIR%\mariadb\mysql
copy %SRCDIR%\mariadb\mysql\*.h %DSTDIR%\mariadb\mysql\

mkdir %DSTDIR%\odbc_win
copy %SRCDIR%\odbc_win\*.h %DSTDIR%\odbc_win\

mkdir %DSTDIR%\odbc_linux
copy %SRCDIR%\odbc_linux\*.h %DSTDIR%\odbc_linux\

mkdir %DSTDIR%\ora_win
copy %SRCDIR%\ora_win\*.h %DSTDIR%\ora_win\

mkdir %DSTDIR%\ora_linux
copy %SRCDIR%\ora_linux\*.h %DSTDIR%\ora_linux\

mkdir %DSTDIR%\pgsql
copy %SRCDIR%\pgsql\*.h %DSTDIR%\pgsql\

mkdir %DSTDIR%\sqlbase
copy %SRCDIR%\sqlbase\*.h %DSTDIR%\sqlbase\

mkdir %DSTDIR%\ss_win
copy %SRCDIR%\ss_win\*.h %DSTDIR%\ss_win\

mkdir %DSTDIR%\ss_linux
copy %SRCDIR%\ss_linux\*.h %DSTDIR%\ss_linux\

mkdir %DSTDIR%\sybase
copy %SRCDIR%\sybase\*.h %DSTDIR%\sybase\

mkdir %DSTDIR%\sqlite
copy %SRCDIR%\sqlite\*.h %DSTDIR%\sqlite\

mkdir %DSTDIR%\asa
copy %SRCDIR%\asa\*.h %DSTDIR%\asa\

mkdir %DSTDIR%\cubesql
copy %SRCDIR%\cubesql\*.h %DSTDIR%\cubesql\

mkdir %DSTDIR%\duckdb
copy %SRCDIR%\duckdb\*.h %DSTDIR%\duckdb\

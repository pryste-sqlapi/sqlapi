echo --- Install headers ---

install -d $dstdir/include
install -m 0644 \
    $srcdir/include/*.h \
    $dstdir/include

install -d $dstdir/include/db2_linux
install -m 0644 \
    $srcdir/include/db2_linux/*.h \
    $dstdir/include/db2_linux

install -d $dstdir/include/db2_win
install -m 0644 \
    $srcdir/include/db2_win/*.h \
    $dstdir/include/db2_win

install -d $dstdir/include/ibase
install -m 0644 \
    $srcdir/include/ibase/*.h \
    $dstdir/include/ibase
    
install -d $dstdir/include/informix
install -m 0644 \
    $srcdir/include/informix/*.h \
    $dstdir/include/informix

install -d $dstdir/include/mysql
install -m 0644 \
    $srcdir/include/mysql/*.h \
    $dstdir/include/mysql

install -d $dstdir/include/mysql/mysql
install -m 0644 \
    $srcdir/include/mysql/mysql/*.h \
    $dstdir/include/mysql/mysql

install -d $dstdir/include/mariadb
install -m 0644 \
    $srcdir/include/mariadb/*.h \
    $dstdir/include/mariadb

install -d $dstdir/include/mariadb/mysql
install -m 0644 \
    $srcdir/include/mariadb/mysql/*.h \
    $dstdir/include/mariadb/mysql

install -d $dstdir/include/odbc_linux
install -m 0644 \
    $srcdir/include/odbc_linux/*.h \
    $dstdir/include/odbc_linux

install -d $dstdir/include/odbc_win
install -m 0644 \
    $srcdir/include/odbc_win/*.h \
    $dstdir/include/odbc_win

install -d $dstdir/include/ora_linux
install -m 0644 \
    $srcdir/include/ora_linux/*.h \
    $dstdir/include/ora_linux

install -d $dstdir/include/ora_win
install -m 0644 \
    $srcdir/include/ora_win/*.h \
    $dstdir/include/ora_win

install -d $dstdir/include/pgsql
install -m 0644 \
    $srcdir/include/pgsql/*.h \
    $dstdir/include/pgsql

install -d $dstdir/include/sybase
install -m 0644 \
    $srcdir/include/sybase/*.h \
    $dstdir/include/sybase

install -d $dstdir/include/sqlbase
install -m 0644 \
    $srcdir/include/sqlbase/*.h \
    $dstdir/include/sqlbase

install -d $dstdir/include/sqlite
install -m 0644 \
    $srcdir/include/sqlite/*.h \
    $dstdir/include/sqlite

install -d $dstdir/include/asa
install -m 0644 \
    $srcdir/include/asa/*.h \
    $dstdir/include/asa

install -d $dstdir/include/ss_linux
install -m 0644 \
    $srcdir/include/ss_linux/*.h \
    $dstdir/include/ss_linux

install -d $dstdir/include/ss_win
install -m 0644 \
    $srcdir/include/ss_win/*.h \
    $dstdir/include/ss_win

install -d $dstdir/include/cubesql
install -m 0644 \
    $srcdir/include/cubesql/*.h \
    $dstdir/include/cubesql

install -d $dstdir/include/duckdb
install -m 0644 \
    $srcdir/include/duckdb/*.h \
    $dstdir/include/duckdb
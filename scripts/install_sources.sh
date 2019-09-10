echo --- Install sources ---

install -d $dstdir/src
install -m 0644 \
    $srcdir/src/Makefile \
    $srcdir/src/Makefile.ss \
    $srcdir/src/Makefile.xlc \
    $srcdir/src/Makefile.ios \
    $srcdir/src/Makefile.clang \
    $srcdir/src/Makefile.bccosx \
    $srcdir/src/sqlapi_bccosx.cmd \
    $srcdir/src/cubeSqlAPI_linux.cpp \
    $srcdir/src/cubeSqlClient.cpp \
    $srcdir/src/cubeSqlClient.h \
    $srcdir/src/db2API_linux.cpp \
    $srcdir/src/db2Client.cpp \
    $srcdir/src/db2Client.h \
    $srcdir/src/saerrmsg.h \
    $srcdir/src/ib5API_linux.cpp \
    $srcdir/src/ibClient.cpp \
    $srcdir/src/ibClient.h \
    $srcdir/src/infAPI_linux.cpp \
    $srcdir/src/infClient.cpp \
    $srcdir/src/infClient.h \
    $srcdir/src/SADateTime.cpp \
    $srcdir/src/SANumeric.cpp \
    $srcdir/src/SAString.cpp \
    $srcdir/src/ISAClient.cpp \
    $srcdir/src/ISAClient.h \
    $srcdir/src/myAPI_linux.cpp \
    $srcdir/src/myClient.cpp \
    $srcdir/src/myClient.h \
    $srcdir/src/sbAPI_linux.cpp \
    $srcdir/src/sbClient.cpp \
    $srcdir/src/sbClient.h \
    $srcdir/src/odbcAPI_linux.cpp \
    $srcdir/src/odbcClient.cpp \
    $srcdir/src/odbcClient.h \
    $srcdir/src/oraAPI_linux.cpp \
    $srcdir/src/oraClient.cpp \
    $srcdir/src/oraClient.h \
    $srcdir/src/osdep.h \
    $srcdir/src/pgAPI_linux.cpp \
    $srcdir/src/pgClient.cpp \
    $srcdir/src/pgClient.h \
    $srcdir/src/pgType.h \
    $srcdir/src/samisc.cpp \
    $srcdir/src/SQLAPI.cpp \
    $srcdir/src/sybAPI_linux.cpp \
    $srcdir/src/sybClient.cpp \
    $srcdir/src/sybClient.h \
    $srcdir/src/sl3API_linux.cpp \
    $srcdir/src/sl3Client.cpp \
    $srcdir/src/sl3Client.h \
    $srcdir/src/ssNcliAPI_linux.cpp \
    $srcdir/src/ssNcliClient.cpp \
    $srcdir/src/ssClient.cpp \
    $srcdir/src/ssClient.h \
    $srcdir/src/asaAPI_linux.cpp \
    $srcdir/src/asaClient.cpp \
    $srcdir/src/asaClient.h \
    $srcdir/src/utf8.c \
    $srcdir/src/utf8.h \
    $srcdir/src/utf16.c \
    $srcdir/src/utf16.h \
    $dstdir/src

install -d $dstdir/src/build
install -m 0644 \
    $srcdir/src/build/*.* \
    $dstdir/src/build

install -m 0755 \
    $srcdir/src/sqlapi_xlc \
    $srcdir/src/sqlapi_gcc \
    $srcdir/src/sqlapi_ss \
    $srcdir/src/sqlapi_ios \
    $srcdir/src/sqlapi_clang \
    $dstdir/src

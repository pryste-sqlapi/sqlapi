echo --- Install sources ---

install -d $dstdir/src
install -m 0644 \
    $srcdir/src/Makefile \
    $srcdir/src/Makefile.* \
    $srcdir/src/sqlapi_*.* \
    $srcdir/src/*.cpp \
    $srcdir/src/*.h \
    $srcdir/src/*.c \
    $srcdir/src/*.rc \
    $dstdir/src

install -d $dstdir/src/build
install -m 0644 \
    $srcdir/src/build/*.* \
    $dstdir/src/build

install -m 0755 \
    $srcdir/src/sqlapi_* \
    $dstdir/src

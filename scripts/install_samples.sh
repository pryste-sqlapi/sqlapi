echo --- Install samples ---

install -d $dstdir/samples
install -m 0644 \
    $srcdir/samples/*.cpp \
    $srcdir/samples/*.txt \
    $dstdir/samples

install -m 0644 \
    $srcdir/samples/Makefile \
    $srcdir/samples/Makefile.* \
    $dstdir/samples

install -m 0644 \
    $srcdir/samples/sqltest_*.bat \
    $dstdir/samples

install -m 0755 \
    $srcdir/samples/sqltest_* \
    $dstdir/samples


install -d $dstdir/samples/build
install -m 0644 \
    $srcdir/samples/build/*.* \
    $dstdir/samples/build


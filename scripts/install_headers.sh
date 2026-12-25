echo --- Install headers ---

install -d $dstdir/include
install -m 0644 \
    $srcdir/include/*.h \
    $dstdir/include

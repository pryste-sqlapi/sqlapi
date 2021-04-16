echo --- Install sources ---

install -d $dstdir/src
install -m 0644 \
    $srcdir/src/Makefile \
    $srcdir/src/Makefile.* \
    $srcdir/src/*.Makefile \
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


rm -f $dstdir/*.APS
rm -f $dstdir/*.idb
rm -f $dstdir/*.ncb
rm -f $dstdir/*.opt
rm -f $dstdir/*.plg
rm -f $dstdir/*.lib
rm -f $dstdir/*.dll
rm -f $dstdir/*.so
rm -f $dstdir/*.a
	
rm -f $dstdir/*.pch
rm -f $dstdir/*.gch
rm -f $dstdir/*.#??
rm -f $dstdir/*.idb
rm -f $dstdir/*.ncb
rm -f $dstdir/*.opt
rm -f $dstdir/*.plg
rm -f $dstdir/*.lib
rm -f $dstdir/*.dll
rm -f $dstdir/*.so
rm -f $dstdir/*.a
rm -f $dstdir/*.obj
rm -f $dstdir/*.o
rm -f $dstdir/*.manifest
rm -f $dstdir/*.lib
rm -f $dstdir/*.pdb
rm -f $dstdir/*.dll
rm -f $dstdir/*.ilk
rm -f $dstdir/*.idb
rm -f $dstdir/*.exp
rm -f $dstdir/*.exe
rm -f $dstdir/*.tds
rm -f $dstdir/*.ilc
rm -f $dstdir/*.ild
rm -f $dstdir/*.ilf
rm -f $dstdir/*.ils
rm -f $dstdir/*.ncb
rm -f $dstdir/*.opt
rm -f $dstdir/*.plg

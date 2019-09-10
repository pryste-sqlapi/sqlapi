echo --- Install docs ---

install -m 0644 \
    $srcdir/doc/ReadMe.txt \
    $srcdir/doc/license.txt \
    $dstdir

install -d $dstdir/doc
install -d $dstdir/doc/Examples
install -m 0644 \
    $srcdir/doc/Examples/*.cpp \
    $dstdir/doc/Examples

install -m 0644 \
    $srcdir/doc/index.html \
    $srcdir/doc/references.html \
    $srcdir/doc/history.html \
    $srcdir/doc/license.html \
    $srcdir/doc/license.txt \
    $dstdir/doc

install -d $dstdir/doc/images
install -m 0644 \
    $srcdir/doc/images/*.gif \
    $srcdir/doc/images/*.jpg \
    $dstdir/doc/images

install -d $dstdir/doc/css
install -m 0644 \
    $srcdir/doc/css/*.* \
    $dstdir/doc/css

install -d $dstdir/doc/Support
install -m 0644 \
    $srcdir/doc/Support/*.html \
    $dstdir/doc/Support

install -d $dstdir/doc/Order
install -m 0644 \
    $srcdir/doc/Order/*.html \
    $dstdir/doc/Order

install -d $dstdir/doc/Download
install -m 0644 \
    $srcdir/doc/Download/*.html \
    $dstdir/doc/Download

install -d $dstdir/doc/ApiDoc
install -m 0644 \
    $srcdir/doc/ApiDoc/*.* \
    $dstdir/doc/ApiDoc

install -d $dstdir/doc/HowTo
install -m 0644 \
    $srcdir/doc/HowTo/*.html \
    $dstdir/doc/HowTo

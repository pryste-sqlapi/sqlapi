#!/bin/sh

cdir=`pwd`
cd ..
srcdir=`pwd`

. $srcdir/scripts/settings.sh

if [ -d build ]; then
    rm -rf build
fi
mkdir build build/SQLAPI
cd build/SQLAPI
dstdir=`pwd`

install -d $dstdir $dstdir/bin $dstdir/lib
install -m 0644 \
    $srcdir/bin/index_linux.txt \
    $dstdir/bin/index.txt

install -m 0644 \
    $srcdir/lib/index_linux.txt \
    $dstdir/lib/index.txt

satrial="SA_NO_TRIAL"
#-------------------------------------------
#cd $cdir
#cd ../SQLAPI
#cppver="-3.3"
#echo make and install sqlapi $satrial libs g++$cppver
#. $srcdir/scripts/install_build.sh
#-------------------------------------------
    
# install headers
. $srcdir/scripts/install_headers.sh

# install sources
. $srcdir/scripts/install_sources.sh

# install common docs
. $srcdir/scripts/install_docs.sh

# install samples
. $srcdir/scripts/install_samples.sh

# create distribution
cd $dstdir
cd ..
tar -czf $srcdir/sqlapi_src-${SQLAPI_VERSION}.tar.gz ./SQLAPI

cd $srcdir
rm -rf build

cd $cdir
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

# install headers
. $srcdir/scripts/install_headers.sh

# install sources
. $srcdir/scripts/install_sources.sh

# install common docs
. $srcdir/scripts/install_docs.sh

# install samples
. $srcdir/scripts/install_samples.sh

satrial="SA_TRIAL"
gmake=gmake

#-------------------------------------------
cd $dstdir
#cppver="-4.3"
saoptions="SQLAPI_OS=SQLAPI_FREEBSD SA_ODBC_SQL_WCHART_CONVERT=0"
echo make and install sqlapi $satrial libs g++$cppver
. $srcdir/scripts/install_build.sh
#mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#unset saoptions
#-------------------------------------------

# remove sources from trial version
rm -rf $dstdir/src

# create distribution
cd $dstdir
cd ..
tar -czf $srcdir/sqlapi_trial-${SQLAPI_VERSION}_freebsd.tgz ./SQLAPI

cd $srcdir
rm -rf build

cd $cdir
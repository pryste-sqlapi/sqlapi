#!/bin/sh

cdir=`pwd`
cd ..
srcdir=`pwd`

. $srcdir/scripts/settings.sh

if [ -d tmp ]; then
    rm -rf tmp
fi
mkdir tmp tmp/SQLAPI
cd tmp/SQLAPI

dstdir=`pwd`

install -d $dstdir $dstdir/bin $dstdir/lib
install -m 0644 $srcdir/bin/index.txt $dstdir/bin
install -m 0644 $srcdir/lib/index.txt $dstdir/lib

# install headers
. $srcdir/scripts/install_headers.sh

# install sources
. $srcdir/scripts/install_sources.sh

# install common docs
. $srcdir/scripts/install_docs.sh

# install samples
. $srcdir/scripts/install_samples.sh

gmake=make
satrial="SA_TRIAL"
saoptions="SA_64BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0"
barch=amd64

#-------------------------------------------
cd $dstdir
cppver="-4.8"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-12"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-14"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

unset saoptions
saoptions="SA_64BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0 SA_TOOLCHAIN_PREFIX=aarch64-linux-gnu-"
barch=aarch64

#-------------------------------------------
cd $dstdir
cppver="-14"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

unset saoptions
saoptions="SA_32BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0"
barch=i386

#-------------------------------------------
cd $dstdir
cppver="-4.8"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-12"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-14"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

unset saoptions
saoptions="SA_32BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0 SA_TOOLCHAIN_PREFIX=arm-linux-gnueabi-"
barch=arm

#-------------------------------------------
cd $dstdir
cppver="-14"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

# remove sources from trial version
rm -rf $dstdir/src

# create distribution
cd $dstdir
cd ..
tar -czf $srcdir/sqlapi_trial-${SQLAPI_VERSION}.tar.gz ./SQLAPI

cd $srcdir
rm -rf tmp

cd $cdir

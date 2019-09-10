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

gmake=make
satrial="SA_TRIAL"
saoptions="SA_64BIT=1 SA_ODBC_SQL_WCHART_CONVERT=0"

#-------------------------------------------
cd $dstdir
cppver="-3.3"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-3.4"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

saoptions="SA_64BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0"

#-------------------------------------------
cd $dstdir
cppver="-4.1"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.2"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.3"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.4"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.6"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.7"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.8"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.9"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-6"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-5.3"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-7.2"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

unset saoptions
saoptions="SA_32BIT=1 SA_ODBC_SQL_WCHART_CONVERT=0"

#-------------------------------------------
cd $dstdir
cppver="-2.95"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-3.3"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-3.4"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

saoptions="SA_32BIT=1 SA_USE_PCH=1 SA_ODBC_SQL_WCHART_CONVERT=0"

#-------------------------------------------
cd $dstdir
cppver="-4.1"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.2"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.3"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.4"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.6"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.7"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.8"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.9"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-5.3"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-6"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-7.2"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

# remove sources from trial version
rm -rf $dstdir/src

# create distribution
cd $dstdir
cd ..
tar -czf $srcdir/sqlapi_trial-${SQLAPI_VERSION}.tar.gz ./SQLAPI

cd $srcdir
rm -rf build

cd $cdir
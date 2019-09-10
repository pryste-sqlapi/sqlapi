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
saoptions="SA_64BIT=1 SQLAPI_OS=SQLAPI_OSX SA_USE_PCH=1"

#-------------------------------------------
cd $dstdir
cppver="-4.2"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.0"
. $srcdir/scripts/install_build.sh
mv $dstdir/g++${cppver}.tar.gz $dstdir/g++${cppver}_amd64.tar.gz
#-------------------------------------------

saoptions="SA_32BIT=1 SQLAPI_OS=SQLAPI_OSX SA_USE_PCH=1"

#-------------------------------------------
cd $dstdir
cppver="-4.0"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

#-------------------------------------------
cd $dstdir
cppver="-4.2"
. $srcdir/scripts/install_build.sh
#-------------------------------------------

# remove sources from trila version
rm -rf $dstdir/src

# create distribution
cd $dstdir
cd ..
SIZE=`du -sk ./SQLAPI | sed -n '/^[0-9]*/s/\([0-9]*\).*/\1/p'`
SIZE=$((${SIZE}/1000+5))
hdiutil create tmp-sqlapi.dmg -megabytes ${SIZE} -ov -type UDIF
DISK=`hdid tmp-sqlapi.dmg -nomount | sed -ne '/Apple_HFS/s/^\/dev\/\([^ ]*\).*$/\1/p'`
newfs_hfs -v SQLAPI /dev/${DISK}
hdiutil eject $DISK

# mount and copy files onto volume
hdid tmp-sqlapi.dmg
cp -R ./SQLAPI/ /Volumes/SQLAPI/
hdiutil eject /Volumes/SQLAPI

# convert to compressed image, delete temp image
rm -f $srcdir/sqlapi_trial-${SQLAPI_VERSION}.dmg
hdiutil convert tmp-sqlapi.dmg -format UDZO -o $srcdir/sqlapi_trial-${SQLAPI_VERSION}.dmg
rm -f tmp-sqlapi.dmg

cd $srcdir
rm -rf build

cd $cdir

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
install -m 0644 $srcdir/bin/index.txt $dstdir
install -m 0644 $srcdir/lib/index.txt $dstdir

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
. $srcdir/scripts/install_build_clang.sh
#-------------------------------------------

# remove sources from trila version
rm -rf $dstdir/src

# create distribution
cd $dstdir
cd ..
# create uncompresed dmg and copy files
hdiutil create tmp-sqlapi.dmg -ov -volname SQLAPI -fs HFS+ -srcfolder ./SQLAPI
# convert to compressed image, delete temp image
rm -f $srcdir/sqlapi_trial-${SQLAPI_VERSION}.dmg
hdiutil convert tmp-sqlapi.dmg -format UDZO -o $srcdir/sqlapi_trial-${SQLAPI_VERSION}.dmg
rm -f tmp-sqlapi.dmg

cd $srcdir
rm -rf tmp

cd $cdir

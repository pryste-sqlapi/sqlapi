#!/bin/sh

export SDK_URL="https://download.oracle.com/otn_software/linux/instantclient/2326300/instantclient-sdk-linux.x64-23.26.3.0.0.zip"

curl $SDK_URL -o oci.zip

unzip -o oci.zip -d tmp
cd tmp
for f in `find -iname *.h`; do mv -f $f ../include/; done
cd ..
rm -rf tmp
rm -f oci.zip


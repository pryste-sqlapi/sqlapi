#!/bin/sh

export SDK_URL="https://download.oracle.com/otn_software/linux/instantclient/2326300/instantclient-sdk-linux.x64-23.26.3.0.0.zip"

curl -s -L $SDK_URL -o oci.zip

unzip -qq -o oci.zip -d tmp
for f in `find ./tmp -name *.h`; do mv -f $f ./include/; done
rm -rf tmp
rm -f oci.zip


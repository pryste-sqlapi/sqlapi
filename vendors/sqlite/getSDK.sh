#!/bin/sh

export SDK_URL="https://www.sqlite.org/2026/sqlite-amalgamation-3550000.zip"

curl -s -L $SDK_URL -o sqlite.zip

unzip -qq -o sqlite.zip -d tmp

for f in `find ./tmp -name *.h`; do mv -f $f ./include/; done
for f in `find ./tmp -name *.c`; do mv -f $f ./lib/; done

rm -rf tmp
rm -f sqlite.zip


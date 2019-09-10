@echo off
echo ------------------------------------------------
echo ------ Copy documentation files ... ------------
echo ------------------------------------------------

if exist %DSTDIR% rmdir /s /q %DSTDIR%
mkdir %DSTDIR%

copy %SRCDIR%\*.html %DSTDIR%\
copy %SRCDIR%\license.txt %DSTDIR%\

mkdir %DSTDIR%\Examples
copy %SRCDIR%\Examples\*.cpp %DSTDIR%\Examples

mkdir %DSTDIR%\images
copy %SRCDIR%\images\*.gif %DSTDIR%\images\
copy %SRCDIR%\images\*.jpg %DSTDIR%\images\

mkdir %DSTDIR%\Support
copy %SRCDIR%\Support\*.html %DSTDIR%\Support\

mkdir %DSTDIR%\Order
copy %SRCDIR%\Order\*.html %DSTDIR%\Order\

mkdir %DSTDIR%\Download
copy %SRCDIR%\Download\*.html %DSTDIR%\Download\

mkdir %DSTDIR%ApiDoc
copy %SRCDIR%ApiDoc\*.* %DSTDIR%\ApiDoc\

mkdir %DSTDIR%\HowTo
copy %SRCDIR%\HowTo\*.html %DSTDIR%\HowTo\

mkdir %DSTDIR%\css
copy %SRCDIR%\css\*.* %DSTDIR%\css\
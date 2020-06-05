echo ---------------------------------------------------
echo make and install SQLAPI++ $satrial clang++ ${barch}
echo $saoptions
echo ---------------------------------------------------

cd $dstdir/src
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean

cd $dstdir/samples
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean all
$gmake -f Makefile.clang $saoptions CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean

cd $dstdir
if [ -n "${barch}" ]; then
tar -cf binaries-${barch}.tar ./bin ./lib
gzip binaries-${barch}.tar
fi
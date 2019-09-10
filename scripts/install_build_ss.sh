echo ------------------------------------------------
echo make and install SQLAPI++ $satrial
echo $saoptions
echo ------------------------------------------------

cd $dstdir/src
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean

cd $dstdir/samples
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean all
$gmake -f Makefile.ss $saoptions CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean

cd $dstdir

if [ -n "${archdir}" ]; then
mkdir ${archdir}
mkdir ${archdir}/bin
mv ./bin/* ${archdir}/bin
mkdir ${archdir}/lib
mv ./lib/* ${archdir}/lib
fi

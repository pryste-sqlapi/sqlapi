echo ------------------------------------------------
echo make and install SQLAPI++ $satrial g++$cppver
echo $saoptions
echo ------------------------------------------------

cd $dstdir/src
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_DEFINE=$satrial SA_CLIENT_ALL=1 SA_UNICODE=1 safe_clean

cd $dstdir/samples
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=dynamic SA_UNICODE=1 safe_clean
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean all
$gmake $saoptions SA_CPP_VER=$cppver CFG=release CFG_LINK=static SA_UNICODE=1 safe_clean

cd $dstdir
if [ -n "${cppver}" ]; then
tar -cf g++${cppver}.tar ./bin ./lib
gzip g++${cppver}.tar
fi
# Top level makefile

#SA_CPP_VER=-3.3
#SA_OPTIONS=SA_CPP_VER=$(SA_CPP_VER) SA_CLIENT_ORACLE=1 CFG=debug SA_DEFINE=SA_NO_TRIAL
#SA_OPTIONS=CFG=debug SA_UNICODE=1 SA_64BIT=1 CFG_LINK=static SA_USE_PTHREAD=1 SA_CLIENT_ALL=1 SA_DEFINE=SA_NO_TRIAL SA_USE_PCH=1

SA_OPTIONS=CFG=debug CFG_LINK=static SA_CLIENT_ALL=1 SA_DEFINE=SA_NO_TRIAL SA_USE_PCH=1 SA_USE_PTHREAD=1 SA_ODBC_SQL_WCHART_CONVERT=0 SA_64BIT=1
OBJS=OBJS=bugtest.obj

ifeq "${ConfigName}" "Unicode"
SA_OPTIONS+=SA_UNICODE=1
endif

all:
	@make -f Makefile -C src $(SA_OPTIONS) all
	@make -C samples $(SA_OPTIONS) $(OBJS)  all

clean:
	@make -f Makefile -C src $(SA_OPTIONS) safe_clean
	@make -C samples $(SA_OPTIONS) $(OBJS) safe_clean

# Makefile for SQLAPI++
# Solaris Studio version

.SUFFIXES:
.SUFFIXES: .cpp .obj

SQLAPI_OS=SQLAPI_SOLARIS

ifndef CFG
CFG=release
$(waning SQLAPI: Build "release" configuration)
endif

ifndef CFG_LINK
CFG_LINK=dynamic
$(waning SQLAPI: Use "dynamic" configuration)
endif

CPP = CC
CC = cc
LIBS =

SA_INCLUDE_SUFFIX=linux

ifndef SA_BUILD_OPTIONS
$(warning SQLAPI: Use BUILD_OPTIONS.Makefile)
SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile
endif
include $(SA_BUILD_OPTIONS)

SA_INCLUDES = -I../include
CPPDEFS += -D$(SQLAPI_OS) -DSBSTDCALL=""
ifneq ($(SA_DEFINE),)
CPPDEFS += -D$(SA_DEFINE)
endif
CPPFLAGS = +w
LDFLAGS = $(SA_LDFLAGS)

ifdef SA_UNICODE
CPPDEFS += -DUNICODE -D_UNICODE -DSA_UNICODE
SQLAPI_UNICODE_SUFFIX=u
else
SQLAPI_UNICODE_SUFFIX=
endif

# Thread safe
ifdef SA_USE_PTHREAD
CPPFLAGS += -mt
LIBS += -lpthread
endif

# 64-bit version
# -m64/-m32 actual since Studio 12 only
# for older version -xarch=xxx option should be used
ifdef SA_64BIT
CPPDEFS += -DSA_64BIT=1
CPPFLAGS += -m64 -KPIC
LDFLAGS += -m64
else
ifdef SA_32BIT
CPPFLAGS += -m32
LDFLAGS += -m32
endif
endif

SHARED_EXT = so

ifdef SA_USE_STL
CPPDEFS  += -DSA_USE_STL
endif

ifdef SA_DISABLE_ATOMIC_HEADER
CPPDEFS  += -DSA_DISABLE_ATOMIC_HEADER
endif

ifdef SA_USE_PTHREAD_FOR_ATOMIC
CPPDEFS  += -DSA_USE_PTHREAD_FOR_ATOMIC
endif

ifdef SA_PARAM_USE_DEFAULT
CPPDEFS  += -DSA_PARAM_USE_DEFAULT
endif

ifdef SA_STRING_EXT
CPPDEFS  += -DSA_STRING_EXT
endif

ifdef SA_MYSQL_CACHE_KILL_CRED
CPPDEFS += -DSA_MYSQL_CACHE_KILL_CRED
endif

ifdef SA_STR_SAFE_CONVERT_DATA
CPPDEFS  += -DSA_STR_SAFE_CONVERT_DATA
endif

ifdef SA_THROW_WRONG_DATA_EXCEPTION
CPPDEFS  += -DSQLAPI_DATETIME_WRONG_EXCEPTION
endif

ifdef SA_INFORMIX_ODBC64
CPPDEFS  += -DSA_INFORMIX_ODBC64
endif

ifdef SA_DB2_ODBC64
CPPDEFS  += -DSA_DB2_ODBC64
endif

ifeq "$(CFG)" "release"
CPPDEFS += -DNDEBUG
# -fast option can forces 32-bit object output
#CPPFLAGS += -fast 
LDFLAGS += -s
SQLAPI_DEBUG_SUFFIX=
else
CPPFLAGS += -g
CPPDEFS += -D_DEBUG
SQLAPI_DEBUG_SUFFIX=d
endif

SA_NO_OLEDB=1
SA_NO_SQLNCLI=1
undefine SA_CLIENT_OLEDB

include build/Makefile.DBMS_GNU

ifdef SA_UNICODE
SA_OBJS += utf8.obj
endif

ifdef SA_USE_PCH
DEPS=osdep.h.gch
endif

ifeq "$(CFG_LINK)" "dynamic"

COMPILE_CC=$(CC) $(SA_CFLAGS) $(CPPFLAGS) -c -KPIC $(CPPDEFS) -o 
COMPILE_CPP=$(CPP) $(SA_CPPFLAGS) $(CPPFLAGS) -c -KPIC $(CPPDEFS) $(SA_CLI_DEFS) -o 
SA_TARGET_NAME=libsqlapi$(SQLAPI_UNICODE_SUFFIX)$(SQLAPI_DEBUG_SUFFIX)
SA_TARGET=$(SA_TARGET_NAME).$(SHARED_EXT)

$(SA_TARGET): $(DEPS) $(SA_OBJS)
	@$(CPP) $(LDFLAGS) -G $(SA_OBJS) $(LIBS) -o $@

else

COMPILE_CC=$(CC) $(SA_CFLAGS) $(CPPFLAGS) -c $(CPPDEFS) -o 
COMPILE_CPP=$(CPP) $(SA_CPPFLAGS) $(CPPFLAGS) -c $(CPPDEFS) $(SA_CLI_DEFS) -o 
SA_TARGET_NAME=libsqlapi$(SQLAPI_UNICODE_SUFFIX)$(SQLAPI_DEBUG_SUFFIX)
SA_TARGET=$(SA_TARGET_NAME).a

$(SA_TARGET): $(DEPS) $(SA_OBJS)
	@$(CPP) -xar -o $@ $(SA_OBJS)

endif

include build/Makefile.SA_OBJS

include build/Makefile.UTILS_UNIX

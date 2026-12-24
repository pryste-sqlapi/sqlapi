# Makefile for SQLAPI++
# Linux/Unix version

.SUFFIXES:
.SUFFIXES: .cpp .obj

ifndef SQLAPI_OS
SQLAPI_OS=SQLAPI_LINUX
#SQLAPI_OS=SQLAPI_AIX
#SQLAPI_OS=SQLAPI_HPUX
#SQLAPI_OS=SQLAPI_OSX
$(warning SQLAPI: Build for $(SQLAPI_OS))
endif

ifndef CFG
CFG=release
$(warning SQLAPI: Build "release" configuration)
endif

ifndef CFG_LINK
CFG_LINK=dynamic
$(warning SQLAPI: Use "dynamic" configuration)
endif

CPP = $(SA_TOOLCHAIN_PREFIX)g++$(SA_CPP_VER)
CC = $(SA_TOOLCHAIN_PREFIX)gcc$(SA_CPP_VER)
AR = $(SA_TOOLCHAIN_PREFIX)ar
RUNLIB = $(SA_TOOLCHAIN_PREFIX)ranlib
LIBS = $(SA_LIBS)

SA_INCLUDE_SUFFIX=linux

ifndef SA_BUILD_OPTIONS
$(warning SQLAPI: Use BUILD_OPTIONS.Makefile)
SA_BUILD_OPTIONS=BUILD_OPTIONS.Makefile
endif
include $(SA_BUILD_OPTIONS)

SA_INCLUDES = -I../include
CPPDEFS += -D$(SQLAPI_OS)
ifneq ($(SA_DEFINE),)
CPPDEFS += -D$(SA_DEFINE)
endif
CPPFLAGS = -Wall
LDFLAGS = $(SA_LDFLAGS)
LDFLAGS_SONAME = -Wl,-soname,

ifdef SA_UNICODE
CPPDEFS += -DUNICODE -D_UNICODE -DSA_UNICODE
SQLAPI_UNICODE_SUFFIX=u
else
SQLAPI_UNICODE_SUFFIX=
endif

# Thread safe
ifdef SA_USE_PTHREAD
CPPDEFS += -DSA_USE_PTHREAD
ifeq "$(SQLAPI_OS)" "SQLAPI_SOLARIS"
CPPFLAGS += -pthreads
else
CPPFLAGS += -pthread
endif
LIBS += -lpthread
endif

# 64-bit version
ifdef SA_64BIT
CPPDEFS += -DSA_64BIT=1
endif
ifndef SA_TOOLCHAIN_PREFIX
ifdef SA_64BIT
ifeq "$(SQLAPI_OS)" "SQLAPI_AIX"
CPPFLAGS += -maix64 -fPIC
LDFLAGS += -maix64
else
CPPFLAGS += -m64 -fPIC
LDFLAGS += -m64
endif
else
ifdef SA_32BIT
CPPFLAGS += -m32
LDFLAGS += -m32
endif
endif
endif

ifdef SA_CPP_STD
SA_CPPFLAGS += -std=$(SA_CPP_STD)
endif

ifeq "$(SQLAPI_OS)" "SQLAPI_FREEBSD"
CPPFLAGS += -DFREEBSD
endif

ifeq "$(SQLAPI_OS)" "SQLAPI_AIX"
LIBS += -ldl
endif

ifeq "$(SQLAPI_OS)" "SQLAPI_OSX"
LDFLAGS += -dynamiclib -single_module ${wl}-flat_namespace ${wl}-undefined ${wl}suppress
LDFLAGS_SONAME = -Wl,-dylib_install_name -Wl,
ifndef SA_MACOSX_SYSROOT
SA_MACOSX_SYSROOT=/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk
endif
ifndef SA_MACOSX_MINVER
SA_MACOSX_MINVER=10.5
endif
CPPFLAGS += -isysroot $(SA_MACOSX_SYSROOT) -mmacosx-version-min=$(SA_MACOSX_MINVER)
LDFLAGS += -isysroot $(SA_MACOSX_SYSROOT) -mmacosx-version-min=$(SA_MACOSX_MINVER)
SA_INCLUDES += -I/usr/include/malloc
SHARED_EXT = dylib
else
SHARED_EXT = so
endif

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

ifdef SA_ODBC_SQL_WCHART_CONVERT
CPPDEFS  += -DSA_ODBC_SQL_WCHART_CONVERT=$(SA_ODBC_SQL_WCHART_CONVERT)
endif

ifdef SA_INFORMIX_ODBC64
CPPDEFS  += -DSA_INFORMIX_ODBC64
endif

ifdef SA_DB2_ODBC64
CPPDEFS  += -DSA_DB2_ODBC64
endif

ifeq "$(CFG)" "release"
CPPDEFS += -DNDEBUG
CPPFLAGS += -O2 -fno-strict-aliasing 
LDFLAGS += -s
SQLAPI_DEBUG_SUFFIX=
else
CPPFLAGS += -g -fno-strict-aliasing 
CPPDEFS += -D_DEBUG
SQLAPI_DEBUG_SUFFIX=d
endif

SA_NO_OLEDB=1
undefine SA_CLIENT_OLEDB

include build/Makefile.DBMS_GNU

ifdef SA_UNICODE
SA_OBJS += utf8.obj
endif

ifdef SA_USE_PCH
DEPS=osdep.h.gch
endif

ifeq "$(CFG_LINK)" "dynamic"

COMPILE_CC=$(CC) $(SA_CFLAGS) $(CPPFLAGS) -c -fPIC $(CPPDEFS) -o 
COMPILE_CPP=$(CPP) $(SA_CPPFLAGS) $(CPPFLAGS) -c -fPIC $(CPPDEFS) $(SA_CLI_DEFS) -o 
SA_TARGET_NAME=libsqlapi$(SQLAPI_UNICODE_SUFFIX)$(SQLAPI_DEBUG_SUFFIX)
SA_TARGET=$(SA_TARGET_NAME).$(SHARED_EXT)

ifeq "$(SQLAPI_OS)" "SQLAPI_AIX"
$(SA_TARGET): $(DEPS) $(SA_OBJS)
	@$(CPP) $(LDFLAGS) -shared $(SA_OBJS) $(LIBS) -o $@
else
$(SA_TARGET): $(DEPS) $(SA_OBJS)
	@$(CPP) $(LDFLAGS) -shared $(SA_OBJS) $(LIBS) $(LDFLAGS_SONAME)$@ -o $@
endif

else

COMPILE_CC=$(CC) $(SA_CFLAGS) $(CPPFLAGS) -c $(CPPDEFS) -o 
COMPILE_CPP=$(CPP) $(SA_CPPFLAGS) $(CPPFLAGS) -c $(CPPDEFS) $(SA_CLI_DEFS) -o 
SA_TARGET_NAME=libsqlapi$(SQLAPI_UNICODE_SUFFIX)$(SQLAPI_DEBUG_SUFFIX)
SA_TARGET=$(SA_TARGET_NAME).a

$(SA_TARGET): $(DEPS) $(SA_OBJS)
	@$(AR) r $@ $(SA_OBJS)
	@$(RUNLIB) $@

endif

include build/Makefile.SA_OBJS

include build/Makefile.UTILS_UNIX

// osdep.h

#if !defined(__OSDEP_H__)
#define __OSDEP_H__

#if defined(_WIN32) || defined(_WIN64) || defined(WIN32) || defined(WIN64) || defined(_WINDOWS) || defined(_WINDOWS_)
#ifndef SQLAPI_WINDOWS
#define SQLAPI_WINDOWS
#endif
#if (defined(_MSC_VER) && _MSC_VER >= 1400)

//#pragma warning (disable : 4793)

#define __STDC_LIB_EXT1__ 1
#endif
#if defined(__BORLANDC__) && (__BORLANDC__ > 0x520)
	#pragma warn -8059 // Structure packing size has changed
	#pragma warn -8061 // Initialization is only partially bracketed
	#ifdef NDEBUG
		#pragma warn -8004 // ... is assigned a value that is never used in function
		#pragma warn -8057 // Parameter is never used in function
	#endif
#endif
#endif

#ifdef SQLAPI_WINDOWS
#ifndef _WIN64
// MSVS 2005 works without this now
//#define _USE_32BIT_TIME_T 1
#else
#define SA_64BIT 1
#endif

#include <windows.h>
#endif

#include <stdlib.h>

#if (defined(SA_USE_MSC_CRTDBG) && defined(_MSC_VER) && defined(_DEBUG))
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include <stddef.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <locale.h>
#if !defined(SQLAPI_WINDOWS) || defined (CYGWIN)
#include <dlfcn.h>
#endif
#include <ctype.h>
#include <math.h>

#ifdef SA_64BIT
#define SYB_LP64 1 // for Sybase
#endif

#if defined(__PTRDIFF_TYPE__)  /* This case should work for GCC */
# define SA_INT_TO_PTR(X)  ((void*)(__PTRDIFF_TYPE__)(X))
#elif !defined(__GNUC__)       /* Works for compilers other than LLVM */
# define SA_INT_TO_PTR(X)  ((void*)&((char*)0)[X])
#elif defined(HAVE_STDINT_H)   /* Use this case if we have ANSI headers */
# define SA_INT_TO_PTR(X)  ((void*)(intptr_t)(X))
#else                          /* Generates a warning - but it always works     */
# define SA_INT_TO_PTR(X)  ((void*)(X))
#endif

#include <SQLAPI.h>

// special constant for 'static' API shared library handle
#define SQLAPI_STATIC_LIB_HANDLE ((void*)(-1l))

#ifdef SA_UNICODE
#ifdef SQLAPI_WINDOWS
#define SA_FMT_STR L"s"
#else
#define SA_FMT_STR L"S"
#include "utf8.h"
#include "utf16.h"
#endif
#define SA_UNICODE_WITH_UTF8 1
#else
#define SA_FMT_STR "s"
#undef SA_UNICODE_WITH_UTF8
#ifndef SQLAPI_WINDOWS
#include "utf16.h"
#endif
#endif

#ifndef SHARED_OBJ_EXT
#if defined(SQLAPI_WINDOWS)
#	define SHARED_OBJ_EXT _TSA(".dll")
#else
#if defined(SQLAPI_AIX)
#ifdef __64BIT__
#	define SHARED_OBJ_EXT ".a(shr_64.o)"
#else
#	define SHARED_OBJ_EXT ".a(shr.o)"
#endif
#else
#if defined(SQLAPI_HPUX)
#	define SHARED_OBJ_EXT ".sl"
#else
#if defined(SQLAPI_OSX)
#  define SHARED_OBJ_EXT ".dylib"
#else
#  define SHARED_OBJ_EXT ".so"
#endif
#endif
#endif
#endif
#endif

#if defined(SQLAPI_AIX)
#define EXT_DLOPEN_FLAGS RTLD_MEMBER
#define DB2_SUPPORTS_SQL_C_NUMERIC_UNIX
#else
#define EXT_DLOPEN_FLAGS 0
#endif

#define SA_MAKELONG(a, b)      (((int)((short)(a))) | (((int)((short)(b))) << 16))

void* sa_malloc(size_t size);
void* sa_calloc(size_t num, size_t size);
void sa_realloc(void** inPtr, size_t newLen);

int SAExtractVersionFromString(const SAString &sVerString);
void SALibraryFunctionAssert(bool evalAssert, const SAChar* szFunction);
void SAFreeLibrary(void* hLibrary);
#ifdef SQLAPI_WINDOWS
void *SAGetVersionInfo(LPCTSTR sDLLName);
int SAGetFileVersionFromString(LPCTSTR sDLLName);
int SAGetProductVersion(LPCTSTR sDLLName);
DWORD SAGetLastErrorText(SAString& sMessage);
HMODULE SALoadLibraryFromList(const SAString& sLibsList, SAString& sErrorMessage, SAString& sLibName, int flag = 0);
FARPROC SALoadLibraryFunction(void* hLibrary, const char* szFunction);

#include <float.h>
#define sa_isnan(x) _isnan(x)
// dlopen compatible flags for Windows
#define RTLD_LAZY 0
#define RTLD_GLOBAL 0
#else
#include <dlfcn.h>
void* SALoadLibraryFromList(const SAString& sLibsList, SAString& sErrorMessage, SAString& sLibName, int flag);
void* SALoadLibraryFunction(void* hLibrary, const char* szFunction);

#define sa_isnan(x) isnan(x)
#endif // defined(SQLAPI_WINDOWS)

#if (_MSC_VER >= 1300) && (WINVER < 0x0500)
// VC7 or later, building with pre-VC7 runtime libraries
extern "C" long _ftol2(double dblSource);
#endif

#include <samisc.h>
#include "saerrmsg.h"

// internal strtoull
#ifdef SQLAPI_WINDOWS
#	ifndef SA_INTERNAL_STRTOULL
#		if (_MSC_VER >= 1400)
#			define sa_strtoull(x,y,z) _strtoui64(x,y,z)
#		else
#			if defined(__MINGW32__) || (__BORLANDC__ > 0x630)
#				define sa_strtoull(x,y,z) strtoull(x,y,z)
#			else
#				define SA_INTERNAL_STRTOULL 1
#			endif
#		endif
#	endif
#else // ! SQLAPI_WINDOWS
#	if defined(SQLAPI_HPUX) || defined(SQLAPI_SCOOSR5)
#		define sa_strtoull(x,y,z) strtoul(x,y,z)
#	else
#		define sa_strtoull(x,y,z) strtoull(x,y,z)
#	endif
#endif // SQLAPI_WINDOWS

#ifdef SA_INTERNAL_STRTOULL
extern "C" sa_uint64_t sa_strtoull(const char *nptr, char **endptr, int base);
#endif

#ifdef __ANDROIDDD__
struct lconv
{
    /* Numeric (non-monetary) information.  */

    char *decimal_point;		/* Decimal point character.  */
    char *thousands_sep;		/* Thousands separator.  */
    /* Each element is the number of digits in each group;
    elements with higher indices are farther left.
    An element with value CHAR_MAX means that no further grouping is done.
    An element with value 0 means that the previous element is used
    for all groups farther left.  */
    char *grouping;

    /* Monetary information.  */

    /* First three chars are a currency symbol from ISO 4217.
    Fourth char is the separator.  Fifth char is '\0'.  */
    char *int_curr_symbol;
    char *currency_symbol;	/* Local currency symbol.  */
    char *mon_decimal_point;	/* Decimal point character.  */
    char *mon_thousands_sep;	/* Thousands separator.  */
    char *mon_grouping;		/* Like `grouping' element (above).  */
    char *positive_sign;		/* Sign for positive values.  */
    char *negative_sign;		/* Sign for negative values.  */
    char int_frac_digits;		/* Int'l fractional digits.  */
    char frac_digits;		/* Local fractional digits.  */
    /* 1 if currency_symbol precedes a positive value, 0 if succeeds.  */
    char p_cs_precedes;
    /* 1 iff a space separates currency_symbol from a positive value.  */
    char p_sep_by_space;
    /* 1 if currency_symbol precedes a negative value, 0 if succeeds.  */
    char n_cs_precedes;
    /* 1 iff a space separates currency_symbol from a negative value.  */
    char n_sep_by_space;
    /* Positive and negative sign positions:
    0 Parentheses surround the quantity and currency_symbol.
    1 The sign string precedes the quantity and currency_symbol.
    2 The sign string follows the quantity and currency_symbol.
    3 The sign string immediately precedes the currency_symbol.
    4 The sign string immediately follows the currency_symbol.  */
    char p_sign_posn;
    char n_sign_posn;
    /* 1 if int_curr_symbol precedes a positive value, 0 if succeeds.  */
    char int_p_cs_precedes;
    /* 1 iff a space separates int_curr_symbol from a positive value.  */
    char int_p_sep_by_space;
    /* 1 if int_curr_symbol precedes a negative value, 0 if succeeds.  */
    char int_n_cs_precedes;
    /* 1 iff a space separates int_curr_symbol from a negative value.  */
    char int_n_sep_by_space;
    /* Positive and negative sign positions:
    0 Parentheses surround the quantity and int_curr_symbol.
    1 The sign string precedes the quantity and int_curr_symbol.
    2 The sign string follows the quantity and int_curr_symbol.
    3 The sign string immediately precedes the int_curr_symbol.
    4 The sign string immediately follows the int_curr_symbol.  */
    char int_p_sign_posn;
    char int_n_sign_posn;
};

char *setlocale(int category, const char *locale);
struct lconv* localeconv(void);
#endif


#ifdef SQLAPI_WINDOWS
#define sa_atomic_int LONG
#define sa_atomic_increment(x) InterlockedIncrement(&(x))
#define sa_atomic_decrement(x) InterlockedDecrement(&(x))
#else
#if (__cplusplus >= 201103) && !defined(SA_DISABLE_ATOMIC_HEADER)
// Use C++11 atomics
#include <atomic>
#define sa_atomic_int std::atomic_long
#define sa_atomic_increment(x) (atomic_fetch_add(&(x), 1l) + 1l)
#define sa_atomic_decrement(x) (atomic_fetch_sub(&(x), 1l) - 1l)
#else
// Disable SAString references if thread-safe required
#if defined(SA_USE_PTHREAD) && defined(SA_USE_PTHREAD_FOR_ATOMIC)
class sa_atomic_int
{
private:
	int value;
	SAMutex lock;

public:
	sa_atomic_int(): value(0) {};
	sa_atomic_int(int v): value(v) {};

	int operator --() {
		SACriticalSectionScope cs(&lock);
		int result = --value;
		return result;
	}

	int operator ++() {
		SACriticalSectionScope cs(&lock);
		int result = ++value;
		return result;
	}

	operator int () {
		SACriticalSectionScope cs(&lock);
		int result = value;
		return result;
	}
};
#else
#define sa_atomic_int long
#endif
#define sa_atomic_increment(x) ++(x)
#define sa_atomic_decrement(x) --(x)
#endif
#endif

#ifdef SQLAPI_WINDOWS
BSTR SA_SysAllocString(const SAString& s);
#endif

#endif // !defined(__OSDEP_H__)

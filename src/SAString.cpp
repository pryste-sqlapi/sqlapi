// SAString.cpp
//
#include "osdep.h"
#include "ISAClient.h"

//////////////////////////////////////////////////////////////////////
// SAString Class
//////////////////////////////////////////////////////////////////////

struct SAStringConvertedData
{
	size_t nDataLength;        // length of converted data (including terminator)
	// !SAChar ConvertedData[nDataLength+1]

#ifdef SA_UNICODE
	char* data()		// char * to converted data
	{
		return (char*)(this + 1);
	}
#else	// !SA_UNICODE
	wchar_t* data()	// wchar_t * to converted data
	{
		return (wchar_t*)(this + 1);
	}
#endif	//!SA_UNICODE
};

#ifndef SQLAPI_WINDOWS
struct SAStringUtf16Data
{
	size_t nDataLength;
	UTF16* data() { return (UTF16*)(this + 1); };
};
#endif

struct SAStringData
{
	SAMutex* pConverterMutex;
	SAStringConvertedData* pConvertedData;	// pointer to converted data, if any

#ifdef SA_UNICODE
	SAStringConvertedData* pUTF8Data;
	// nDataLength*sizeof(SAChar) - real length of binary data
	// also true: nLengthInBytes % sizeof(SAChar)
	// In bytes [0..sizeof(SAChar)-1]
	size_t nBinaryDataLengthDiff;
#endif	// SA_UNICODE
#ifndef SQLAPI_WINDOWS
	SAStringUtf16Data* pUTF16Data;
#endif

	sa_atomic_int nRefs;	// reference count
	size_t nDataLength;		// length of data (including terminator)
	size_t nAllocLength;	// length of allocation
	// SAChar data[nAllocLength]

	SAChar* data()           // SAChar * to managed data
	{
		return (SAChar*)(this + 1);
	}

	SAStringData() : pConverterMutex(NULL), pConvertedData(NULL), nRefs(-1), nDataLength(0l), nAllocLength(0l)
	{
#ifdef SA_UNICODE
		pUTF8Data = NULL;
		nBinaryDataLengthDiff = 0l;
#endif	// SA_UNICODE
#ifndef SQLAPI_WINDOWS
		pUTF16Data = NULL;
#endif
	}
};

/*! \class SAString
SAString is a subsidiary class. SAString object consists of a variable-length sequence of characters.
The SAString class provides support for manipulating strings.

It is intended to replace and extend the functionality normally provided by the C run-time library string package.
The SAString class supplies member functions and operators for simplified string handling.
The class also provides constructors and operators for constructing, assigning, and comparing SAString objects and standard C++ string data types.

Concatenation and comparison operators, together with simplified memory management,
make SAString objects easier to use than ordinary character arrays.

\remarks
SAString is based on the SAChar data type. If the symbol SA_UNICODE is defined for your program,
SAChar is defined as type wchar_t, a 16-/32-bit character type; otherwise, it is defined as char,
the normal 8-bit character type (default, SA_UNICODE is not defined). Under Unicode, then,
SAString objects are composed of 16-bit characters. Without Unicode, they are composed of 8-bit char type.
When not using SA_UNICODE, SAString is enabled for multibyte character sets.
Note that for multibyte strings, SAString still counts, returns, and manipulates strings based on 8-bit characters,
and your application must interpret multibyte lead and trail bytes itself.
SAString objects follow "value semantics". A SAString object represents a unique value.
Think of a SAString as an actual string, not as a pointer to a string.
A SAString object represents a sequence of a variable number of characters.
SAString objects can be thought of as arrays of characters.
When SAString objects are copied, the Library increments a reference count rather than copying the data.
This makes passing parameters by value and returning SAString objects by value more efficient.
These operations cause the copy constructor to be called, sometimes more than once.
Incrementing a reference count reduces that overhead for these common operations and makes using SAString a more attractive option.
As each copy is destroyed, the reference count in the original object is decremented.
The original SAString object is not destroyed until its reference count is reduced to zero.
*/

// For an empty string, m_pchData will point here
// (note: avoids special case of checking for NULL m_pchData)
// empty string data (and locked)
struct saInitData
{
	SAStringData header;
	SAChar data[1];	// SAChar data[nAllocLength+1]

	saInitData()
	{
		data[0] = 0;
	}
};

static saInitData _saInitData;
static SAStringData* _saDataNil = &_saInitData.header;
static const SAChar* _saPchNil = &_saInitData.data[0];
// special function to make saEmptyString work even during initialization
static const SAString& saGetEmptyString()
{
	return *(SAString*)&_saPchNil;
}
#define saEmptyString saGetEmptyString()

#define MAX_SA_STRING_LEN ((SIZE_MAX - sizeof(SAStringData)) / sizeof(SAChar) - 1)

void SAString::AllocBuffer(size_t nLen)
// always allocate one extra character for '\0' termination
// assumes [optimistically] that data length will equal allocation length
{
	assert(nLen <= SIZE_MAX - 1);    // max size (enough room for 1 extra)

	if (nLen == 0)
		Init();
	else
	{
		size_t nAllocLength = nLen;
#ifdef SA_STRING_EXT
		if (m_pchData != NULL && nAllocLength < (MAX_SA_STRING_LEN / 2))
			nAllocLength *= 2;
#endif
		if (nAllocLength >= MAX_SA_STRING_LEN)
			throw SAException(SA_Library_Error, SA_Library_Error_Nomem, -1, IDS_NO_MEM);

		SAStringData* pData;
		pData = (SAStringData*)
			new unsigned char[sizeof(SAStringData) + (nAllocLength + 1) * sizeof(SAChar)];
		pData->nAllocLength = nAllocLength;

		// start of SAString special
		pData->pConverterMutex =
#ifdef SA_STR_SAFE_CONVERT_DATA
			new SAMutex();
#else
			NULL;
#endif
		pData->pConvertedData = NULL;
#ifdef SA_UNICODE
		pData->pUTF8Data = NULL;
		pData->nBinaryDataLengthDiff = 0l;
#endif	// SA_UNICODE
#ifndef SQLAPI_WINDOWS
		pData->pUTF16Data = NULL;
#endif
		// end of SAString special

		pData->nRefs = 1;
		pData->data()[nLen] = _TSA('\0');
		pData->nDataLength = nLen;
		m_pchData = pData->data();
	}
}

/*static */
void SAString::FreeData(SAStringData* pData)
{
#ifdef SA_UNICODE
	if (pData->pUTF8Data)
		delete[](unsigned char*)pData->pUTF8Data;
#endif
#ifndef SQLAPI_WINDOWS
	if (pData->pUTF16Data)
		delete[](unsigned char*)pData->pUTF16Data;
#endif
	if (pData->pConverterMutex)
		delete pData->pConverterMutex;
	if (pData->pConvertedData)
		delete[](unsigned char*)pData->pConvertedData;
	if (pData)
		delete[](unsigned char*)pData;
}

//////////////////////////////////////////////////////////////////////////////
// concatenate in place

#ifdef SA_UNICODE

void SAString::ConcatBinaryInPlace(size_t nSrcLenInBytes, const void* pSrcData)
{
	// concatenating an empty string is a no-op!
	if (nSrcLenInBytes == 0)
		return;

	{
		SACriticalSectionScope csConvert(GetData()->pConverterMutex);

		// if a conversion has been made already, it is not valid any more
		if (GetData()->pConvertedData)
			delete[](unsigned char*)GetData()->pConvertedData;
		GetData()->pConvertedData = NULL;

		if (GetData()->pUTF8Data)
			delete[](unsigned char*)GetData()->pUTF8Data;
		GetData()->pUTF8Data = NULL;
#ifndef SQLAPI_WINDOWS
		if (GetData()->pUTF16Data)
			delete[](unsigned char*)GetData()->pUTF16Data;
		GetData()->pUTF16Data = NULL;
#endif
	}

	// if the buffer is too small, or we have a width mis-match, just
	//   allocate a new buffer (slow but sure)
	size_t nNewLenInBytes = GetBinaryLength() + nSrcLenInBytes;
	size_t nBinaryDataLengthDiff = nNewLenInBytes % sizeof(SAChar);
	// allocate at least so many characters that all binary data could be stored (round up if necessary)
	size_t nNewLenInChars = nNewLenInBytes / sizeof(SAChar) + (nBinaryDataLengthDiff ? 1 : 0);
	if (GetData()->nRefs > 1 || nNewLenInChars > GetData()->nAllocLength)
	{
		// we have to grow the buffer, use the ConcatCopy routine
		SAStringData* pOldData = GetData();
		ConcatBinaryCopy(GetBinaryLength(), (const void*)m_pchData, nSrcLenInBytes, pSrcData);
		assert(pOldData != NULL);
		SAString::Release(pOldData);
	}
	else
	{
		// fast concatenation when buffer big enough
		memcpy((unsigned char*)m_pchData + GetBinaryLength(), pSrcData, nSrcLenInBytes);
		GetData()->nDataLength = nNewLenInChars;
		GetData()->nBinaryDataLengthDiff = nBinaryDataLengthDiff;
		assert(GetData()->nDataLength <= GetData()->nAllocLength);
		m_pchData[GetData()->nDataLength] = _TSA('\0');
	}
}

#endif	// SA_UNICODE

void SAString::ConcatInPlace(size_t nSrcLen, const SAChar* lpszSrcData)
{
	//  -- the main routine for += operators

	// concatenating an empty string is a no-op!
	if (nSrcLen == 0)
		return;

	{
		SACriticalSectionScope csConvert(GetData()->pConverterMutex);

		// if a conversion has been made already, it is not valid any more
		if (GetData()->pConvertedData)
			delete[](unsigned char*)GetData()->pConvertedData;
		GetData()->pConvertedData = NULL;
		// whether we have binary data or not
		// it will no longer be binary after we apply SAChar* concatenation
#ifdef SA_UNICODE
		if (GetData()->pUTF8Data)
			delete[](unsigned char*)GetData()->pUTF8Data;
		GetData()->pUTF8Data = NULL;
		GetData()->nBinaryDataLengthDiff = 0l;
#endif
#ifndef SQLAPI_WINDOWS
		if (GetData()->pUTF16Data)
			delete[](unsigned char*)GetData()->pUTF16Data;
		GetData()->pUTF16Data = NULL;
#endif
	}

	// if the buffer is too small, or we have a width mis-match, just
	//   allocate a new buffer (slow but sure)
	if (GetData()->nRefs > 1 || GetData()->nDataLength + nSrcLen > GetData()->nAllocLength)
	{
		// we have to grow the buffer, use the ConcatCopy routine
		SAStringData* pOldData = GetData();
		ConcatCopy(GetData()->nDataLength, m_pchData, nSrcLen, lpszSrcData);
		assert(pOldData != NULL);
		SAString::Release(pOldData);
	}
	else
	{
		// fast concatenation when buffer big enough
		memcpy(m_pchData + GetData()->nDataLength, lpszSrcData, nSrcLen * sizeof(SAChar));
		GetData()->nDataLength += nSrcLen;
		assert(GetData()->nDataLength <= GetData()->nAllocLength);
		m_pchData[GetData()->nDataLength] = '\0';
	}
}

const SAString& SAString::operator+=(const SAChar* lpsz)
{
	ConcatInPlace(SafeStrlen(lpsz), lpsz);
	return *this;
}

const SAString& SAString::operator+=(SAChar ch)
{
	ConcatInPlace(1, &ch);
	return *this;
}

#ifdef SA_UNICODE
const SAString& SAString::operator+=(char ch)
{
	*this += (SAChar)ch;
	return *this;
}
#endif	// SA_UNICODE


const SAString& SAString::operator+=(const SAString& string)
{
#ifdef SA_UNICODE

	// Under Unicode we should be aware that *this or string (or both)
	// can be binary string with length not being multiply of sizeof(SAChar),
	// so we should concatinate bytes, not characters
	ConcatBinaryInPlace(string.GetBinaryLength(), (const void*)string);
	return *this;

#else	// !SA_UNICODE

	// byte == character in non-Unicode build
	ConcatInPlace(string.GetData()->nDataLength, string.m_pchData);
	return *this;

#endif	// !SA_UNICODE
}

///////////////////////////////////////////////////////////////////////////////
// Advanced direct buffer access
/*!
\param nMinBufLength
The minimum size of the character buffer in characters. This value does not include space for a null terminator.

\returns
A pointer to the object's (null-terminated) character buffer.

\remarks
Returns a pointer to the internal character buffer for the SAString object.
If you use the pointer returned by GetBuffer to change the string contents,
you must call ReleaseBuffer before using any other SAString member functions.
The buffer memory will be freed automatically when the SAString object is destroyed.
*/
SAChar* SAString::GetBuffer(size_t nMinBufLength)
{
	assert(nMinBufLength <= SIZE_MAX - 1);

	if (GetData()->nRefs > 1 || nMinBufLength > GetData()->nAllocLength)
	{
		// we have to grow the buffer
		SAStringData* pOldData = GetData();
		size_t nOldLen = GetData()->nDataLength;   // AllocBuffer will tromp it
		if (nMinBufLength < nOldLen)
			nMinBufLength = nOldLen;
		AllocBuffer(nMinBufLength);
		memcpy(m_pchData, pOldData->data(), (nOldLen + 1) * sizeof(SAChar));
		GetData()->nDataLength = nOldLen;
		SAString::Release(pOldData);
	}
	assert(GetData()->nRefs <= 1);

	// return a pointer to the character storage for this string
	assert(m_pchData != NULL);
	return m_pchData;
}

/*!
\param nNewLength
The new length of the string in characters, not counting a null terminator.
If the string is null-terminated, the -1 default value sets the SAString size to the current length of the string.

\remarks
Use ReleaseBuffer to end use of a buffer allocated by GetBuffer. If you know that the string in
the buffer is null-terminated, you can omit the nNewLength argument. If your string is not
null-terminated, then use nNewLength to specify its length. The address returned by GetBuffer
is invalid after the call to ReleaseBuffer or any other SAString operation.
*/
void SAString::ReleaseBuffer(size_t nNewLength/* = SIZE_MAX*/)
{
	CopyBeforeWrite();  // just in case GetBuffer was not called

	if (SIZE_MAX == nNewLength)
		nNewLength = sa_tcslen(m_pchData); // zero terminated

	assert(nNewLength <= GetData()->nAllocLength);
	GetData()->nDataLength = nNewLength;
	m_pchData[nNewLength] = '\0';

#ifdef SA_UNICODE
	GetData()->nBinaryDataLengthDiff = 0l;
#endif	// SA_UNICODE
}

/*!
\returns
A pointer to a SAString object or null-terminated string.

\remarks
Call this member function to lock a string in the buffer.\n
By calling LockBuffer, you create a copy of the string, and then set the reference count to -1.
When the reference count is set to -1, the string in the buffer is considered
to be in a "locked" state.  While in a locked state, the string is protected in two ways:

\li No other string can get a reference to the data in the locked string, even if that string is assigned to the locked string.
\li The locked string will never reference another string, even if that other string is copied to the locked string.

By locking the string in the buffer, you ensure that the string's exclusive hold on the buffer will remain intact.\n
After you have finished with LockBuffer, call UnlockBuffer to reset the reference count to 1.
*/
SAChar* SAString::LockBuffer()
{
	SAChar* lpsz = GetBuffer(0);
	GetData()->nRefs = -1;
	return lpsz;
}

/*!
\remarks
Call this member function to unlock the buffer that was previously secured by calling LockBuffer. UnlockBuffer resets the reference count to 1.\n
The SAString destructor implies UnlockBuffer to ensure that you do not leave the buffer locked when the destructor is called.
*/
void SAString::UnlockBuffer()
{
	assert(GetData()->nRefs == -1);
	if (GetData() != _saDataNil)
		GetData()->nRefs = 1;
}

void SAString::CopyBeforeWrite()
{
	if (GetData()->nRefs > 1)
	{
		// keep our reference until the data is copied, other threads can release theirs
		SAStringData* pData = GetData();
		AllocBuffer(pData->nDataLength);
		memcpy(m_pchData, pData->data(), (pData->nDataLength + 1) * sizeof(SAChar));
		Release(pData);
	}
	// start of SAString special
	else
	{
		SACriticalSectionScope csConvert(GetData()->pConverterMutex);

		// if a conversion has been made already, it is not valid any more
		if (GetData()->pConvertedData)
			delete[](unsigned char*)GetData()->pConvertedData;
		GetData()->pConvertedData = NULL;

#ifdef SA_UNICODE
		if (GetData()->pUTF8Data)
			delete[](unsigned char*)GetData()->pUTF8Data;
		GetData()->pUTF8Data = NULL;
		GetData()->nBinaryDataLengthDiff = 0l;
#endif	// SA_UNICODE
#ifndef SQLAPI_WINDOWS
		if (GetData()->pUTF16Data)
			delete[](unsigned char*)GetData()->pUTF16Data;
		GetData()->pUTF16Data = NULL;
#endif
	}
	// end of SAString special
	assert(GetData()->nRefs <= 1);
}

void SAString::AllocBeforeWrite(size_t nLen)
{
	if (GetData()->nRefs > 1 || nLen > GetData()->nAllocLength)
	{
		Release();
		AllocBuffer(nLen);
	}
	// start of SAString special
	else
	{
		SACriticalSectionScope csConvert(GetData()->pConverterMutex);

		// if a conversion has been made already, it is not valid any more
		if (GetData()->pConvertedData)
			delete[](unsigned char*)GetData()->pConvertedData;
		GetData()->pConvertedData = NULL;

#ifdef SA_UNICODE
		if (GetData()->pUTF8Data)
			delete[](unsigned char*)GetData()->pUTF8Data;
		GetData()->pUTF8Data = NULL;
		GetData()->nBinaryDataLengthDiff = 0l;
#endif	// SA_UNICODE
#ifndef SQLAPI_WINDOWS
		if (GetData()->pUTF16Data)
			delete[](unsigned char*)GetData()->pUTF16Data;
		GetData()->pUTF16Data = NULL;
#endif
	}
	// end of SAString special
	assert(GetData()->nRefs <= 1);
}

void SAString::Release()
{
	if (GetData() != _saDataNil)
	{
		assert(GetData()->nRefs != 0);
		if (sa_atomic_decrement(GetData()->nRefs) <= 0)
			FreeData(GetData());
		Init();
	}
}

/*static */
void SAString::Release(SAStringData* pData)
{
	if (pData != _saDataNil)
	{
		assert(pData->nRefs != 0);
		if (sa_atomic_decrement(pData->nRefs) <= 0)
			FreeData(pData);
	}
}

void SAString::Init()
{
	m_pchData = saEmptyString.m_pchData;
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SAStringData* SAString::GetData() const
{
	assert(m_pchData != NULL);
	return ((SAStringData*)m_pchData) - 1;
}

//! Constructs an empty SAString
/*!
Because the constructors copy the input data into new allocated storage, you should
be aware that memory exceptions may result. Note that some of these constructors act as conversion functions.
This allows you to substitute, for example, an const char* where a SAString object is expected.
*/
SAString::SAString()
{
	Init();
}

//! Copy constructor
SAString::SAString(const SAString& stringSrc)
{
	assert(stringSrc.GetData()->nRefs != 0);
	if (stringSrc.GetData()->nRefs >= 0)
	{
		assert(stringSrc.GetData() != _saDataNil);
		m_pchData = stringSrc.m_pchData;
		(void)sa_atomic_increment(GetData()->nRefs);
	}
	else
	{
		Init();
		*this = stringSrc;
	}
}

//! Initializes SAString from an ANSI (multibyte) string
SAString::SAString(const SAChar* lpsz)
{
	Init();
	size_t nLen = SafeStrlen(lpsz);
	if (nLen != 0)
	{
		AllocBuffer(nLen);
		memcpy(m_pchData, lpsz, nLen * sizeof(SAChar));
	}
}

/////////////////////////////////////////////////////////////////////////////
// Special conversion constructors

#ifdef SA_UNICODE

//! Initializes SAString from an ANSI (multibyte) string (converts to SAChar)
SAString::SAString(const char* lpsz)
{
	Init();
	size_t nSrcLen = lpsz != NULL ? strlen(lpsz) : 0;
	if (nSrcLen != 0)
	{
		AllocBuffer(nSrcLen);
		ReleaseBuffer(SAMultiByteToWideChar(m_pchData, lpsz, nSrcLen));
	}
}

//! Initializes SAString from subset of characters from an ANSI (multibyte) string (converts to SAChar)
SAString::SAString(const char* lpch, size_t nLength)
{
	Init();
	if (nLength != 0)
	{
		AllocBuffer(nLength);
		ReleaseBuffer(SAMultiByteToWideChar(m_pchData, lpch, nLength));
	}
}

#else	// !SA_UNICODE

//! Initializes SAString from a UNICODE string (converts to SAChar)
SAString::SAString(const wchar_t* lpsz)
{
	Init();
	int nSrcLen = lpsz != NULL ? (int)wcslen(lpsz) : 0;
	if (nSrcLen != 0)
	{
		AllocBuffer(nSrcLen * MB_CUR_MAX);
		ReleaseBuffer(SAWideCharToMultiByte(m_pchData, lpsz, nSrcLen));
	}
}

//! Initializes SAString from subset of characters from a UNICODE string (converts to SAChar)
SAString::SAString(const wchar_t* lpch, size_t nLength)
{
	Init();
	if (nLength != 0)
	{
		AllocBuffer(nLength * MB_CUR_MAX);
		ReleaseBuffer(SAWideCharToMultiByte(m_pchData, lpch, nLength));
	}
}

#endif //!SA_UNICODE

SAString::SAString(const SAChar* lpch, size_t nLength)
{
	Init();
	if (nLength != 0)
	{
		assert(lpch);
		AllocBuffer(nLength);
		memcpy(m_pchData, lpch, nLength * sizeof(SAChar));
	}
}

//! Initializes SAString from unsigned characters (converts to SAChar)
SAString::SAString(const unsigned char* psz)
{
	Init();
	*this = (const char*)psz;
}

//////////////////////////////////////////////////////////////////////////////
// More sophisticated construction

//! Initializes SAString from a single character
SAString::SAString(SAChar ch, size_t nRepeat)
{
	Init();
	if (nRepeat >= 1)
	{
		AllocBuffer(nRepeat);
#ifdef SA_UNICODE
		for (size_t i = 0; i < nRepeat; ++i)
			m_pchData[i] = ch;
#else
		memset(m_pchData, ch, nRepeat);
#endif
	}
}

//! Special constructor for binary data (no conversion to SAChar)
SAString::SAString(const void* pBuffer, size_t nLengthInBytes)
{
#ifdef SA_UNICODE

	Init();
	if (nLengthInBytes != 0)
	{
		assert(pBuffer);
		size_t nBinaryDataLengthDiff = nLengthInBytes % sizeof(SAChar);
		// allocate at least so many characters that all binary data can be stored (round up if necessary)
		size_t nLengthInChars = nLengthInBytes / sizeof(SAChar) + (nBinaryDataLengthDiff ? 1 : 0);
		AllocBuffer(nLengthInChars);
		// if nLengthInBytes is not a multiply of sizeof(SAChar)
		// we have to save the difference
		GetData()->nBinaryDataLengthDiff = nBinaryDataLengthDiff;
		memcpy(m_pchData, pBuffer, nLengthInBytes);
	}

#else	// !SA_UNICODE

	// byte == character in non-Unicode build
	Init();
	if (nLengthInBytes != 0)
	{
		assert(pBuffer);
		AllocBuffer(nLengthInBytes);
		memcpy(m_pchData, pBuffer, nLengthInBytes);
	}

#endif	// !SA_UNICODE
}

#ifdef SA_USE_STL
//! Copy STL data constrictor
SAString::SAString(const std::string& stringSrc)
{
	Init();
	*this = stringSrc.c_str();
}

//! Copy STL UNICODE data constrictor
SAString::SAString(const std::wstring& stringSrc)
{
	Init();
	*this = stringSrc.c_str();
}
#endif

SAString::~SAString()
{
	if (GetData() != _saDataNil)
	{
		//  free any attached data
		if (sa_atomic_decrement(GetData()->nRefs) <= 0)
			FreeData(GetData());
	}
}

//! Makes this SAString object an empty string and frees memory as appropriate.
void SAString::Empty()
{
	if (GetData()->nDataLength == 0)
		return;

	if (GetData()->nRefs >= 0)
		Release();
	else
		*this = _saPchNil;

	assert(GetData()->nDataLength == 0);
	assert(GetData()->nRefs < 0 || GetData()->nAllocLength == 0);
}

/*!
* \returns
* Nonzero if the SAString object has 0 length; otherwise 0.
*
* \remarks
* Tests a SAString object for the empty condition.
*
* \see
* GetLength | GetMultiByteCharsLength | GetWideCharsLength
*/
bool SAString::IsEmpty() const
{
	return GetData()->nDataLength == 0;
}

/*!
\returns
Returns the number of characters in a SAString object.

\remarks
Call this member function to get a count of characters in this SAString object.
The count does not include a null terminator.
For multibyte character sets, GetLength counts each 8-bit character; that is, a
lead and trail byte in one multibyte character are counted as two bytes.

\see
IsEmpty
*/
size_t SAString::GetLength() const
{
	return GetData()->nDataLength;
}

/*!
\returns
A character pointer to the string's data.

\remarks
This useful casting operator provides an efficient method to access the null-terminated
C string contained in a SAString object. No characters are copied; only a pointer is returned.
Be careful with this operator. If you change a SAString object after you have obtained
the character pointer, you may cause a reallocation of memory that invalidates the pointer.
*/
SAString::operator const SAChar* () const
{
	return m_pchData;
}

//////////////////////////////////////////////////////////////////////////////
// Assignment operators
//  All assign a new value to the string
//      (a) first see if the buffer is big enough
//      (b) if enough room, copy on top of old buffer, set size and type
//      (c) otherwise free old string data, and create a new one
//
//  All routines return the new string (but as a 'const SAString&' so that
//      assigning it again will cause a copy, eg: s1 = s2 = "hi there".
//

#ifdef SA_UNICODE

void SAString::AssignBinaryCopy(size_t nSrcLenInBytes, const void* pSrcData)
{
	size_t nBinaryDataLengthDiff = nSrcLenInBytes % sizeof(SAChar);
	// allocate at least so many characters that all binary data could be stored (round up if necessary)
	size_t nSrcLenInChars = nSrcLenInBytes / sizeof(SAChar) + (nBinaryDataLengthDiff ? 1 : 0);

	AllocBeforeWrite(nSrcLenInChars);
	memcpy(m_pchData, pSrcData, nSrcLenInBytes);
	GetData()->nDataLength = nSrcLenInChars;
	m_pchData[nSrcLenInChars] = '\0';

	// if nSrcLenInBytes is not a multiply of sizeof(SAChar)
	// we have to save the difference
	GetData()->nBinaryDataLengthDiff = nBinaryDataLengthDiff;
}

#endif	// SA_UNICODE

void SAString::AssignCopy(size_t nSrcLen, const SAChar* lpszSrcData)
{
	AllocBeforeWrite(nSrcLen);
	memcpy(m_pchData, lpszSrcData, nSrcLen * sizeof(SAChar));
	GetData()->nDataLength = nSrcLen;
	m_pchData[nSrcLen] = '\0';
}

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(const SAString& stringSrc)
{
	if (m_pchData != stringSrc.m_pchData)
	{
		if ((GetData()->nRefs < 0 && GetData() != _saDataNil) ||
			stringSrc.GetData()->nRefs < 0)
		{
			// actual copy necessary since one of the strings is locked
#ifdef SA_UNICODE

			// Under Unicode we should be aware that stringSrc
			// can be binary string with length not being multiply of sizeof(SAChar),
			// so we should copy bytes, not characters
			AssignBinaryCopy(stringSrc.GetBinaryLength(), (const void*)stringSrc);

#else	// !SA_UNICODE

			AssignCopy(stringSrc.GetData()->nDataLength, stringSrc.m_pchData);

#endif	// !SA_UNICODE
		}
		else
		{
			// can just copy references around
			Release();
			assert(stringSrc.GetData() != _saDataNil);
			m_pchData = stringSrc.m_pchData;
			(void)sa_atomic_increment(GetData()->nRefs);
		}
	}
	return *this;
}

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator =(const SAChar* lpsz)
{
	AssignCopy(SafeStrlen(lpsz), lpsz);
	return *this;
}

/////////////////////////////////////////////////////////////////////////////
// Special conversion assignment

#ifdef SA_UNICODE

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(const char* lpsz)
{
	size_t nSrcLen = lpsz ? strlen(lpsz) : 0;
	AllocBeforeWrite(nSrcLen);
	ReleaseBuffer(SAMultiByteToWideChar(m_pchData, lpsz, nSrcLen));
	return *this;
}

#else //!SA_UNICODE

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(const wchar_t* lpsz)
{
	int nSrcLen = lpsz ? (int)wcslen(lpsz) : 0;
	AllocBeforeWrite(nSrcLen * 2);
	ReleaseBuffer(SAWideCharToMultiByte(m_pchData, lpsz, nSrcLen));
	return *this;
}

#endif  //!SA_UNICODE

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(SAChar ch)
{
	AssignCopy(1, &ch);
	return *this;
}

#ifdef SA_UNICODE

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(char ch)
{
	*this = (SAChar)ch;
	return *this;
}

#endif

/*! \remarks
The SAString assignment (=) operator reinitializes an existing SAString object with new data.
If the destination string (that is, the left side) is already large enough to store the new data,
no new memory allocation is performed.
*/
const SAString& SAString::operator=(const unsigned char* psz)
{
	*this = (const char*)psz;
	return *this;
}

//////////////////////////////////////////////////////////////////////////////
// concatenation

// NOTE: "operator+" is done as friend functions for simplicity
//      There are three variants:
//          SAString + SAString
// and for ? = SAChar, const SAChar*
//          SAString + ?
//          ? + CString

#ifdef SA_UNICODE

void SAString::ConcatBinaryCopy(size_t nSrc1LenInBytes, const void* pSrc1Data,
	size_t nSrc2LenInBytes, const void* pSrc2Data)
{
	// -- master concatenation routine (binary)
	// Concatenate two sources
	// -- assume that 'this' is a new SAString object

	size_t nNewLenInBytes = nSrc1LenInBytes + nSrc2LenInBytes;
	if (nNewLenInBytes != 0)
	{
		size_t nBinaryDataLengthDiff = nNewLenInBytes % sizeof(SAChar);
		// allocate at least so many characters that all binary data could be stored (round up if necessary)
		size_t nNewLenInChars = nNewLenInBytes / sizeof(SAChar) + (nBinaryDataLengthDiff ? 1 : 0);

		AllocBuffer(nNewLenInChars);
		// if nNewLengthInBytes is not a multiply of sizeof(SAChar)
		// we have to save the difference
		GetData()->nBinaryDataLengthDiff = nBinaryDataLengthDiff;
		memcpy((unsigned char*)m_pchData, pSrc1Data, nSrc1LenInBytes);
		memcpy((unsigned char*)m_pchData + nSrc1LenInBytes, pSrc2Data, nSrc2LenInBytes);
	}
}

#endif	// SA_UNICODE

void SAString::ConcatCopy(size_t nSrc1Len, const SAChar* lpszSrc1Data,
	size_t nSrc2Len, const SAChar* lpszSrc2Data)
{
	// -- master concatenation routine
	// Concatenate two sources
	// -- assume that 'this' is a new SAString object

	size_t nNewLen = nSrc1Len + nSrc2Len;
	if (nNewLen != 0)
	{
		AllocBuffer(nNewLen);
		memcpy(m_pchData, lpszSrc1Data, nSrc1Len * sizeof(SAChar));
		memcpy(m_pchData + nSrc1Len, lpszSrc2Data, nSrc2Len * sizeof(SAChar));
	}
}

SAString operator+(const SAString& string1, const SAString& string2)
{
#ifdef SA_UNICODE

	// Under Unicode we should be aware that *this or string (or both)
	// can be binary string with length not being multiply of sizeof(SAChar),
	// so we should concatinate bytes, not characters
	SAString s;
	s.ConcatBinaryCopy(string1.GetBinaryLength(), (const void*)string1,
		string2.GetBinaryLength(), (const void*)string2);
	return s;

#else	// !SA_UNICODE

	SAString s;
	s.ConcatCopy(string1.GetData()->nDataLength, string1.m_pchData,
		string2.GetData()->nDataLength, string2.m_pchData);
	return s;

#endif	// !SA_UNICODE
}

SAString operator+(const SAString& string, const SAChar* lpsz)
{
	SAString s;
	s.ConcatCopy(string.GetData()->nDataLength, string.m_pchData,
		SAString::SafeStrlen(lpsz), lpsz);
	return s;
}

SAString operator+(const SAChar* lpsz, const SAString& string)
{
	SAString s;
	s.ConcatCopy(SAString::SafeStrlen(lpsz), lpsz, string.GetData()->nDataLength,
		string.m_pchData);
	return s;
}

SAString operator+(const SAString& string1, SAChar ch)
{
	SAString s;
	s.ConcatCopy(string1.GetData()->nDataLength, string1.m_pchData, 1, &ch);
	return s;
}

SAString operator+(SAChar ch, const SAString& string)
{
	SAString s;
	s.ConcatCopy(1, &ch, string.GetData()->nDataLength, string.m_pchData);
	return s;
}

#ifdef SA_UNICODE
SAString operator+(const SAString& string, char ch)
{
	return string + (SAChar)ch;
}

SAString operator+(char ch, const SAString& string)
{
	return (SAChar)ch + string;
}
#endif

/////////////////////////////////////////////////////////////////////////////
// SAString formatting

#define FORCE_ANSI      0x10000
#define FORCE_UNICODE   0x20000
#define FORCE_INT64     0x40000

/*! Formats the string as vsprintf does.

\remarks
Call this member function to write a formatted string and a variable list of arguments
to a SAString object in the same way that vsprintf formats data into a C-style character array.
This function formats and stores a series of characters and values in the SAString.
The string and arguments are converted and output according to the corresponding format
specification in lpszFormat.

\see Format
*/
void SAString::FormatV(const SAChar* lpszFormat, va_list argList)
{
	assert(lpszFormat);

	va_list argListSave;
#if defined(va_copy) && (!defined(__BORLANDC__) || (__BORLANDC__ < 0x740))
	va_copy(argListSave, argList);
#else
#	ifdef __va_copy
	__va_copy(argListSave, argList);
#	else
	memcpy(&argListSave, &argList, sizeof(va_list));
#	endif
#endif

	// make a guess at the maximum length of the resulting string
	size_t nMaxLen = 0l;
	for (const SAChar* lpsz = lpszFormat; *lpsz != '\0'; /*lpsz = */sa_csinc(lpsz))
	{
		// handle '%' character, but watch out for '%%'
		if (*lpsz != '%' || *(/*lpsz = */sa_csinc(lpsz)) == '%')
		{
			nMaxLen += sa_clen(lpsz);
			continue;
		}

		size_t nItemLen = 0l;

		// handle '%' character with format
		int nWidth = 0;
		for (; *lpsz != '\0'; /*lpsz = */sa_csinc(lpsz))
		{
			// check for valid flags
			if (*lpsz == '#')
				nMaxLen += 2;   // for '0x'
			else if (*lpsz == '*')
				nWidth = va_arg(argList, int);
			else if (*lpsz == '-' || *lpsz == '+' || *lpsz == '0' ||
				*lpsz == ' ')
				;
			else // hit non-flag character
				break;
		}
		// get width and skip it
		if (nWidth == 0)
		{
			// width indicated by
			nWidth = sa_tstoi(lpsz);
			for (; *lpsz != '\0' && sa_istdigit(*lpsz); /*lpsz = */sa_csinc(lpsz))
				;
		}
		assert(nWidth >= 0);

		int nPrecision = 0;
		if (*lpsz == _TSA('.'))
		{
			// skip past '.' separator (width.precision)
			/*lpsz = */sa_csinc(lpsz);

			// get precision and skip it
			if (*lpsz == '*')
			{
				nPrecision = va_arg(argList, int);
				/*lpsz = */sa_csinc(lpsz);
			}
			else
			{
				nPrecision = sa_tstoi(lpsz);
				for (; *lpsz != '\0' && sa_istdigit(*lpsz); /*lpsz = */sa_csinc(lpsz))
					;
			}
			assert(nPrecision >= 0);
		}

		// should be on type modifier or specifier
		int nModifier = 0;
		if (sa_tcsncmp(lpsz, _TSA("I64"), 3) == 0)
		{
			lpsz += 3;
			nModifier = FORCE_INT64;
		}
		else if (sa_tcsncmp(lpsz, _TSA("ll"), 2) == 0)
		{
			lpsz += 2;
			nModifier = FORCE_INT64;
		}
		else
		{
			switch (*lpsz)
			{
				// modifiers that affect size
			case 'h':
				nModifier = FORCE_ANSI;
				/*lpsz = */sa_csinc(lpsz);
				break;
			case 'l':
				nModifier = FORCE_UNICODE;
				/*lpsz = */sa_csinc(lpsz);
				break;

				// modifiers that do not affect size
			case 'F':
			case 'N':
			case 'L':
				/*lpsz = */sa_csinc(lpsz);
				break;
			}
		}

		// now should be on specifier
		switch (*lpsz | nModifier)
		{
			// single characters
		case 'c':
		case 'C':
			nItemLen = 2l;
			// int is OK
			// need a cast here since va_arg only
			// takes fully promoted types
			(void)va_arg(argList, int/*SAChar*/);
			break;
		case 'c' | FORCE_ANSI:
		case 'C' | FORCE_ANSI:
			nItemLen = 2l;
			// int is OK
			// need a cast here since va_arg only
			// takes fully promoted types
			(void)va_arg(argList, int/*char*/);
			break;
		case 'c' | FORCE_UNICODE:
		case 'C' | FORCE_UNICODE:
			nItemLen = 2l;
			// int is OK
			// need a cast here since va_arg only
			// takes fully promoted types
			(void)va_arg(argList, int/*wchar_t*/);
			break;

			// strings
		case 's':
		{
#ifdef SQLAPI_WINDOWS
			const SAChar* pstrNextArg = va_arg(argList, const SAChar*);
			if (pstrNextArg == NULL)
				nItemLen = 6l;  // "(null)"
			else
			{
				nItemLen = sa_tcslen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
#else
			const char* pstrNextArg = va_arg(argList, const char*);
			if (pstrNextArg == NULL)
				nItemLen = 6l; // "(null)"
			else
			{
				nItemLen = strlen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
#endif
		}
		break;

		case 'S':
		{
#if !defined(SA_UNICODE) || !defined(SQLAPI_WINDOWS)
			const wchar_t* pstrNextArg = va_arg(argList, const wchar_t*);
			if (pstrNextArg == NULL)
				nItemLen = 6l;  // "(null)"
			else
			{
				nItemLen = wcslen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
#else
			const char* pstrNextArg = va_arg(argList, const char*);
			if (pstrNextArg == NULL)
				nItemLen = 6l; // "(null)"
			else
			{
				nItemLen = strlen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
#endif
		}
		break;

		case 's' | FORCE_ANSI:
		case 'S' | FORCE_ANSI:
		{
			const char* pstrNextArg = va_arg(argList, const char*);
			if (pstrNextArg == NULL)
				nItemLen = 6l; // "(null)"
			else
			{
				nItemLen = strlen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
		}
		break;

		case 's' | FORCE_UNICODE:
		case 'S' | FORCE_UNICODE:
		{
			const wchar_t* pstrNextArg = va_arg(argList, const wchar_t*);
			if (pstrNextArg == NULL)
				nItemLen = 6l; // "(null)"
			else
			{
				nItemLen = wcslen(pstrNextArg);
				nItemLen = sa_max(1, nItemLen);
			}
		}
		break;
		}

		// adjust nItemLen for strings
		if (nItemLen != 0)
		{
			if (nPrecision != 0)
				nItemLen = sa_min(nItemLen, (size_t)nPrecision);
			nItemLen = sa_max(nItemLen, (size_t)nWidth);
		}
		else
		{
			switch (*lpsz)
			{
				// integers
			case 'd':
			case 'i':
			case 'u':
			case 'x':
			case 'X':
			case 'o':
				if (nModifier & FORCE_INT64)
					(void)va_arg(argList, sa_int64_t);
				else
					(void)va_arg(argList, int);
				nItemLen = 32l;
				nItemLen = sa_max(nItemLen, (size_t)(nWidth + nPrecision));
				break;

			case 'e':
			case 'g':
			case 'G':
				(void)va_arg(argList, double);
				nItemLen = 128l;
				nItemLen = sa_max(nItemLen, (size_t)(nWidth + nPrecision));
				break;

			case 'f':
			{
				double f;
				SAChar* pszTemp;

				// 312 == strlen("-1+(309 zeroes).")
				// 309 zeroes == max precision of a double
				// 6 == adjustment in case precision is not specified,
				//   which means that the precision defaults to 6
				size_t n = sa_max(nWidth, 312 + nPrecision + 6);
				pszTemp = (SAChar*)sa_malloc(n * sizeof(SAChar));
				f = va_arg(argList, double);
#if defined(__BORLANDC__) && (__BORLANDC__  <= 0x0520)
				sprintf(pszTemp, _TSA("%*.*f"), nWidth, nPrecision + 6, f);
#else
#ifdef __STDC_LIB_EXT1__
#if defined(SQLAPI_WINDOWS) && !defined(__BORLANDC__)
				sa_sntprintf_s(pszTemp, n - 1, n - 1, _TSA("%*.*f"), nWidth, nPrecision + 6, f);
#else
				sa_sntprintf_s(pszTemp, n - 1, _TSA("%*.*f"), nWidth, nPrecision + 6, f);
#endif
#else
				sa_sntprintf(pszTemp, n - 1, _TSA("%*.*f"), nWidth, nPrecision + 6, f);
#endif
#endif
				nItemLen = sa_tcslen(pszTemp);
				free(pszTemp);
			}
			break;

			case 'p':
				(void)va_arg(argList, void*);
				nItemLen = 32l;
				nItemLen = sa_max(nItemLen, (size_t)(nWidth + nPrecision));
				break;

				// no output
			case 'n':
				(void)va_arg(argList, int*);
				break;

			default:
				assert(false);  // unknown formatting option
			}
		}

		// adjust nMaxLen for output nItemLen
		nMaxLen += nItemLen;
	}

	// if the buffer is too small, or we have a width mis-match, just
	// allocate a new buffer (slow but sure)
	if (GetData()->nRefs > 1 || nMaxLen > GetData()->nAllocLength)
	{
		// we have to grow the buffer
		Release();
		AllocBuffer(nMaxLen);
	}

	int newLength =
#ifdef __STDC_LIB_EXT1__
		sa_vsntprintf_s(m_pchData, nMaxLen + 1, lpszFormat, argListSave);
#else
		sa_vsntprintf(m_pchData, nMaxLen + 1, lpszFormat, argListSave);
#endif

	assert(newLength >= 0 && (size_t)newLength <= nMaxLen);
	ReleaseBuffer(newLength);

	va_end(argListSave);
}

/*! Formats the string as sprintf does.

\remarks
Call this member function to write formatted data to a SAString in the same way that sprintf
formats data into a C - style character array.This function formats and stores a series of
characters and values in the SAString.Each optional argument(if any) is converted and output
according to the corresponding format specification in lpszFormat.

\see FormatV
*/
void SAString::Format(const SAChar* lpszFormat, ...)
{
	assert(lpszFormat);

	va_list argList;
	va_start(argList, lpszFormat);
	FormatV(lpszFormat, argList);
	va_end(argList);
}

/*static */
size_t SAString::SafeStrlen(const SAChar* lpsz)
{
	return (lpsz == NULL) ? 0l : sa_tcslen(lpsz);
}

/*! Return all characters starting at zero-based nFirst

\returns
SAString object that contains a copy of the specified range of characters.
Note that the returned SAString object may be empty.

\remarks
Extracts a substring of length nCount characters from this SAString object,
starting at position nFirst(zero - based).The function returns a copy of the extracted substring.
For multibyte character sets(default, SA_UNICODE is not defined), nCount refers to each 8 - bit character;
that is, a lead and trail byte in one multibyte character are counted as two characters.

\param nFirst
The zero-based index of the first character in this SAString object that is to be included in the extracted substring.
*/
SAString SAString::Mid(size_t nFirst) const
{
	return Mid(nFirst, GetData()->nDataLength - nFirst);
}

/*! Return nCount characters starting at zero-based nFirst

\param nFirst
The zero-based index of the first character in this SAString object that is to be included in the extracted substring.
\param nCount
The number of characters to extract from this SAString object.
If this parameter is not supplied, then the remainder of the string is extracted.
*/
SAString SAString::Mid(size_t nFirst, size_t nCount) const
{
	if (SIZE_MAX == nFirst)
		nFirst = 0;

	// optimize case of returning empty string
	if (nFirst > GetLength())
		return _saPchNil;

	// out-of-bounds requests return sensible things
	if (SIZE_MAX == nCount)
		nCount = 0l;

	if (nFirst + nCount > GetLength())
		nCount = GetLength() - nFirst;
	if (nFirst > GetLength())
		nCount = 0l;

	assert(nFirst + nCount <= GetData()->nDataLength);

	// optimize case of returning entire string
	if (nFirst == 0 && nFirst + nCount == GetData()->nDataLength)
		return *this;

	SAString dest(m_pchData + nFirst, nCount);
	return dest;
}

void SAString::MakeUpper()
{
	CopyBeforeWrite();
	sa_strupr(m_pchData);
}

void SAString::MakeLower()
{
	CopyBeforeWrite();
	sa_strlwr(m_pchData);
}

/*! Return nCount characters from end of string
\returns
SAString object that contains a copy of the specified range of characters.
Note that the returned SAString object may be empty.

\param nCount
The number of characters to extract from this SAString object.

\remarks
Extracts the last (that is, rightmost) nCount characters from this SAString object
and returns a copy of the extracted substring. If nCount exceeds the string length,
then the entire string is extracted.
For multibyte character sets (default, SA_UNICODE is not defined), nCount refers
to each 8-bit character; that is, a lead and trail byte in one multibyte character
are counted as two characters.
*/
SAString SAString::Right(size_t nCount) const
{
	if (nCount == SIZE_MAX)
		nCount = 0l;
	if (nCount >= GetData()->nDataLength)
		return *this;

	SAString dest(m_pchData + GetData()->nDataLength - nCount, nCount);
	return dest;
}

/*! Return first nCount characters in string.

\returns
SAString object containing a copy of the specified range of characters.
Note that the returned SAString object may be empty.

\param nCount
The number of characters to extract from this SAString object.

\remarks
Extracts the first (that is, leftmost) nCount characters from this SAString object and returns
a copy of the extracted substring. If nCount exceeds the string length, then the entire string is extracted.
For multibyte character sets (default, SA_UNICODE is not defined), nCount refers to each 8-bit character;
that is, a lead and trail byte in one multibyte character are counted as two characters.
*/
SAString SAString::Left(size_t nCount) const
{
	if (nCount == SIZE_MAX)
		nCount = 0l;
	if (nCount >= GetData()->nDataLength)
		return *this;

	SAString dest(m_pchData, nCount);
	return dest;
}

SAChar SAString::GetAt(size_t nPos) const
{
	if (nPos >= GetLength())
		return _TSA('\0');
	return ((const SAChar*)*this)[nPos];
}

//////////////////////////////////////////////////////////////////////////////
// Advanced manipulation

/*!
\returns
Returns the length of the changed string.

\param nIndex
The index of the first character to delete.

\param nCount
The number of characters to be removed.

\remarks
Call this member function to delete a character or characters from a string
starting with the character at nIndex.If nCount is longer than the string,
the remainder of the string will be removed.
*/
size_t SAString::Delete(size_t nIndex, size_t nCount /* = 1 */)
{
	if (nIndex == SIZE_MAX)
		nIndex = 0l;
	size_t nNewLength = GetData()->nDataLength;
	if (nCount > 0 && nIndex < nNewLength)
	{
		CopyBeforeWrite();
		size_t nBytesToCopy = nNewLength - (nIndex + nCount) + 1;

		memmove(m_pchData + nIndex,
			m_pchData + nIndex + nCount, nBytesToCopy * sizeof(SAChar));
		GetData()->nDataLength = nNewLength - nCount;
	}

	return nNewLength;
}

/*! Insert character at zero-based index; concatenates if index is past end of string

\returns
Returns the length of the changed string.

\remarks
Call this member function to insert a single character or a substring at the given index within the string.
The nIndex parameter identifies the first character that will be moved to make room for the character or substring.
If nIndex is zero, the insertion will occur before the entire string.If nIndex is higher than the length of the string,
the function will concatenate the present string and the new material provided by either ch or pstr.
*/
size_t SAString::Insert(
	size_t nIndex, //!< The index of the character before which the insertion will take place.
	SAChar ch //!< The character to be inserted.
)
{
	CopyBeforeWrite();

	if (nIndex == SIZE_MAX)
		nIndex = 0l;

	size_t nNewLength = GetData()->nDataLength;
	if (nIndex > nNewLength)
		nIndex = nNewLength;
	nNewLength++;

	if (GetData()->nAllocLength < nNewLength)
	{
		SAStringData* pOldData = GetData();
		const SAChar* pstr = m_pchData;
		AllocBuffer(nNewLength);
		memcpy(m_pchData, pstr, (pOldData->nDataLength + 1) * sizeof(SAChar));
		SAString::Release(pOldData);
	}

	// move existing bytes down
	memmove(m_pchData + nIndex + 1,
		m_pchData + nIndex, (nNewLength - nIndex) * sizeof(SAChar));
	m_pchData[nIndex] = ch;
	GetData()->nDataLength = nNewLength;

	return nNewLength;
}

//! Insert substring at zero-based index; concatenates if index is past end of string
size_t SAString::Insert(
	size_t nIndex, //!< The index of the character before which the insertion will take place.
	const SAChar* pstr //!< A pointer to the substring to be inserted.
)
{
	if (SIZE_MAX == nIndex)
		nIndex = 0l;

	size_t nInsertLength = SafeStrlen(pstr);
	size_t nNewLength = GetData()->nDataLength;
	if (nInsertLength > 0)
	{
		CopyBeforeWrite();
		if (nIndex > nNewLength)
			nIndex = nNewLength;
		nNewLength += nInsertLength;

		if (GetData()->nAllocLength < nNewLength)
		{
			SAStringData* pOldData = GetData();
			const SAChar* pstr2 = m_pchData;
			AllocBuffer(nNewLength);
			memcpy(m_pchData, pstr2, (pOldData->nDataLength + 1) * sizeof(SAChar));
			SAString::Release(pOldData);
		}

		// move existing bytes down
		memmove(m_pchData + nIndex + nInsertLength,
			m_pchData + nIndex,
			(nNewLength - nIndex - nInsertLength + 1) * sizeof(SAChar));
		memcpy(m_pchData + nIndex,
			pstr, nInsertLength * sizeof(SAChar));
		GetData()->nDataLength = nNewLength;
	}

	return nNewLength;
}

/*!
\returns
The number of replaced instances of the character. Zero if the string isn't changed.
Parameters

\param lpszOld
A pointer to a string containing the character to be replaced by lpszNew.

\param lpszNew
A pointer to a string containing the character replacing lpszOld.

\remarks
Call this member function to replace instances of the substring lpszOld with instances of the string lpszNew .
*/
size_t SAString::Replace(const SAChar* lpszOld, const SAChar* lpszNew)
{
	// can't have empty or NULL lpszOld

	size_t nSourceLen = SafeStrlen(lpszOld);
	if (nSourceLen == 0)
		return 0l;
	size_t nReplacementLen = SafeStrlen(lpszNew);

	// loop once to figure out the size of the result string
	size_t nCount = 0l;
	SAChar* lpszStart = m_pchData;
	SAChar* lpszEnd = m_pchData + GetData()->nDataLength;
	SAChar* lpszTarget, * lpszNewTarget;
	while (lpszStart < lpszEnd)
	{
		while ((lpszTarget = sa_tcsstr(lpszStart, lpszOld)) != NULL)
		{
			nCount++;
			lpszStart = lpszTarget + nSourceLen;
		}
		lpszStart += sa_tcslen(lpszStart) + 1;
	}

	// if any changes were made, make them
	if (nCount > 0)
	{
		CopyBeforeWrite();

		// if the buffer is too small, just
		//   allocate a new buffer (slow but sure)
		size_t nOldLength = GetData()->nDataLength;
		size_t nNewLength = nOldLength + (nReplacementLen - nSourceLen) * nCount;
		if (GetData()->nAllocLength < nNewLength || GetData()->nRefs > 1)
		{
			SAStringData* pOldData = GetData();
			const SAChar* pstr = m_pchData;
			AllocBuffer(nNewLength);
			memcpy(m_pchData, pstr, pOldData->nDataLength * sizeof(SAChar));
			SAString::Release(pOldData);
		}
		// else, we just do it in-place
		lpszStart = lpszNewTarget = m_pchData;
		if (nOldLength < nNewLength)
		{
			memmove(m_pchData + (nNewLength - nOldLength), m_pchData,
				nOldLength * sizeof(SAChar));
			lpszStart = m_pchData + (nNewLength - nOldLength);
		}
		lpszEnd = m_pchData + GetData()->nDataLength;
		lpszStart[nOldLength] = '\0';

		// loop again to actually do the work
		while (lpszStart < lpszEnd)
		{
			while ((lpszTarget = sa_tcsstr(lpszStart, lpszOld)) != NULL)
			{
				int nBalance = (int)(lpszTarget - lpszStart);
				if (lpszStart != lpszNewTarget)
					memmove(lpszNewTarget, lpszStart, nBalance * sizeof(SAChar));
				lpszNewTarget += nBalance;

				memcpy(lpszNewTarget, lpszNew, nReplacementLen * sizeof(SAChar));
				lpszNewTarget += nReplacementLen;
				lpszStart = lpszTarget + nSourceLen;
			}
			if (lpszStart < lpszEnd)
				memmove(lpszNewTarget, lpszStart, (lpszEnd - lpszStart) * sizeof(SAChar));
			lpszStart += sa_tcslen(lpszStart) + 1;
		}
		if (nOldLength > nNewLength)
			m_pchData[nNewLength] = '\0';
		assert(m_pchData[nNewLength] == '\0');
		GetData()->nDataLength = nNewLength;
	}

	return nCount;
}

void SAString::TrimRight(const SAChar* lpszTargetList /*!< A pointer to a string containing the target characters to be trimmed.*/)
{
	// find beginning of trailing matches
	// by starting at beginning (DBCS aware)

	CopyBeforeWrite();
	SAChar* lpsz = m_pchData;
	SAChar* lpszLast = NULL;

	while (*lpsz != '\0')
	{
		if (sa_tcschr(lpszTargetList, *lpsz) != NULL)
		{
			if (lpszLast == NULL)
				lpszLast = lpsz;
		}
		else
			lpszLast = NULL;
		++lpsz;
	}

	if (lpszLast != NULL)
	{
		// truncate at left-most matching character
		*lpszLast = '\0';
		GetData()->nDataLength = (int)(lpszLast - m_pchData);
	}
}

void SAString::TrimRight(SAChar chTarget /*!< The target characters to be trimmed.*/)
{
	// find beginning of trailing matches
	// by starting at beginning (DBCS aware)

	CopyBeforeWrite();
	SAChar* lpsz = m_pchData;
	SAChar* lpszLast = NULL;

	while (*lpsz != '\0')
	{
		if (*lpsz == chTarget)
		{
			if (lpszLast == NULL)
				lpszLast = lpsz;
		}
		else
			lpszLast = NULL;
		++lpsz;
	}

	if (lpszLast != NULL)
	{
		// truncate at left-most matching character
		*lpszLast = '\0';
		GetData()->nDataLength = (int)(lpszLast - m_pchData);
	}
}

/*!
\remarks
Call the version of this member function with no parameters to trim trailing whitespace
characters from the string. When used with no parameters, TrimRight removes trailing newline,
space, and tab characters from the string.
Use the versions of this function that accept parameters to remove a particular character
or a particular group of characters from the end of a string.
*/
void SAString::TrimRight()
{
	// find beginning of trailing spaces by starting at beginning (DBCS aware)

	CopyBeforeWrite();
	SAChar* lpsz = m_pchData;
	SAChar* lpszLast = NULL;

	while (*lpsz != '\0')
	{
		if (sa_istspace(*lpsz))
		{
			if (lpszLast == NULL)
				lpszLast = lpsz;
		}
		else
			lpszLast = NULL;
		++lpsz;
	}

	if (lpszLast != NULL)
	{
		// truncate at trailing space start
		*lpszLast = '\0';
		GetData()->nDataLength = (int)(lpszLast - m_pchData);
	}
}

void SAString::TrimLeft(const SAChar* lpszTargets /*!< A pointer to a string containing the target characters to be trimmed.*/)
{
	// if we're not trimming anything, we're not doing any work
	if (SafeStrlen(lpszTargets) == 0)
		return;

	CopyBeforeWrite();
	const SAChar* lpsz = m_pchData;

	while (*lpsz != '\0')
	{
		if (sa_tcschr(lpszTargets, *lpsz) == NULL)
			break;
		++lpsz;
	}

	if (lpsz != m_pchData)
	{
		// fix up data and length
		size_t nDataLength = GetData()->nDataLength - (lpsz - m_pchData);
		memmove(m_pchData, lpsz, (nDataLength + 1) * sizeof(SAChar));
		GetData()->nDataLength = nDataLength;
	}
}

void SAString::TrimLeft(SAChar chTarget /*!< The target characters to be trimmed.*/)
{
	// find first non-matching character

	CopyBeforeWrite();
	const SAChar* lpsz = m_pchData;

	while (chTarget == *lpsz)
		++lpsz;

	if (lpsz != m_pchData)
	{
		// fix up data and length
		size_t nDataLength = GetData()->nDataLength - (lpsz - m_pchData);
		memmove(m_pchData, lpsz, (nDataLength + 1) * sizeof(SAChar));
		GetData()->nDataLength = nDataLength;
	}
}

/*!
\remarks
Call the version of this member function with no parameters to trim leading whitespace
characters from the string. When used with no parameters, TrimLeft removes newline, space, and tab characters.
Use the versions of this function that accept parameters to remove a particular character
or a particular group of characters from the beginning of a string.
*/
void SAString::TrimLeft()
{
	// find first non-space character

	CopyBeforeWrite();
	const SAChar* lpsz = m_pchData;

	while (sa_istspace(*lpsz))
		++lpsz;

	if (lpsz != m_pchData)
	{
		// fix up data and length
		size_t nDataLength = GetData()->nDataLength - (lpsz - m_pchData);
		memmove(m_pchData, lpsz, (nDataLength + 1) * sizeof(SAChar));
		GetData()->nDataLength = nDataLength;
	}
}

/*!
\returns
Returns zero if the strings are identical, \< 0 if this SAString object is less than lpsz,
or \> 0 if this SAString object is greater than lpsz.

\param lpsz
The other string used for comparison.

\remarks
Compares this SAString object with another string. Function performs a case-sensitive
comparison of the strings, and is not affected by locale.

\see CompareNoCase Collate
*/
int SAString::Compare(const SAChar* lpsz) const
{
	assert(lpsz);
	return sa_tcscmp(m_pchData, lpsz);
}

/*!
\returns
Returns zero if the strings are identical (ignoring case), \< 0 if this SAString object is less than lpsz (ignoring case),
or \> 0 if this SAString object is greater than lpsz (ignoring case).

\param lpsz
The other string used for comparison.

\remarks
Compares this SAString object with another string. Function performs a case-insensitive
comparison of the strings, and is not affected by locale.
*/
int SAString::CompareNoCase(const SAChar* lpsz) const
{
	assert(lpsz);

	const SAChar* psThis = m_pchData;
	const SAChar* psOther = lpsz;

#if defined(SA_STRING_EXT) && ! defined(SQLAPI_SOLARIS) && ! defined(SQLAPI_OSX)
	return sa_tcsicmp(psThis, psOther);
#else
	// implement our own case-insensitive comparison
	// by converting to lower case before comparison
	while (*psThis && *psOther)
	{
		int iThis = sa_totlower(*psThis);
		int iOther = sa_totlower(*psOther);
		if (iThis == iOther)
		{
			++psThis;
			++psOther;
			continue;
		}

		if (iThis > iOther)
			return 1;
		return -1;
	}

	if (*psThis && !*psOther)
		return 1;
	if (!*psThis && *psOther)
		return -1;
	assert(!*psThis && !*psOther);
	return 0;
#endif
}

#ifndef UNDER_CE
/*!
\returns
Returns zero if the strings are identical, \< 0 if this SAString object is less than lpsz,
or \> 0 if this SAString object is greater than lpsz.

\param lpsz
The other string used for comparison.

\remarks
Compares this SAString object with another string. Function performs a case-sensitive
comparison of the strings according to the code page currently in use.
*/
int SAString::Collate(const SAChar* lpsz) const
{
	assert(lpsz);
	return sa_tcscoll(m_pchData, lpsz);
}
#endif

bool operator==(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) == 0;
}
bool operator==(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) == 0;
}
bool operator==(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) == 0;
}
bool operator!=(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) != 0;
}
bool operator!=(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) != 0;
}
bool operator!=(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) != 0;
}
bool operator<(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) < 0;
}
bool operator<(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) < 0;
}
bool operator<(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) > 0;
}
bool operator>(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) > 0;
}
bool operator>(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) > 0;
}
bool operator>(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) < 0;
}
bool operator<=(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) <= 0;
}
bool operator<=(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) <= 0;
}
bool operator<=(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) >= 0;
}
bool operator>=(const SAString& s1, const SAString& s2)
{
	return s1.Compare(s2) >= 0;
}
bool operator>=(const SAString& s1, const SAChar* s2)
{
	return s1.Compare(s2) >= 0;
}
bool operator>=(const SAChar* s1, const SAString& s2)
{
	return s2.Compare(s1) <= 0;
}

//////////////////////////////////////////////////////////////////////////////
// Finding
/*! Find character starting at left, SIZE_MAX if not found.

\returns
The zero-based index of the first character in this SAString object that matches the
requested substring or characters; SIZE_MAX if the substring or character is not found.

\param ch
A single character to search for.

\remarks
Searches this string for the first match of a substring. The function is overloaded to
accept both single characters (similar to the run-time function strchr) and strings (similar to strstr ).
*/
size_t SAString::Find(SAChar ch) const
{
	return Find(ch, 0);
}

/*! Find character starting at zero-based index and going right.
\param ch
A single character to search for.

\param nStart
The index of the character in the string to begin the search with, or 0 to start from the beginning.
The character at nStart is excluded from the search if nStart is not equal to 0.
*/
size_t SAString::Find(SAChar ch, size_t nStart) const
{
	size_t nLength = GetData()->nDataLength;
	if (nStart >= nLength)
		return SIZE_MAX;

	// find first single character
	const SAChar* lpsz = sa_tcschr(m_pchData + nStart, ch);

	// return -1 if not found and index otherwise
	return (lpsz == NULL) ? SIZE_MAX : (lpsz - m_pchData);
}

/*!
\returns
The zero-based index of the first character in this string that is also in lpszCharSet; SIZE_MAX if there is no match.

\param lpszCharSet
String containing characters for matching.

\remarks
Searches this string for the first character that matches any character contained in lpszCharSet .
*/
size_t SAString::FindOneOf(const SAChar* lpszCharSet) const
{
	assert(lpszCharSet);
	const SAChar* lpsz = sa_tcspbrk(m_pchData, lpszCharSet);
	return (lpsz == NULL) ? SIZE_MAX : (lpsz - m_pchData);
}

/*!
\returns
The index of the last character in this SAString object that matches the
requested character; SIZE_MAX if the character is not found.

\param ch
The character to search for.

\remarks
Searches this SAString object for the last match of a substring.
The function is similar to the run-time function strrchr.
*/
size_t SAString::ReverseFind(SAChar ch) const
{
	// find last single character
	const SAChar* lpsz = sa_tcsrchr(m_pchData, ch);

	// return -1 if not found, distance from beginning otherwise
	return (lpsz == NULL) ? SIZE_MAX : (lpsz - m_pchData);
}

/*! Finds first instance of substring.
\param lpszSub
A substring to search for.
*/
size_t SAString::Find(const SAChar* lpszSub) const
{
	return Find(lpszSub, 0);
}

/*! Finds first instance of substring starting at zero-based index.

\param nStart
The index of the character in the string to begin the search with, or 0 to start from the beginning.
The character at nStart is excluded from the search if nStart is not equal to 0.

\param lpszSub
A substring to search for.
*/
size_t SAString::Find(const SAChar* lpszSub, size_t nStart) const
{
	assert(lpszSub);

	size_t nLength = GetData()->nDataLength;
	if (nStart > nLength)
		return SIZE_MAX;

	// find first matching substring
	const SAChar* lpsz = sa_tcsstr(m_pchData + nStart, lpszSub);

	// return -1 for not found, distance from beginning otherwise
	return (lpsz == NULL) ? SIZE_MAX : (lpsz - m_pchData);
}

/*!
\returns
A count of the bytes in the binary data block represented by the SAString object.

\remarks
Call this member function to get a count of the bytes in this SAString object.\n
GetBinaryLength method was implemented specially for working with binary data.
This method always returns the length of SAString object data in bytes.
This method is specially usefull for Unicode build (SA_UNICODE is defined)
where character size is not equal to one byte. For non-Unicode build
(default, SA_UNICODE is not defined) GetBinaryLength behaves identically to GetLength.
*/
size_t SAString::GetBinaryLength() const
{
#ifdef SA_UNICODE
	size_t size = GetLength() * sizeof(SAChar);
	size_t diff = GetData()->nBinaryDataLengthDiff;
	if (0 != diff)
		size = size + diff - sizeof(SAChar);
	return size;

#else	// !SA_UNICODE

	// byte == character in non-Unicode build
	return GetLength();

#endif	// !SA_UNICODE
}

// Special buffer access routines to manipulate binary data

/*!
\return
A pointer to the binary data buffer.
\remarks
This useful casting operator provides an efficient method to access
the binary data contained in a SAString object. No bytes are copied;
only a pointer is returned. Be careful with this operator.
If you change a SAString object after you have obtained the bytes pointer,
you may cause a reallocation of memory that invalidates the pointer.
*/
SAString::operator const void* () const
{
	return (const void*)m_pchData;
}

/*!
\return
A pointer to the binary data buffer.
\remarks
Returns the ponter to the binary data contained in a SAString object.
No bytes are copied only a pointer is returned. Be careful - if you change
SAString object after you have obtained the bytes pointer, you may cause
a reallocation of memory that invalidates the pointer.
*/
const void* SAString::GetBinaryData() const
{
	return (const void*)m_pchData;
}

/*!
\param nMinBufLengthInBytes
The minimum size of the binary data buffer in bytes.
\return
A pointer to the binary data contained in the SAString object.
\remarks
GetBinaryBuffer method was implemented specially for working with binary data.
This method is specially usefull for Unicode build (SA_UNICODE is defined)
where character size is not equal to one byte. For non-Unicode build
(default, SA_UNICODE is not defined) GetBinaryBuffer behaves identically to GetBuffer,
except it casts the result to void*.\n
If you use the pointer returned by GetBinaryBuffer to change the string contents,
you must call ReleaseBinaryBuffer before using any other SAString member functions.\n
The buffer memory will be freed automatically when the SAString object is destroyed.
*/
void* SAString::GetBinaryBuffer(size_t nMinBufLengthInBytes)
{
#ifdef SA_UNICODE

	// convert bytes count to characters count (round up if necessary)
	size_t nMinBufLengthInChars = (nMinBufLengthInBytes / sizeof(SAChar)) + ((nMinBufLengthInBytes % sizeof(SAChar) ? 1 : 0));
	// if current LengthInBytes is not a multiply of sizeof(SAChar)
	// we have to save the difference
	// because GetBuffer may discard it
	size_t nSave = GetData()->nBinaryDataLengthDiff;
	void* pRet = GetBuffer(nMinBufLengthInChars);
	// then restore the difference
	GetData()->nBinaryDataLengthDiff = nSave;
	return pRet;

#else	// !SA_UNICODE

	// byte == character in non-Unicode build
	return GetBuffer(nMinBufLengthInBytes);

#endif	// !SA_UNICODE
}

/*!
\param nNewLengthInBytes
The new length of the binary data buffer represented by the SAString object in bytes.
\remarks
Use ReleaseBinaryBuffer to end use of a buffer allocated by GetBinaryBuffer.
Use nNewLength to specify its length. The address returned by GetBinaryBuffer is invalid
after the call to ReleaseBinaryBuffer or any other SAString operation.
*/
void SAString::ReleaseBinaryBuffer(size_t nNewLengthInBytes)
{
#ifdef SA_UNICODE

	size_t nBinaryDataLengthDiff = nNewLengthInBytes % sizeof(SAChar);
	// release at least so many characters that all binary data can be stored (round up if necessary)
	size_t nNewLengthInChars = nNewLengthInBytes / sizeof(SAChar) + (nBinaryDataLengthDiff ? 1 : 0);
	ReleaseBuffer(nNewLengthInChars);
	// if nNewLengthInBytes is not a multiply of sizeof(SAChar)
	// we have to save the difference
	GetData()->nBinaryDataLengthDiff = nBinaryDataLengthDiff;

#else	// !SA_UNICODE

	// byte == character in non-Unicode build
	ReleaseBuffer(nNewLengthInBytes);

#endif	// !SA_UNICODE
}

// Special conversion functions (multi byte <-> unicode).
#ifdef SA_UNICODE
static void ConvertToMultiByteChars(SAStringData* pData)
{
	SACriticalSectionScope csConvert(pData->pConverterMutex);

	if (pData->pConvertedData || pData == _saDataNil)	// already converted and cached or empty
		return;

	// calculate multi-byte length
	size_t mbLen = SAWideCharToMultiByte(
		NULL, pData->data(), pData->nDataLength);

	// alocate space for conversion
	pData->pConvertedData = (SAStringConvertedData*)
		new unsigned char[sizeof(SAStringConvertedData) + (mbLen + 1) * sizeof(char)];
	pData->pConvertedData->nDataLength = mbLen;
	pData->pConvertedData->data()[mbLen] = '\0';

	// now actually convert
	SAWideCharToMultiByte(pData->pConvertedData->data(), pData->data(), pData->nDataLength);
}

#ifdef SQLAPI_WINDOWS
static void ConvertToUTF8Chars(SAStringData* pData)
{
	SACriticalSectionScope csConvert(pData->pConverterMutex);

	if (pData->pUTF8Data || pData == _saDataNil)	// already converted and cached or empty
		return;

	// calculate multi-byte length, the source string should be small enough
	int mbLen = WideCharToMultiByte(CP_UTF8, 0, pData->data(),
		(int)pData->nDataLength, NULL, 0, NULL, NULL);

	// alocate space for conversion
	pData->pUTF8Data = (SAStringConvertedData*)
		new unsigned char[sizeof(SAStringConvertedData) + (mbLen + 1) * sizeof(char)];
	pData->pUTF8Data->nDataLength = mbLen;
	pData->pUTF8Data->data()[mbLen] = '\0';

	// now actually convert
	WideCharToMultiByte(CP_UTF8, 0, pData->data(), (int)pData->nDataLength,
		pData->pUTF8Data->data(), mbLen, NULL, NULL);
}
#else
static void ConvertToUTF8Chars(SAStringData* pData)
{
	SACriticalSectionScope csConvert(pData->pConverterMutex);

	if (pData->pUTF8Data || pData == _saDataNil)	// already converted and cached or empty
		return;

	// calculate multi-byte length, the source string should be small enough
	size_t mbLen = wchar_to_utf8(pData->data(), pData->nDataLength, NULL, 0, UTF8_IGNORE_ERROR);

	// alocate space for conversion
	pData->pUTF8Data = (SAStringConvertedData*)
		new unsigned char[sizeof(SAStringConvertedData) + (mbLen + 1) * sizeof(char)];
	pData->pUTF8Data->nDataLength = mbLen;
	pData->pUTF8Data->data()[mbLen] = '\0';

	// now actually convert
	wchar_to_utf8(pData->data(), pData->nDataLength, pData->pUTF8Data->data(), mbLen, UTF8_IGNORE_ERROR);
}
#endif

const char* SAString::GetUTF8Chars() const
{
	if (IsEmpty())
		return "";

	ConvertToUTF8Chars(GetData());
	return GetData()->pUTF8Data->data();
}

size_t SAString::GetUTF8CharsLength() const
{
	if (IsEmpty())
		return 0;

	ConvertToUTF8Chars(GetData());
	return GetData()->pUTF8Data->nDataLength;
}

void SAString::SetUTF8Chars(const char* szSrc, size_t nSrcLen/* = SIZE_MAX*/)
{
	if (NULL == szSrc)
	{
		Empty();
		return;
	}

	if (SIZE_MAX == nSrcLen)
		nSrcLen = strlen(szSrc);

	if (0 == nSrcLen)
	{
		Empty();
		return;
	}

	// calculate wide-char length
#ifdef SQLAPI_WINDOWS
	int wcLen = MultiByteToWideChar(CP_UTF8, 0, szSrc, (int)nSrcLen, NULL, 0);
#else
	size_t wcLen = utf8_to_wchar(szSrc, nSrcLen, NULL, 0, UTF8_IGNORE_ERROR);
#endif

	// allocate space for data
	AllocBeforeWrite(wcLen);
	// now actually convert
#ifdef SQLAPI_WINDOWS
	MultiByteToWideChar(CP_UTF8, 0, szSrc, (int)nSrcLen, m_pchData, wcLen);
#else
	utf8_to_wchar(szSrc, nSrcLen, m_pchData, wcLen, UTF8_IGNORE_ERROR);
#endif
	GetData()->nDataLength = wcLen;
	m_pchData[wcLen] = '\0';
	GetData()->nBinaryDataLengthDiff = 0;

#ifdef SA_STRING_EXT
	GetData()->pUTF8Data = (SAStringConvertedData*)
		new unsigned char[sizeof(SAStringConvertedData) + (nSrcLen + 1) * sizeof(char)];
	memcpy(GetData()->pUTF8Data->data(), szSrc, nSrcLen);
	GetData()->pUTF8Data->nDataLength = nSrcLen;
	GetData()->pUTF8Data->data()[nSrcLen] = '\0';
#endif
}
#else	// !SA_UNICODE

static void ConvertToWideChars(SAStringData* pData)
{
	SACriticalSectionScope csConvert(pData->pConverterMutex);

	if (pData->pConvertedData || pData == _saDataNil)	// already converted and cached or empty
		return;

	// alocate space for conversion
	pData->pConvertedData = (SAStringConvertedData*)
		new unsigned char[sizeof(SAStringConvertedData) + (pData->nDataLength + 1) * sizeof(wchar_t)];

	size_t wLen = SAMultiByteToWideChar(pData->pConvertedData->data(), pData->data(), pData->nDataLength);
	pData->pConvertedData->nDataLength = wLen;
	pData->pConvertedData->data()[wLen] = '\0';
}
#endif	// !SA_UNICODE

const void* SAString::GetUTF16Chars() const
{
	if (IsEmpty())
		return "\0";

#ifdef SQLAPI_WINDOWS
	return GetWideChars();
#else
	SAStringData* pData = GetData();
	SACriticalSectionScope csConvert(pData->pConverterMutex);

	if (!pData->pUTF16Data)	// already converted and cached
	{
		const wchar_t* srcData;
		size_t nSrcLen;
#ifdef SA_UNICODE
		srcData = pData->data();
		nSrcLen = pData->nDataLength;
#else
		srcData = GetWideChars();
		nSrcLen = GetWideCharsLength();
#endif
		// calculate length, the source string should be small enough
		const UTF32* src = (UTF32*)srcData;
		size_t newLen = utf32_to_utf16(&src, nSrcLen, NULL, 0, UTF16_IGNORE_ERROR);

		// allocate space for conversion
		pData->pUTF16Data = (SAStringUtf16Data*)
			new unsigned char[sizeof(SAStringUtf16Data) + (newLen + 1) * sizeof(UTF16)];
		pData->pUTF16Data->nDataLength = newLen;
		pData->pUTF16Data->data()[newLen] = '\0';

		// now actually convert
		src = (UTF32*)srcData;
		utf32_to_utf16(&src, nSrcLen, pData->pUTF16Data->data(), newLen, UTF16_IGNORE_ERROR);
	}

	return pData->pUTF16Data->data();
#endif
}

size_t SAString::GetUTF16CharsLength() const
{
	if (IsEmpty())
		return 0;

#ifdef SQLAPI_WINDOWS
	return GetLength();
#else
	GetUTF16Chars();
	return GetData()->pUTF16Data->nDataLength;
#endif
}

void SAString::SetUTF16Chars(const void* szSrc, size_t nSrcLen/* = SIZE_MAX*/)
{
	if (NULL == szSrc)
	{
		Empty();
		return;
	}

#ifdef SQLAPI_WINDOWS
	if (SIZE_MAX == nSrcLen)
		nSrcLen = wcslen((const wchar_t*)szSrc);

	if (0 == nSrcLen)
	{
		Empty();
		return;
	}

	*this = SAString((const wchar_t*)szSrc, nSrcLen);
#else
	if (SIZE_MAX == nSrcLen)
		nSrcLen = NULL == szSrc ? 0 : utf16_strlen((UTF16*)szSrc);

	if (0 == nSrcLen)
	{
		Empty();
		return;
	}

	const UTF16* in = (UTF16*)szSrc;
	// calculate wide-char length
	size_t wcLen = utf16_to_utf32(&in, nSrcLen, NULL, 0, UTF16_IGNORE_ERROR);

	UTF32* szDst;
#ifdef SA_UNICODE
	// allocate space for data
	AllocBeforeWrite(wcLen);
	szDst = (UTF32*)m_pchData;
#else
	szDst = new UTF32[wcLen + 1];
#endif

	// now actually convert
	in = (UTF16*)szSrc;
	utf16_to_utf32(&in, nSrcLen, szDst, wcLen, UTF16_IGNORE_ERROR);

#ifdef SA_UNICODE
	GetData()->nDataLength = wcLen;
	m_pchData[wcLen] = '\0';
	GetData()->nBinaryDataLengthDiff = 0;
#else
	* this = SAString((const wchar_t*)szDst, wcLen);
	delete[] szDst;
#endif

#ifdef SA_STRING_EXT
	GetData()->pUTF16Data = (SAStringUtf16Data*)
		new unsigned char[sizeof(SAStringUtf16Data) + (nSrcLen + 1) * sizeof(UTF16)];
	memcpy(GetData()->pUTF16Data->data(), szSrc, nSrcLen * sizeof(UTF16));
	GetData()->pUTF16Data->nDataLength = nSrcLen;
	GetData()->pUTF16Data->data()[nSrcLen] = '\0';
#endif
#endif
}

/*!
\return
A character pointer to const multibyte string.
\remarks
Special conversion function allows you to get a multibyte string both in  Unicode and non-Unicode builds.\n
In Unicode build (SA_UNICODE is defined) this method converts the SAString object to multibyte string on the fly.\n
In non-Unicode built (default, SA_UNICODE is not defined) this method acts like operator const SAChar*.
*/
const char* SAString::GetMultiByteChars() const
{
#ifdef SA_UNICODE
	if (IsEmpty())
		return "";

	ConvertToMultiByteChars(GetData());
	return GetData()->pConvertedData->data();
#else
	return m_pchData;
#endif
}

/*!
\return
A count of characters in the multibyte string.

\remarks
This special function allows you to get a number of multibyte characters
in the given string both in Unicode and non-Unicode builds.\n
In Unicode build (SA_UNICODE is defined) this method converts the SAString object
to multibyte string and returns the number of multibyte characters on the fly.\n
In non-Unicode built (default, SA_UNICODE is not defined) this method acts like GetLength.
*/
size_t SAString::GetMultiByteCharsLength() const
{
#ifdef SA_UNICODE
	if (IsEmpty())
		return 0;

	ConvertToMultiByteChars(GetData());
	return GetData()->pConvertedData->nDataLength;
#else
	return GetData()->nDataLength;
#endif
}

/*!
\return
A pointer to const Unicode string.

\remarks
Special conversion function allows you to get a Unicode string both in  Unicode and non-Unicode builds.\n
In Unicode built (SA_UNICODE is defined) this method acts like operator const SAChar*.\n
In non-Unicode build (default, SA_UNICODE is not defined) this method converts
the SAString object to Unicode string on the fly.
*/
const wchar_t* SAString::GetWideChars() const
{
#ifdef SA_UNICODE
	return m_pchData;
#else
	if (IsEmpty())
		return L"";

	ConvertToWideChars(GetData());
	return GetData()->pConvertedData->data();
#endif
}

/*!
\return
A string length in Unicode characters.

\remarks
This special function allows you to get a number of Unicode characters
in the given string both in Unicode and non-Unicode builds.\n
In Unicode built (SA_UNICODE is defined) this method acts like GetLength.\n
In non-Unicode build (default, SA_UNICODE is not defined) this method converts
the SAString object to Unicode string and returns the number of Unicode characters on the fly.
*/
size_t SAString::GetWideCharsLength() const
{
#ifdef SA_UNICODE
	return GetData()->nDataLength;
#else
	if (IsEmpty())
		return 0;

	ConvertToWideChars(GetData());
	return GetData()->pConvertedData->nDataLength;
#endif
}

void SAString::Wipe()
{
	SACriticalSectionScope csConvert(GetData()->pConverterMutex);

#ifdef SA_UNICODE
	if (GetData()->pUTF8Data)
		memset(GetData()->pUTF8Data->data(), 0, GetData()->pUTF8Data->nDataLength + 1);
#endif
#ifndef SQLAPI_WINDOWS
	if (GetData()->pUTF16Data)
		memset(GetData()->pUTF16Data->data(), 0, (GetData()->pUTF16Data->nDataLength + 1) * sizeof(UTF16));
#endif

	for (size_t i = 0; i < GetData()->nDataLength + 1; ++i)
		m_pchData[i] = _TSA('\0');

	// if a conversion has been made already, it is not valid any more
	if (GetData()->pConvertedData)
	{
		for (size_t i = 0; i < GetData()->pConvertedData->nDataLength + 1; ++i)
			GetData()->pConvertedData->data()[i] = 0;
	}
}

//////////////////////////////////////////////////////////////////////
// SABytes Class
//////////////////////////////////////////////////////////////////////
SABytes::SABytes(
	const SAString& sData) :
	SAString(sData)
{}

//////////////////////////////////////////////////////////////////////
// SALongOrLob Class
//////////////////////////////////////////////////////////////////////
SALongOrLob::SALongOrLob(
	const SAString& sData) :
	SAString(sData),
	m_fnWriter(NULL),
	m_nWriterPieceSize(0),
	m_pAddlData(NULL)
{}

SALongOrLob::SALongOrLob(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterPieceSize,
	void* pAddlData) :
	m_fnWriter(fnWriter),
	m_nWriterPieceSize(nWriterPieceSize),
	m_pAddlData(pAddlData)
{}

//////////////////////////////////////////////////////////////////////
// SALongBinary Class
//////////////////////////////////////////////////////////////////////
SALongBinary::SALongBinary(
	const SAString& sData) :
	SALongOrLob(sData)
{}

SALongBinary::SALongBinary(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterPieceSize,
	void* pAddlData) :
	SALongOrLob(fnWriter, nWriterPieceSize, pAddlData)
{}

//////////////////////////////////////////////////////////////////////
// SALongChar Class
//////////////////////////////////////////////////////////////////////
SALongChar::SALongChar(
	const SAString& sData) :
	SALongOrLob(sData)
{}

SALongChar::SALongChar(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterPieceSize,
	void* pAddlData) :
	SALongOrLob(fnWriter, nWriterPieceSize, pAddlData)
{}

//////////////////////////////////////////////////////////////////////
// SABlob Class
//////////////////////////////////////////////////////////////////////
SABLob::SABLob(
	const SAString& sData) :
	SALongOrLob(sData)
{}

SABLob::SABLob(
	saLongOrLobWriter_t fnWriter,
	size_t nWriterPieceSize,
	void* pAddlData) :
	SALongOrLob(fnWriter, nWriterPieceSize, pAddlData)
{}

//////////////////////////////////////////////////////////////////////
// SACLob Class
//////////////////////////////////////////////////////////////////////
SACLob::SACLob(
	const SAString& sData) :
	SALongOrLob(sData)
{}

SACLob::SACLob(
	saLongOrLobWriter_t fnWriter,
	unsigned int nWriterPieceSize,
	void* pAddlData) :
	SALongOrLob(fnWriter, nWriterPieceSize, pAddlData)
{}

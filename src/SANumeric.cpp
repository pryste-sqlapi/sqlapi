// SANumeric.cpp
//
#include "osdep.h"

//////////////////////////////////////////////////////////////////////
// SANumeric Class
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// SANumeric Helpers
//////////////////////////////////////////////////////////////////////
class CalcHelper
{
public:
	static const CalcHelper& GetInstance()
	{
		static CalcHelper singleton;
		return singleton;
	}

	unsigned short m_mod10[0xFFFF];
	unsigned short m_div10[0xFFFF];

private:
	CalcHelper()
	{
		for (unsigned int i = 0; i < sizeof(m_mod10) / sizeof(unsigned short); ++i)
		{
			m_mod10[i] = i % 10;
		}

		for (unsigned int i = 0; i < sizeof(m_div10) / sizeof(unsigned short); ++i)
		{
			m_div10[i] = i / 10;
		}
	}
};

// numeric support/conversions helpers
void LittleEndian10000BaseDivide256(
	unsigned int LittleEndianSize, // in shorts
	const unsigned short Devidend[],
	unsigned short Quotient[], unsigned short *pRemainder)
{
	unsigned long ln = 0l;
	for (unsigned int i = 0; i < LittleEndianSize; ++i)
	{
		ln *= 10000;
		ln += Devidend[LittleEndianSize - i - 1];

		assert((unsigned long)(ln >> 8) == (unsigned long)(unsigned short)(ln >> 8)); // no truncation here
		Quotient[LittleEndianSize - i - 1] = (unsigned short)(ln >> 8);
		ln = ln & 255L;
	}

	if (pRemainder)
		*pRemainder = (unsigned short)ln;
}

bool AllBytesAreZero(const void *pBytes, size_t nSize)
{
	unsigned char *p = (unsigned char *)pBytes;
	for (size_t i = 0l; i < nSize; ++i)
	{
		if (*p != 0)
			return false;
		++p;
	}

	return true;
}

static void LittleEndianDivide10(
	const unsigned char Devidend[],
	unsigned char Quotient[],
	unsigned char *pRemainder)
{
	const unsigned short *div10 = CalcHelper::GetInstance().m_div10;
	const unsigned short* mod10 = CalcHelper::GetInstance().m_mod10;

	unsigned short sh = 0;
	for (int i = 0; i < SA_NUMERIC_MANTISSA_SIZE; ++i)
	{
		sh <<= 8;
		sh = (unsigned short)(sh + Devidend[SA_NUMERIC_MANTISSA_SIZE - i - 1]);

		assert(div10[sh] == (unsigned char)(div10[sh]));	// no truncation here
		Quotient[SA_NUMERIC_MANTISSA_SIZE - i - 1] = (unsigned char)(div10[sh]);
		sh = mod10[sh];
	}

	if (pRemainder)
		*pRemainder = (unsigned char)sh;
}

static bool MantissaIsZero(const unsigned char Mantissa[])
{
	for (unsigned int i = 0; i < SA_NUMERIC_MANTISSA_SIZE; ++i)
		if (Mantissa[i])
			return false;

	return true;
}

//////////////////////////////////////////////////////////////////////
// Implementation
//////////////////////////////////////////////////////////////////////

void SANumeric::InitZero()
{
	precision = 1;
	scale = 0;
	sign = 1;

	memset(val, 0, sizeof(val));
}

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

SANumeric::SANumeric()
{
	InitZero();
}

// initializes from double
SANumeric::SANumeric(double dVal)
{
	InitZero();
	*this = dVal;
}

SANumeric::SANumeric(sa_int64_t iVal)
{
	InitZero();
	*this = iVal;
}

SANumeric::SANumeric(sa_uint64_t iVal)
{
	InitZero();
	*this = iVal;
}

bool SANumeric::setFromPlainString(const SAChar *sVal)
{
	InitZero();

	// set sign
	if (*sVal == _TSA('-'))
	{
		this->sign = 0;
		++sVal;
	}
	else
	{
		this->sign = 1;
		if (*sVal == _TSA('+'))
			++sVal;
	}

	// convert from string to little endian 10000-based number
	unsigned short Num10000[64];
	memset(Num10000, 0, sizeof(Num10000));
	unsigned int Num10000pos = 0;
	int i = (int)sa_tcslen(sVal);
	if (i > 255)
		i = 255;	// truncate number
	this->precision = (unsigned char)i;
	while (i > 0)
	{
		if (sVal[i - 1] == '.' || sVal[i - 1] == ',')
			this->scale = (unsigned char)(this->precision-- - i--);
		unsigned short i0 = (unsigned short)(i > 0 ? sVal[--i] - _TSA('0') : 0);
		if (i0 > 9)
			return false;
		if (i > 0 && (sVal[i - 1] == '.' || sVal[i - 1] == ','))
			this->scale = (unsigned char)(this->precision-- - i--);
		unsigned short i1 = (unsigned short)(i > 0 ? sVal[--i] - _TSA('0') : 0);
		if (i1 > 9)
			return false;
		if (i > 0 && (sVal[i - 1] == '.' || sVal[i - 1] == ','))
			this->scale = (unsigned char)(this->precision-- - i--);
		unsigned short i2 = (unsigned short)(i > 0 ? sVal[--i] - _TSA('0') : 0);
		if (i2 > 9)
			return false;
		if (i > 0 && (sVal[i - 1] == '.' || sVal[i - 1] == ','))
			this->scale = (unsigned char)(this->precision-- - i--);
		unsigned short i3 = (unsigned short)(i > 0 ? sVal[--i] - _TSA('0') : 0);
		if (i3 > 9)
			return false;

		if (Num10000pos < sizeof(Num10000) / sizeof(Num10000[0]))	// our precision is limited
			Num10000[Num10000pos] = (unsigned short)(i0 + 10 * i1 + 100 * i2 + 1000 * i3);
		++Num10000pos;
	}

	// convert mantissa
	unsigned short Zero[sizeof(Num10000) / sizeof(Num10000[0])];
	memset(Zero, 0, sizeof(Zero));

	int Num256pos = 0;
	while (memcmp(Num10000, Zero, sizeof(Num10000)) != 0)
	{
		unsigned short Reminder;
		LittleEndian10000BaseDivide256(
			(unsigned int)(sizeof(Num10000) / sizeof(Num10000[0])),
			Num10000,
			Num10000,
			&Reminder);

		if (Reminder != (unsigned char)Reminder)	// no truncation here
			return false;
		this->val[Num256pos++] = (unsigned char)Reminder;
		if (Num256pos == (int)(sizeof(this->val) / sizeof(this->val[0])))
			break;	// we have to truncate the number
	}

	return true;
}

bool SANumeric::setFromExpString(const SAString &sVal)
{
	size_t e = sVal.FindOneOf(_TSA("eEdD"));
	// check if there is a decimal point
	// it can be practically any symbol in general, so don't rely on '.' or ','
	size_t p = SIZE_MAX;
	struct lconv *plconv = localeconv();
	if (plconv && plconv->decimal_point)
	{
		SAChar chDecimalPoint = *plconv->decimal_point;
		p = sVal.Find(chDecimalPoint);
	}
	// just for insurance in case that localeconv haven't worked out as expected
	if (p == SIZE_MAX)
		p = sVal.Find(_TSA('.'));
	if (p == SIZE_MAX)
		p = sVal.Find(_TSA(','));
	if (p == SIZE_MAX)
		p = e;
	if (p > e)
		return false;

	SAString sSign;
	SAString sInt;
	if (sVal.Left(1).GetAt(0) == _TSA('-') || sVal.Left(1).GetAt(0) == _TSA('+'))
	{
		sSign = sVal.Left(1);
		sInt = sVal.Mid(1, p - 1);
	}
	else
		sInt = sVal.Left(p);

	SAString sDec = sVal.Mid(p + 1, e - p - 1);
	sDec.TrimRight(_TSA('0'));
	SAString sExp = sVal.Mid(e + 1);
	int nExp10 = sa_tstoi(sExp);

	SAString sResult = sInt + sDec;

	size_t Precision = sResult.GetLength();

	int nPoint = (int)sInt.GetLength() + nExp10;	// decimal point position in sResult
	if (nPoint >= 0)
	{
		if ((size_t)nPoint < Precision)
			sResult.Insert(nPoint, _TSA('.'));
		else
			sResult += SAString(_TSA('0'), (size_t)nPoint - Precision);
	}
	else
		sResult = _TSA('.') + SAString(_TSA('0'), -nPoint) + sResult;

	return setFromPlainString(sSign + sResult);
}

SANumeric &SANumeric::operator=(double dVal)
{
	InitZero();

	SAString s;
	s.Format(_TSA("%.*e"), 14, dVal);

	// do nothing with #INF and #NaN results
	s.MakeUpper();
	if (s.Find(_TSA("INF")) != SIZE_MAX || s.Find(_TSA("NAN")) != SIZE_MAX)
		return *this;

	setFromExpString(s);

	return *this;
}

SANumeric &SANumeric::operator=(sa_int64_t iVal)
{
	InitZero();

#if defined(SQLAPI_WINDOWS)
	SAString s;
	s.Format(_TSA("%I64d"), iVal);
#else
	char szBuf[24];
	snprintf(szBuf, sizeof(szBuf), "%lld", (long long int)iVal);
	SAString s(szBuf);
#endif

	setFromPlainString(s);

	return *this;
}

SANumeric &SANumeric::operator=(sa_uint64_t iVal)
{
	InitZero();

#if defined(SQLAPI_WINDOWS)
	SAString s;
	s.Format(_TSA("%I64u"), iVal);
#else
	char szBuf[24];
	snprintf(szBuf, sizeof(szBuf), "%llu", (long long unsigned int)iVal);
	SAString s(szBuf);
#endif

	setFromPlainString(s);

	return *this;
}

// initialize from string
SANumeric &SANumeric::operator=(const SAChar *sVal)
{
	if (!sVal || !*sVal)
		throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_NUMERIC_ERROR, (const SAChar*)sVal);

	bool bResult = true;
	SAString sValue(sVal);
	sValue.TrimLeft();
	sValue.TrimRight();

	if (sa_tcschr(sVal, _TSA('e')) || sa_tcschr(sVal, _TSA('E')))
		bResult = setFromExpString(sVal);
	else
		bResult = setFromPlainString(sVal);

	if (!bResult)
	{
		InitZero();
		throw SAException(SA_Library_Error, SA_Library_Error_WrongConversion, -1, IDS_CONVERTION_FROM_STRING_TO_NUMERIC_ERROR, (const SAChar*)sVal);
	}

	return *this;
}

//////////////////////////////////////////////////////////////////////
// Operators
//////////////////////////////////////////////////////////////////////

SANumeric::operator double() const
{
	// VARIANT I, wrong? precision problem
	/*
	double n = 0.0;
	double e = 1.0;
	for(unsigned int iVal = 0; iVal < sizeof(val); ++iVal)
	{
	n += this->val[iVal] * e;
	e *= 256.0;
	}

	for(unsigned char iScale = 0; iScale < this->scale; iScale++)
	n /= 10.0;

	if(this->sign == 0)	// for negative numbers
	n = -n;

	return n;
	*/

	// VARIANT II, wrong becasue of possible ulDivisor oveflow
	/*
	double n = 0.0;
	double e = 1.0;
	for(unsigned int iVal = 0; iVal < sizeof(val); ++iVal)
	{
	n += this->val[iVal] * e;
	e *= 256.0;
	}

	// MSVS 6:
	//   error C2520: conversion from unsigned __int64 to double not implemented
	// sa_uint64_t ulDivisor = 1;
	sa_int64_t ulDivisor = 1;
	for(unsigned char iScale = 0; iScale < this->scale; iScale++)
	ulDivisor *= 10;
	n /= ulDivisor;

	if(this->sign == 0)	// for negative numbers
	n = -n;

	return n;
	*/

	// VARIANT III - wrong, depends on locale
	/*
	SAString s = *this;
	return sa_strtod(s, NULL);
	*/

	// VARIANT IV
	SAString s = *this;
	char cDecimal = *(localeconv()->decimal_point);
	if (cDecimal != '.')
		s.Replace(_TSA("."), SAString(cDecimal, 1));
	return sa_tcstod((const SAChar*)s, NULL);
}

SANumeric::operator sa_int64_t() const
{
	sa_int64_t iVal;
	SAString s = this->operator SAString();

	iVal = sa_atoi64((const char *)s.GetMultiByteChars());

	return iVal;
}

SANumeric::operator sa_uint64_t() const
{
	sa_uint64_t iVal;
	SAString s = this->operator SAString();;
	char *x;

	iVal = (sa_uint64_t)sa_strtoull((const char *)s.GetMultiByteChars(), &x, 10);

	return iVal;
}

SANumeric::operator SAString() const
{
	unsigned char Devidend[SA_NUMERIC_MANTISSA_SIZE];
	memcpy(Devidend, val, SA_NUMERIC_MANTISSA_SIZE);

	SAString s;
	if (MantissaIsZero(Devidend))
		s = _TSA("0");
	else
	{
		unsigned char iScale = this->scale;
		while (!MantissaIsZero(Devidend))
		{
			unsigned char Reminder;
			LittleEndianDivide10(Devidend, Devidend, &Reminder);

			s = SAChar(Reminder + '0') + s;
			if (iScale && iScale-- == 1)
				s = SAChar('.') + s;
		}
		while (iScale > 0)
		{
			s = SAChar('0') + s;
			if (iScale-- == 1)
				s = SAChar('.') + s;
		}
		if (((const SAChar*)s)[0] == SAChar('.'))
			s = SAChar('0') + s;
		if (this->sign == 0)	// for negative numbers
			s = _TSA("-") + s;
	}

	return s;
}

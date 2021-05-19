// SADateTime.cpp
//
#include "osdep.h"

const unsigned int NoFraction = 0u;

//////////////////////////////////////////////////////////////////////
// SADateTime Class
//////////////////////////////////////////////////////////////////////

/*! \class SADateTime
*
* SADateTime is a subsidiary class. It is intended to replace and extend
* the functionality normally provided by the C run-time library date/time package.
* The SADateTime class supplies member functions and operators for simplified
* date/time handling. The class also provides constructors and operators for
* constructing, and assigning SADateTime objects and standard C++ date/time data types.
*
* To create date/time value use one of SADateTime constructors:
*    - SADateTime( ); default constructor, creates empty date/time value.
*    - SADateTime( const SADateTime & ); copy constructor, used to create
*		new date/time value from existing SADateTime object.
*    - SADateTime( const struct tm & ); creates date/time value from standard
*		C date/time structure.
*    - SADateTime(double); creates date/time from floating-point value
*		(DATE data type in Windows), measuring days from midnight, 30 December 1899.
*		So, midnight, 31 December 1899 is represented by 1.0. Similarly, 6 AM,
*		1 January 1900 is represented by 2.25, and midnight, 29 December 1899 is  1.0.
*		However, 6 AM, 29 December 1899 is  1.25.
*    - SADateTime( int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec );
*		use this constructor to create new date/time value by specifying different
*		date/time components.
*
* \remarks
* SADateTime object encapsulates the struct tm data type used in ANSI C also adding
* fraction of a second functionality.
*
*/

/*static */
int SADateTime::m_saMonthDays[13] =
{ 0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365 };

/*static */
bool SADateTime::DateFromTm(unsigned short wYear, unsigned short wMonth, unsigned short wDay,
	unsigned short wHour, unsigned short wMinute, unsigned short wSecond,
	unsigned int nNanoSecond, bool hasDate,
	double& dtDest)
{
	// Validate the time part
	if (wHour > 23 || wMinute > 59 || wSecond > 59)
	{
		return false;
	}

	// Cache the date in days and time in fractional days
	long nDate = 0l;
	double dblTime;

	if (hasDate)
	{
		wYear += (unsigned short)1900;
		// Validate year and month (ignore day of week and milliseconds)
		if (wYear > 9999 || wMonth < 1 || wMonth > 12)
			return false;

		//  Check for leap year and set the number of days in the month
		bool bLeapYear = ((wYear & 3) == 0) &&
			((wYear % 100) != 0 || (wYear % 400) == 0);

		int nDaysInMonth =
			m_saMonthDays[wMonth] - m_saMonthDays[wMonth - 1] +
			((bLeapYear && wDay == 29 && wMonth == 2) ? 1 : 0);

		// Finish validating the date
		if (wDay < 1 || wDay > nDaysInMonth ||
			wHour > 23 || wMinute > 59 ||
			wSecond > 59)
		{
			return false;
		}

		// It is a valid date; make Jan 1, 1AD be 1
		nDate = wYear * 365L + wYear / 4 - wYear / 100 + wYear / 400 +
			m_saMonthDays[wMonth - 1] + wDay;

		// If leap year and it's before March, subtract 1:
		if (wMonth <= 2 && bLeapYear)
			--nDate;

		// Offset so that 12/30/1899 is 0
		nDate -= 693959L;
	}

	dblTime = (((long)wHour * 3600L) +  // hrs in seconds
		((long)wMinute * 60L) +  // mins in seconds
		((long)wSecond)) / 86400.;
	// add nanoseconds
	double dNanoSec = ((double)(nNanoSecond)) / (24.0 * 60.0 * 60.0 * 1e9);
	dblTime += dNanoSec;

	dtDest = (double)nDate + ((nDate >= 0) ? dblTime : -dblTime);

	return true;
}

/*static */
bool SADateTime::TmFromDate(
	double dtSrc,
	struct tm& tmDest, unsigned int& nNanoSecond)
{
	if (sa_isnan(dtSrc))
		return false;

	long MIN_DATE = (-657434L);  // about year 100
	long MAX_DATE = 2958465L;    // about year 9999

	// The legal range does not actually span year 0 to 9999.
	// about year 100 to about 9999
	if (dtSrc > MAX_DATE || dtSrc < MIN_DATE)
		return false;

	long nDaysAbsolute;     // Number of days since 1/1/0
	long nSecsInDay;        // Time in seconds since midnight
	long nMinutesInDay;     // Minutes in day

	long n400Years;         // Number of 400 year increments since 1/1/0
	long n400Century;       // Century within 400 year block (0,1,2 or 3)
	long n4Years;           // Number of 4 year increments since 1/1/0
	long n4Day;             // Day within 4 year block
	//  (0 is 1/1/yr1, 1460 is 12/31/yr4)
	long n4Yr;              // Year within 4 year block (0,1,2 or 3)
	bool bLeap4 = true;     // TRUE if 4 year block includes leap year

	double dblDate = dtSrc; // tempory serial date

	// Add days from 1/1/0 to 12/30/1899
	nDaysAbsolute = (long)dblDate + 693959L;

	dblDate = fabs(dblDate);
	double dblTime = dblDate - floor(dblDate);
	nSecsInDay = (long)(dblTime * 86400.0);

	double dNanoSecs = dblTime - double(nSecsInDay) / 86400.0;
	assert(dNanoSecs >= 0);
	dNanoSecs *= 86400.0 * 1e6;
	assert(dNanoSecs < 1e6);
	nNanoSecond = (unsigned int)dNanoSecs;
	if ((dNanoSecs - nNanoSecond) > 0.5)
	{
		++nNanoSecond;
		if (nNanoSecond == 1000000)
		{
			nNanoSecond = 0;
			++nSecsInDay;
			if (nSecsInDay == 86400)
			{
				nSecsInDay = 0;
				++nDaysAbsolute;
			}
		}
	}
	nNanoSecond *= 1000;
	assert(nNanoSecond <= 999999999);

	// Calculate the day of week (sun=1, mon=2...)
	//   -1 because 1/1/0 is Sat.  +1 because we want 1-based
	tmDest.tm_wday = (int)((nDaysAbsolute - 1) % 7L) + 1;

	// Leap years every 4 yrs except centuries not multiples of 400.
	n400Years = (long)(nDaysAbsolute / 146097L);

	// Set nDaysAbsolute to day within 400-year block
	nDaysAbsolute %= 146097L;

	// -1 because first century has extra day
	n400Century = (long)((nDaysAbsolute - 1) / 36524L);

	// Non-leap century
	if (n400Century != 0)
	{
		// Set nDaysAbsolute to day within century
		nDaysAbsolute = (nDaysAbsolute - 1) % 36524L;

		// +1 because 1st 4 year increment has 1460 days
		n4Years = (long)((nDaysAbsolute + 1) / 1461L);

		if (n4Years != 0)
			n4Day = (long)((nDaysAbsolute + 1) % 1461L);
		else
		{
			bLeap4 = false;
			n4Day = (long)nDaysAbsolute;
		}
	}
	else
	{
		// Leap century - not special case!
		n4Years = (long)(nDaysAbsolute / 1461L);
		n4Day = (long)(nDaysAbsolute % 1461L);
	}

	if (bLeap4)
	{
		// -1 because first year has 366 days
		n4Yr = (n4Day - 1) / 365;

		if (n4Yr != 0)
			n4Day = (n4Day - 1) % 365;
	}
	else
	{
		n4Yr = n4Day / 365;
		n4Day %= 365;
	}

	// n4Day is now 0-based day of year.
	// Save 1-based day of year, year number
	tmDest.tm_yday = (int)n4Day + 1;
	tmDest.tm_year = (int)
		(n400Years * 400 + n400Century * 100 + n4Years * 4 + n4Yr);

	// Handle leap year: before, on, and after Feb. 29.
	if (n4Yr == 0 && bLeap4)
	{
		// Leap Year
		if (n4Day == 59)
		{
			/* Feb. 29 */
			tmDest.tm_mon = 2;
			tmDest.tm_mday = 29;

			goto DoTime;
		}

		// Pretend it's not a leap year for month/day comp.
		if (n4Day >= 60)
			--n4Day;
	}

	// Make n4DaY a 1-based day of non-leap year and compute
	// month/day for everything but Feb. 29.
	++n4Day;

	// Month number always >= n/32, so save some loop time */
	for (tmDest.tm_mon = (int)(n4Day >> 5) + 1;
		n4Day > m_saMonthDays[tmDest.tm_mon]; tmDest.tm_mon++)
		// hide warning
		;

	tmDest.tm_mday = (int)(n4Day - m_saMonthDays[tmDest.tm_mon - 1]);

DoTime:
	if (nSecsInDay == 0)
		tmDest.tm_hour = tmDest.tm_min = tmDest.tm_sec = 0;
	else
	{
		tmDest.tm_sec = (int)(nSecsInDay % 60L);
		nMinutesInDay = nSecsInDay / 60L;
		tmDest.tm_min = (int)nMinutesInDay % 60;
		tmDest.tm_hour = (int)nMinutesInDay / 60;
	}

	tmDest.tm_isdst = -1;
	tmDest.tm_year -= 1900;  // year is based on 1900
	tmDest.tm_mon -= 1;      // month of year is 0-based
	tmDest.tm_wday -= 1;     // day of week is 0-based
	tmDest.tm_yday -= 1;     // day of year is 0-based
	return true;
}

void SADateTime::Init_Tm()
{
	memset(&m_tm, 0, sizeof(m_tm));
	m_tm.tm_isdst = -1;
	m_nFraction = 0;

	m_parts.hasDate = m_parts.hasTime = true;
}

SADateTime::SADateTime()
{
	Init_Tm();

	/*
	2009-02-19: it's helpless but takes time
	if(!TmFromDate(0.0, m_tm, m_nFraction))
	{
	assert(false);
	Init_Tm();
	}
	*/
}

SADateTime::SADateTime(const SADateTime& other/*!<A reference to the existing SADateTime object.*/)
{
	*this = other;
}

SADateTime::SADateTime(const struct tm& tmValue/*!< A struct tm object represents date/time value in standard C structure.*/)
{
	m_tm = tmValue;
	m_tm.tm_isdst = -1;
	m_nFraction = 0;

	m_parts.hasDate = m_parts.hasTime = true;
}

#ifndef UNDER_CE
SADateTime::SADateTime(const struct timeb& tmbValue/*!< A struct timeb object represents date/time value in standard C structure used by ftime routine.*/)
{
#if defined(_REENTRANT) && !defined(SQLAPI_WINDOWS)
	localtime_r(&tmbValue.time, &m_tm);	// Convert to local time
#else
#ifdef __STDC_LIB_EXT1__
#ifdef _MSC_VER
	localtime_s(&m_tm, (const time_t*)&tmbValue.time);	// Convert to local time
#else
	localtime_s((const time_t*)&tmbValue.time, &m_tm);	// Convert to local time
#endif
#else
	m_tm = *localtime((const time_t*)&tmbValue.time);	// Convert to local time
#endif
#endif

	m_tm.tm_isdst = -1;
	m_nFraction = tmbValue.millitm * 1000000;

	m_parts.hasDate = m_parts.hasTime = true;
}

SADateTime::SADateTime(const struct timeval& tmvValue/*!< A struct timeval object represents date/time value in standard C structure used by gettimeofday routine.*/)
{
#if defined(_REENTRANT) && !defined(SQLAPI_WINDOWS)
	localtime_r(&tmvValue.tv_sec, &m_tm);	// Convert to local time
#else
	time_t lt = tmvValue.tv_sec;
#ifdef __STDC_LIB_EXT1__
#ifdef _MSC_VER
	localtime_s(&m_tm, (const time_t*)&lt);	// Convert to local time
#else
	localtime_s((const time_t*)&lt, &m_tm);	// Convert to local time
#endif
#else
	m_tm = *localtime((const time_t*)&lt);	// Convert to local time
#endif
#endif

	m_tm.tm_isdst = -1;
	m_nFraction = (unsigned int)tmvValue.tv_usec * 1000;

	m_parts.hasDate = m_parts.hasTime = true;
}
#endif

#ifdef SQLAPI_WINDOWS
SADateTime::SADateTime(SYSTEMTIME& st)
{
	*this = SADateTime(st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
	m_nFraction = st.wMilliseconds * 1000000;

	m_parts.hasDate = m_parts.hasTime = true;
}
#endif

SADateTime::operator struct tm& ()
{
	return m_tm;
}

SADateTime::operator struct tm() const
{
	return m_tm;
}

bool SADateTime::hasDate() const
{
	return m_parts.hasDate;
}

bool SADateTime::hasTime() const
{
	return m_parts.hasTime;
}

/*!
Days are represented by whole number increments starting with 30 December 1899, midnight as time zero.
Hour values are expressed as the absolute value of the fractional part of the number.
*/
SADateTime::SADateTime(double dt/*!< Floating-point value, measuring days from midnight, 30 December 1899.*/)
{
	if (!TmFromDate(dt, m_tm, m_nFraction))
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
		throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
		Init_Tm();
#endif

	m_parts.hasDate = m_parts.hasTime = true;
}

/*!
\return
Double value which is calculated from this SADateTime object.

\remarks
Use these operators to get current date/time value using standard double representation.
Days are represented by whole number increments starting with 30 December 1899, midnight as time zero.
Hour values are expressed as the absolute value of the fractional part of the number.
<table>
<tr><th>Date and time             <th> Representation
<tr><td>30 December 1899, midnight<td> 0.00
<tr><td>1 January 1900, midnight  <td> 2.00
<tr><td>4 January 1900, midnight  <td> 5.00
<tr><td>4 January 1900, 6 A.M.    <td> 5.25
<tr><td>4 January 1900, noon      <td> 5.50
<tr><td>4 January 1900, 9 P.M.    <td> 5.875
</table>
Windows platform: date/time format in a double is exactly the same as used by DATE data type.
*/
SADateTime::operator double() const
{
	double dt;
	if (!DateFromTm(
		(unsigned short)m_tm.tm_year, (unsigned short)(m_tm.tm_mon + 1), (unsigned short)m_tm.tm_mday,
		(unsigned short)m_tm.tm_hour, (unsigned short)m_tm.tm_min, (unsigned short)m_tm.tm_sec,
		m_nFraction, hasDate(), dt))
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
		throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
		dt = 0.0;
#endif

	return dt;
}

SADateTime::SADateTime(const SAChar* szValue/*!< date/time string (ISO format or decimal number)*/)
{
	Init_Tm();

	ParseString(szValue);
}

static void ParseFraction(SADateTime& dt, const SAChar* szValue)
{
	const SAChar* ss = sa_tcschr(szValue, _TSA('.'));
	if (NULL != ss)
	{
		SAString s;
		while (++ss && *ss && sa_istdigit(*ss))
			s += *ss;
		if (!s.IsEmpty())
		{
			if (s.GetLength() > 9)
				s = s.Left(9);
			while (s.GetLength() < 9)
				s += _TSA('0');
			dt.Fraction() = sa_tstoi((const SAChar*)s);
		}

		while (ss && *ss && sa_istspace(*ss))
			++ss;
		if (ss)
			dt.Timezone() = ss;
	}
}

bool SADateTime::ParseString(const SAChar* szValue)
{
	SAString sNow = SAString(_TSA("now"));
	if (0 == sNow.CompareNoCase(szValue))
		*this = SADateTime::currentDateTimeWithFraction();
	else
	{
		SAChar* endPt = NULL;
		double dVal = sa_tcstod(szValue, &endPt);
		if (dVal != 0 && *endPt == '\0')
			*this = dVal - 2415018.5;
		else
		{
			int year = 0, month = 0, day = 0, hour = 0, minute = 0, sec = 0, n =
				sa_stscanf(szValue, _TSA("%d-%d-%d%*c%d:%d:%d"),
					&year, &month, &day, &hour, &minute, &sec);
			if (n < 3) // time only?
			{
				n = sa_stscanf(szValue, _TSA("%d:%d:%d"), &hour, &minute, &sec);
				if (n >= 2)
				{
					*this = SADateTime(hour, minute, sec, NoFraction);
					ParseFraction(*this, szValue);
				}
				else
					return false;
			}
			else if (n == 3) // date only?
			{
				*this = SADateTime(year, month, day);
			}
			else if (n > 3)
			{
				*this = SADateTime(year, month, day, hour, minute, sec);
				ParseFraction(*this, szValue);
			}
			else
				return false;
		}
	}

	return true;
}

SADateTime::operator SAString() const
{
	SAString s;

	if (m_parts.hasTime && m_nFraction > NoFraction)
	{
		if (m_parts.hasDate)
			s.Format(_TSA("%04u-%02u-%02uT%02u:%02u:%02u.%09u"),
				GetYear(),
				GetMonth(),
				GetDay(),
				GetHour(),
				GetMinute(),
				GetSecond(),
				m_nFraction);
		else
			s.Format(_TSA("%02u:%02u:%02u.%09u"),
				GetHour(),
				GetMinute(),
				GetSecond(),
				m_nFraction);
		s.TrimRight(_TSA('0'));
	}
	else
	{
		if (m_parts.hasDate && m_parts.hasTime)
			s.Format(_TSA("%04u-%02u-%02uT%02u:%02u:%02u"),
				GetYear(),
				GetMonth(),
				GetDay(),
				GetHour(),
				GetMinute(),
				GetSecond());
		else if (m_parts.hasDate)
			s.Format(_TSA("%04u-%02u-%02u"),
				GetYear(),
				GetMonth(),
				GetDay());
		else if (m_parts.hasTime)
			s.Format(_TSA("%02u:%02u:%02u"),
				GetHour(),
				GetMinute(),
				GetSecond());
	}

	if (m_parts.hasTime && !m_timezone.IsEmpty())
	{
		SAChar sign = m_timezone.GetAt(0);
		if (!(sign == _TSA('+') || sign == _TSA('-')))
			s += _TSA(' ');
		s += m_timezone;
	}

	return s;
}

void SADateTime::Init(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, unsigned int nFraction, const SAChar* timezone)
{
	m_tm.tm_year = nYear - 1900;
	m_tm.tm_mon = nMonth - 1;
	m_tm.tm_mday = nDay;
	m_tm.tm_hour = nHour;
	m_tm.tm_min = nMin;
	m_tm.tm_sec = nSec;
	m_tm.tm_wday = 0;
	m_tm.tm_yday = 0;

	// complete structure
	m_tm.tm_isdst = -1;
	m_nFraction = nFraction;
	m_timezone = timezone;

	// Validate time
	if ((nHour > 23 || nMin > 59 || nSec > 59) && m_parts.hasTime)
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
		throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
		return;
#endif

	if (m_parts.hasDate)
	{
		// Validate year and month
		if ((nYear > 9999 || nMonth < 1 || nMonth > 12) && m_parts.hasDate)
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
			throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
			return;
#endif

		//  Check for leap year and set the number of days in the month
		bool bLeapYear = ((nYear & 3) == 0) && ((nYear % 100) != 0 || (nYear % 400) == 0);

		int nDaysInMonth =
			m_saMonthDays[nMonth] - m_saMonthDays[nMonth - 1] +
			((bLeapYear && nDay == 29 && nMonth == 2) ? 1 : 0);

		// Finish validating the date
		if (nDay < 1 || nDay > nDaysInMonth)
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
			throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
			return;
#endif

		// Cache the date in days
		long nDate;

		//It is a valid date; make Jan 1, 1AD be 1
		nDate = nYear * 365L + nYear / 4 - nYear / 100 + nYear / 400 +
			m_saMonthDays[nMonth - 1] + nDay;

		//  If leap year and it's before March, subtract 1:
		if (nMonth <= 2 && bLeapYear)
			--nDate;

		//   -1 because 1/1/0 is Sat.
		m_tm.tm_wday = (int)((nDate - 1) % 7L);
		// -1 because we want zero-based
		m_tm.tm_yday = (int)(nDate - ((nYear - 1) * 365L + (nYear - 1) / 4 - (nYear - 1) / 100 + (nYear - 1) / 400 +
			m_saMonthDays[12 - 1] + 31) - 1);
	}
}

SADateTime::SADateTime(int nYear, int nMonth, int nDay)
{
	m_parts.hasDate = true;  m_parts.hasTime = false;
	Init(nYear, nMonth, nDay, 0, 0, 0, 0, _TSA(""));
}

SADateTime::SADateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec)
{
	m_parts.hasDate = true;  m_parts.hasTime = true;
	Init(nYear, nMonth, nDay, nHour, nMin, nSec, 0, _TSA(""));
}

SADateTime::SADateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, unsigned int nFraction)
{
	m_parts.hasDate = true;  m_parts.hasTime = true;
	Init(nYear, nMonth, nDay, nHour, nMin, nSec, nFraction, _TSA(""));
}

SADateTime::SADateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, const SAChar* timezone)
{
	m_parts.hasDate = true;  m_parts.hasTime = true;
	Init(nYear, nMonth, nDay, nHour, nMin, nSec, 0, timezone);
}

SADateTime::SADateTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, unsigned int nFraction, const SAChar* timezone)
{
	m_parts.hasDate = true;  m_parts.hasTime = true;
	Init(nYear, nMonth, nDay, nHour, nMin, nSec, nFraction, timezone);
}

SADateTime::SADateTime(int nHour, int nMin, int nSec, unsigned int nFraction)
{
	m_parts.hasDate = false;  m_parts.hasTime = true;
	Init(0, 0, 0, nHour, nMin, nSec, nFraction, _TSA(""));
}

unsigned int SADateTime::Fraction() const
{
	return m_nFraction;
}

/*!
You can modify this value directly.
\remarks
The value of the fraction field is the number of billionths of a second and ranges from 0
through 999,999,999 (1 less than 1 billion). For example, the value of the fraction field
for a half-second is 500,000,000, for a thousandth of a second (one millisecond) is 1,000,000,
for a millionth of a second (one microsecond) is 1,000, and for a billionth of a second (one nanosecond) is 1.
*/
unsigned int& SADateTime::Fraction()
{
	return m_nFraction;
}

const SAChar* SADateTime::Timezone() const
{
	return m_timezone;
}

/*! You can modify this value directly.
\remarks
For the moment the value of the timezone field used with Oracle only
(API functions OCIDateTimeGetTimeZoneOffset and OCIDateTimeConstruct with timezone data).
The general format of the field is "[-/+]hh:mm".
*/
SAString& SADateTime::Timezone()
{
	return m_timezone;
}

int SADateTime::GetYear() const
{
	return m_tm.tm_year + 1900;
}

int SADateTime::GetMonth() const
{
	return m_tm.tm_mon + 1;
}

int SADateTime::GetDay() const
{
	return m_tm.tm_mday;
}

int SADateTime::GetHour() const
{
	return m_tm.tm_hour;
}

int SADateTime::GetMinute() const
{
	return m_tm.tm_min;
}

int SADateTime::GetSecond() const
{
	return m_tm.tm_sec;
}

int SADateTime::GetDayOfWeek() const
{
	return m_tm.tm_wday + 1;
}

int SADateTime::GetDayOfYear() const
{
	return m_tm.tm_yday + 1;
}

#ifndef UNDER_CE
/*!
\remarks
SADateTime object supposes that the stored date/time value is a local time.
*/
void SADateTime::GetTimeValue(struct timeb& tmv)
{
	ftime(&tmv); // setup tz fields
	tmv.time = mktime(&m_tm);
	tmv.millitm = (unsigned short)(m_nFraction != NoFraction ? (m_nFraction / 1000000) : 0);
}

/*!
\remarks
SADateTime object supposes that the stored date/time value is a local time.
*/
void SADateTime::GetTimeValue(struct timeval& tmv)
{
	tmv.tv_sec = (long)mktime(&m_tm);
	tmv.tv_usec = (unsigned long)(m_nFraction != NoFraction ? (m_nFraction / 1000) : 0);
}
#endif

#ifdef SQLAPI_WINDOWS
/*!
\remarks
SADateTime object supposes that the stored date/time value is a local time.
*/
void SADateTime::GetTimeValue(SYSTEMTIME& st)
{
	st.wYear = (WORD)(m_tm.tm_year + 1900);
	st.wMonth = (WORD)(m_tm.tm_mon + 1);
	st.wDay = (WORD)m_tm.tm_mday;
	st.wDayOfWeek = (WORD)m_tm.tm_wday;
	st.wHour = (WORD)m_tm.tm_hour;
	st.wMinute = (WORD)m_tm.tm_min;
	st.wSecond = (WORD)m_tm.tm_sec;
	st.wMilliseconds = (WORD)(m_nFraction != NoFraction ? (m_nFraction / 1000000) : 0);
}
#endif

/*static */
SADateTime SQLAPI_CALLBACK SADateTime::currentDateTime()
{
	SADateTime dt;
	time_t long_time;

	time(&long_time);				// Get time as long integer
#if defined(_REENTRANT) && !defined(SQLAPI_WINDOWS)
	localtime_r(&long_time, &(struct tm&)dt);	// Convert to local time
#else
#ifdef __STDC_LIB_EXT1__
#ifdef _MSC_VER
	localtime_s(&dt.m_tm, (const time_t*)&long_time);	// Convert to local time
#else
	localtime_s((const time_t*)&long_time, &dt.m_tm);	// Convert to local time
#endif
#else
	dt = *localtime(&long_time);	// Convert to local time
#endif
#endif

	dt.m_tm.tm_isdst = -1;
	return dt;
}

/*static */
SADateTime SQLAPI_CALLBACK SADateTime::currentDateTimeWithFraction()
{
#ifdef SQLAPI_WINDOWS
#ifdef UNDER_CE
	SYSTEMTIME tmv;
	::GetLocalTime(&tmv);
#else
	struct timeb tmv;
	ftime(&tmv);
#endif
#else
	struct timeval tmv;
	gettimeofday(&tmv, NULL);
#endif

	SADateTime dt(tmv);
	return dt;
}

SADateTime SADateTime::operator+(SAInterval interval) const
{
	return(SADateTime((double)*this + (double)interval));
}

SADateTime SADateTime::operator-(SAInterval interval) const
{
	return(SADateTime((double)*this - (double)interval));
}

SADateTime& SADateTime::operator+=(SAInterval interval)
{
	if (!TmFromDate((double)*this + (double)interval, m_tm, m_nFraction))
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
		throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
		Init_Tm();
#endif
	return(*this);
}

SADateTime& SADateTime::operator-=(SAInterval interval)
{
	if (!TmFromDate((double)*this - (double)interval, m_tm, m_nFraction))
#ifdef SQLAPI_DATETIME_WRONG_EXCEPTION
		throw SAException(SA_Library_Error, SA_Library_Error_WrongDatetime, -1, IDS_DATETIME_WRONG_ERROR);
#else
		Init_Tm();
#endif
	return(*this);
}

SAInterval SADateTime::operator-(const SADateTime& dt) const
{
	return(SAInterval((double)*this - (double)dt));
}

SADateTime& SADateTime::operator=(const SADateTime& other)
{
	m_tm = other.m_tm;
	m_tm.tm_isdst = -1;
	m_nFraction = other.m_nFraction;
	m_timezone = other.m_timezone;

	m_parts = other.m_parts;

	return *this;
}

/////////////////////////////////////////////////////////////////////////////
// SAInterval
/*! \class SAInterval
This class also can be used with SADateTime to represent the difference between two dates.
*/
/////////////////////////////////////////////////////////////////////////////

SAInterval::SAInterval() : m_interval(0)
{
}

SAInterval::SAInterval(double dVal) : m_interval(dVal)
{
}

SAInterval::SAInterval(long nDays, int nHours, int nMins, int nSecs)
{
	SetInterval(nDays, nHours, nMins, nSecs, NoFraction);
}

SAInterval::SAInterval(long nDays, int nHours, int nMins, int nSecs, unsigned int nNanoSeconds)
{
	SetInterval(nDays, nHours, nMins, nSecs, nNanoSeconds);
}

static const double INTERVAL_HALFSECOND = 1.0 / (2.0 * (60.0 * 60.0 * 24.0));

double SAInterval::GetTotalDays() const
{
	return long(m_interval + (m_interval < 0 ?
		-INTERVAL_HALFSECOND : INTERVAL_HALFSECOND));
}

double SAInterval::GetTotalHours() const
{
	return long((m_interval + (m_interval < 0 ?
		-INTERVAL_HALFSECOND : INTERVAL_HALFSECOND)) * 24);
}

double SAInterval::GetTotalMinutes() const
{
	return long((m_interval + (m_interval < 0 ?
		-INTERVAL_HALFSECOND : INTERVAL_HALFSECOND)) * (24 * 60));
}

double SAInterval::GetTotalSeconds() const
{
	return long((m_interval + (m_interval < 0 ?
		-INTERVAL_HALFSECOND : INTERVAL_HALFSECOND)) * (24 * 60 * 60));
}

long SAInterval::GetDays() const
{
	return long(GetTotalDays());
}

long SAInterval::GetHours() const
{
	return long(GetTotalHours()) % 24;
}

long SAInterval::GetMinutes() const
{
	return long(GetTotalMinutes()) % 60;
}

long SAInterval::GetSeconds() const
{
	return long(GetTotalSeconds()) % 60;
}

unsigned int SAInterval::Fraction() const
{
	return (unsigned int)((sa_int64_t)(m_interval * 24 * 60 * 60 * 1e9) % 1000000000);
}

SAInterval& SAInterval::operator=(double dVal)
{
	m_interval = dVal;
	return *this;
}

SAInterval SAInterval::operator+(const SAInterval& interval) const
{
	SAInterval dtInterval;
	dtInterval.m_interval = m_interval + interval.m_interval;
	return dtInterval;
}

SAInterval SAInterval::operator-(const SAInterval& interval) const
{
	SAInterval dtInterval;
	dtInterval.m_interval = m_interval - interval.m_interval;
	return dtInterval;
}

SAInterval& SAInterval::operator+=(const SAInterval interval)
{
	*this = *this + interval;
	return *this;
}

SAInterval& SAInterval::operator-=(const SAInterval interval)
{
	*this = *this - interval;
	return *this;
}

SAInterval SAInterval::operator-() const
{
	return -this->m_interval;
}

SAInterval::operator double() const
{
	return m_interval;
}

SAInterval::operator SAString() const
{
	SAString s;
	unsigned int nFraction = Fraction();
	if (nFraction > NoFraction)
	{
		s.Format(_TSA("%") SA_FMT_STR _TSA("%02u:%02u:%02u.%09u"),
			m_interval < 0 ? _TSA("-") : _TSA(""),
			labs(GetHours() + GetDays() * 24), labs(GetMinutes()), labs(GetSeconds()),
			nFraction);
		s.TrimRight(_TSA('0'));
	}
	else
		s.Format(_TSA("%") SA_FMT_STR _TSA("%02u:%02u:%02u"),
			m_interval < 0 ? _TSA("-") : _TSA(""),
			labs(GetHours() + GetDays() * 24), labs(GetMinutes()), labs(GetSeconds()));
	return s;
}

void SAInterval::SetInterval(long nDays, int nHours, int nMins, int nSecs, unsigned int nNanoSeconds)
{
	m_interval = nDays + ((double)nHours) / 24 + ((double)nMins) / (24 * 60) +
		((double)nSecs) / (24 * 60 * 60);

	if (nNanoSeconds > NoFraction)
		m_interval += ((double)(nNanoSeconds)) / (24.0 * 60.0 * 60.0 * 1e9);
}


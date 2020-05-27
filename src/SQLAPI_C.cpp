#include "osdep.h"

static SAException noErrorException(SA_No_Error, 0, 0, _TSA(""));

/*! \file
\brief SQLAPI++ C interface functions

SQLAPI++ C interface functions built on C++ classes and methods.
Theys are compiled by C++ compiler but can be used in the C code - just include
the same SQLAPI.h header file in your sources, compile and link them with
SQLAPI++ library.

SQLAPI++ C functions interact with C++ interfaces by using the 'handles' -
pointers to SQLAPI++ objects those declared as structs for C code.

*/

/*! Releases all related resource handle of the Library.

The function should be used with all SQLAPI++ handles (pointers - SAPI*,
SAConnection*, SACommand*, SAString*, ...) received with \b sqlapi_alloc_*
functions.

Function checks the parameter passed points to the not zero handle.

After the handle related structures successfully released the handle poiter set to 0.

\code

SAString* str = sqlapi_alloc_string();
...
sqlapi_free(&str);

\endcode
*/
void sqlapi_free(void** pp /*!< Pointer to SQLAPI handle (SAPI*, SAConnection*, SACommand*, SAString*, ...) */)
{
	assert(pp);
	if (NULL != *pp)
		delete* pp;
	*pp = NULL;
}

/*! Allocates the Library error handle.

This function allocates SAException* handle that can be used for getting the error details.
*/
SAException * sqlapi_alloc_error()
{
	return new SAException(SA_No_Error, 0, 0, _TSA(""));
}

/*! Gets the SAException error text.

This function returns the error text for related SAException* handle.

\see SAException::ErrText
*/
SAString* sqlapi_error_text(const SAException* err)
{
	assert(err);
	return new SAString(err->ErrText());
}

/*! Gets the SAException error message.

This function returns the error message assosiated with SAException* handle.

\see SAException::ErrText
*/
const SAChar* sqlapi_error_message(const SAException* err)
{
	assert(err);
	return err->ErrMessage();
}

/*! Gets the SAException error native code.

This function returns DBMS error native code assosiated with SAException* handle.

\see SAException::ErrNativeCode
*/
int sqlapi_error_native_code(const SAException* err)
{
	assert(err);
	return err->ErrNativeCode();
}

/*! Gets the SAException error position.

This function returns DBMS error position assosiated with SAException* handle.

\see SAException::ErrPos
*/
int sqlapi_error_pos(const SAException* err)
{
	assert(err);
	return err->ErrPos();
}

/*! Gets the SAException error class.

This function returns the error class assosiated with SAException* handle.

\see SAException::ErrClass
*/
SAErrorClass_t sqlapi_error_class(const SAException* err)
{
	assert(err);
	return err->ErrClass();
}

/*! Gets the SAException nested error.

This function returns the nexted error assosiated with SAException* handle.

\see SAException::NestedException
*/
const SAException* sqlapi_error_nested(const SAException* err)
{
	assert(err);
	return err->NestedException();
}

/*! Checks the SAException handle stores DBMS error information.

*/
SABool_t sqlapi_has_error(const SAException* err)
{
	assert(err);
	return err->ErrClass() == SA_No_Error ? SA_False : SA_True;
}

/*! Allocates new SAPI handle.

After the work is done the received SAPI handle should be released with sqlapi_free function.
*/
SAPI* sqlapi_alloc_api()
{
	return new SAPI();
}

/*! Sets SAPI handle option.

\see SAPI::setOption
*/
void sqlapi_set_api_option(SAPI* api, const SAChar* szOption, const SAChar* szValue)
{
	assert(api);

	api->setOption(szOption) = szValue;
}

/*! Initializes SAPI handle with specified DBMS client type.

\param api SAPI handle for initialization
\param type DBMS client type
\param err The error handle for the detailed diagnostic or 0

\return SA_No_Error if success, actual error class if fail.
*/
SAErrorClass_t sqlapi_init(SAPI* api, SAClient_t type, SAException* err/* = 0*/)
{
	assert(api);

	try
	{
		api->setClient(type);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Allocates new SAConnection handle.

After the work is done the received SAConnection handle should be released with sqlapi_free function.
*/
SAConnection* sqlapi_alloc_connection(SAPI* api)
{
	assert(api);

	return new SAConnection(api);
}

/*! Sets SAConnection handle option.

\see SAPI::setOption
*/
void sqlapi_set_connection_option(SAConnection* conn, const SAChar* szOption, const SAChar* szValue)
{
	assert(conn);

	conn->setOption(szOption) = szValue;
}

/*! Connects SAConnection handle.

\param conn The connection handle
\param szConnectionStr The connection string (DBMS specific)
\param szUser The username (or an empty string for OS authentication if supported)
\param szPassword The password
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::Connect
*/
SAErrorClass_t sqlapi_connect(SAConnection* conn, const SAChar* szConnectionStr, const SAChar* szUser, const SAChar* szPassword, SAException* err)
{
	assert(conn);

	try
	{
		conn->Connect(szConnectionStr, szUser, szPassword);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SAErrorClass_t sqlapi_disconnect(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Disconnect();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SABool_t sqlapi_is_connected(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		return conn->isConnected() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}

		return SA_ReturnError;
	}
}

SABool_t sqlapi_is_alive(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		return conn->isAlive() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}

		return SA_ReturnError;
	}
}

void sqlapi_reset_connection(SAConnection* conn)
{
	assert(conn);
	conn->Reset();
}

SAErrorClass_t sqlapi_commit(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Commit();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SAErrorClass_t sqlapi_rollback(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Rollback();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SAErrorClass_t sqlapi_set_auto_commit(SAConnection* conn, SAAutoCommit_t mode, SAException* err)
{
	assert(conn);

	try
	{
		conn->setAutoCommit(mode);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SAErrorClass_t sqlapi_set_isolation_level(SAConnection* conn, SAIsolationLevel_t level, SAException* err)
{
	assert(conn);

	try
	{
		conn->setIsolationLevel(level);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

SACommand* sqlapi_alloc_command(SAConnection* conn)
{
	assert(conn);

	return new SACommand(conn);
}

void sqlapi_set_command_option(SACommand* cmd, const SAChar* szOption, const SAChar* szValue)
{
	assert(cmd);

	cmd->setOption(szOption) = szValue;
}

SAErrorClass_t sqlapi_execute(SACommand* cmd, const SAChar* szQuery, SAException* err)
{
	assert(cmd);

	try
	{
		if (szQuery)
			cmd->setCommandText(szQuery);

		cmd->Execute();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

void sqlapi_reset_command(SACommand* cmd)
{
	assert(cmd);
	cmd->Reset();
}

SABool_t sqlapi_is_result_set(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->isResultSet() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

SABool_t sqlapi_fetch_next(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchNext() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

SABool_t sqlapi_fetch_prior(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchPrior() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

SABool_t sqlapi_fetch_first(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchFirst() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

SABool_t sqlapi_fetch_last(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchLast() ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

SABool_t sqlapi_fetch_pos(SACommand* cmd, int offset, SABool_t relative, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchPos(offset, SA_True == relative ? true : false) ? SA_True : SA_False;
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

int sqlapi_param_count(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->ParamCount();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

SAParam* sqlapi_param_by_index(SACommand* cmd, int nIndex, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->ParamByIndex(nIndex);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

SAParam* sqlapi_param_by_name(SACommand* cmd, const SAChar* szParamByName, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Param(szParamByName);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

SADataType_t sqlapi_param_type(const SAParam* par)
{
	assert(par);
	return par->ParamType();
}

SAParamDirType_t sqlapi_param_direction(const SAParam* par)
{
	assert(par);
	return par->ParamDirType();
}

int sqlapi_param_native_type(const SAParam* par)
{
	assert(par);
	return par->ParamNativeType();
}

size_t sqlapi_param_size(const SAParam* par)
{
	assert(par);
	return par->ParamSize();
}

int sqlapi_param_precision(const SAParam* par)
{
	assert(par);
	return par->ParamPrecision();
}

int sqlapi_param_scale(const SAParam* par)
{
	assert(par);
	return par->ParamScale();
}

const SAValueRead* sqlapi_param_value(SACommand* cmd, int nParamByID, SAException* err)
{
	return sqlapi_param(cmd, nParamByID, err);
}

const SAValueRead* sqlapi_param_value_by_name(SACommand* cmd, const SAChar* szParamByName, SAException* err)
{
	return sqlapi_param_by_name(cmd, szParamByName, err);
}

void sqlapi_param_set_short(SAParam* par, short val)
{
	assert(par);
	par->setAsShort() = val;
}

void sqlapi_param_set_ushort(SAParam* par, unsigned short val)
{
	assert(par);
	par->setAsUShort() = val;
}

void sqlapi_param_set_int32(SAParam* par, long val)
{
	assert(par);
	par->setAsLong() = val;
}

void sqlapi_param_set_uint32(SAParam* par, unsigned long val)
{
	assert(par);
	par->setAsULong() = val;
}

void sqlapi_param_set_int64(SAParam* par, sa_int64_t val)
{
	assert(par);
	par->setAsInt64() = val;
}

void sqlapi_param_set_uint64(SAParam* par, sa_uint64_t val)
{
	assert(par);
	par->setAsUInt64() = val;
}

void sqlapi_param_set_string(SAParam* par, const SAString* val)
{
	assert(par);
	par->setAsString() = *val;
}

void sqlapi_param_set_numeric(SAParam* par, const SANumeric* val)
{
	assert(par);
	par->setAsNumeric() = *val;
}

void sqlapi_param_set_datetime(SAParam* par, const SADateTime* val)
{
	assert(par);
	par->setAsDateTime() = *val;
}

void sqlapi_param_set_double(SAParam* par, double val)
{
	assert(par);
	par->setAsDouble() = val;
}

void sqlapi_param_set_bytes(SAParam* par, const SAString* val)
{
	assert(par);
	par->setAsBytes() = *val;
}

SAParam* sqlapi_param(SACommand* cmd, int nParamByID, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Param(nParamByID);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

int sqlapi_field_count(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FieldCount();
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

const SAField* sqlapi_field(SACommand* cmd, int nField, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Field(nField);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return NULL;
}

const SAValueRead* sqlapi_field_value(SACommand* cmd, int nField, SAException* err)
{
	return sqlapi_field(cmd, nField, err);
}

const SAField* sqlapi_field_by_name(SACommand* cmd, const SAChar* szField, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Field(szField);
	}
	catch (SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return NULL;
}

const SAValueRead* sqlapi_field_value_by_name(SACommand* cmd, const SAChar* szField, SAException* err)
{
	return sqlapi_field_by_name(cmd, szField, err);
}

const SAChar* sqlapi_field_name(const SAField* field)
{
	assert(field);
	return field->Name();
}

SADataType_t sqlapi_field_type(const SAField* field)
{
	assert(field);
	return field->FieldType();
}

int sqlapi_field_native_type(const SAField* field)
{
	assert(field);
	return field->FieldNativeType();
}

size_t sqlapi_field_data_size(const SAField* field)
{
	assert(field);
	return field->FieldSize();
}

int sqlapi_field_precision(const SAField* field)
{
	assert(field);
	return field->FieldPrecision();
}

int sqlapi_field_scale(const SAField* field)
{
	assert(field);
	return field->FieldScale();
}

SAString* sqlapi_value_as_bytes(const SAValueRead* val)
{
	assert(val);
	return new SAString(val->asBytes());
}

const SACommand* sqlapi_value_as_cursor(const SAValueRead* val)
{
	assert(val);
	return val->asCursor();
}

double sqlapi_value_as_double(const SAValueRead* val)
{
	assert(val);
	return val->asDouble();
}

SADateTime* sqlapi_value_as_datetime(const SAValueRead* val)
{
	assert(val);
	SADateTime* dt = new SADateTime();
	*dt = val->asDateTime();
	return dt;
}

SANumeric* sqlapi_value_as_numeric(const SAValueRead* val)
{
	assert(val);
	SANumeric* numeric = new SANumeric();
	*numeric = val->asNumeric();
	return numeric;
}

SAString* sqlapi_value_as_string(const SAValueRead* val)
{
	assert(val);
	return new SAString(val->asString());
}

short sqlapi_value_as_short(const SAValueRead* val)
{
	assert(val);
	return val->asShort();
}

unsigned short sqlapi_value_as_ushort(const SAValueRead* val)
{
	assert(val);
	return val->asUShort();
}


long sqlapi_value_as_int32(const SAValueRead* val)
{
	assert(val);
	return val->asLong();
}

unsigned long sqlapi_value_as_uint32(const SAValueRead* val)
{
	assert(val);
	return val->asULong();
}

sa_int64_t sqlapi_value_as_int64(const SAValueRead* val)
{
	assert(val);
	return val->asInt64();
}

sa_uint64_t sqlapi_value_as_uint64(const SAValueRead* val)
{
	assert(val);
	return val->asUInt64();
}

SAString* sqlapi_alloc_string(const SAString* src)
{
	SAString* str = new SAString();
	if (src)
	{
		*str = *src;
	}
	return str;
}

const char* sqlapi_string_mb(const SAString* str)
{
	assert(str);
	return str->GetMultiByteChars();
}

size_t sqlapi_string_mb_length(const SAString* str)
{
	assert(str);
	return str->GetMultiByteCharsLength();
}

void sqlapi_string_set_mb_string(SAString* str, const char* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

const wchar_t* sqlapi_string_wide(const SAString* str)
{
	assert(str);
	return str->GetWideChars();
}

size_t sqlapi_string_wide_length(const SAString* str)
{
	assert(str);
	return str->GetWideCharsLength();
}

void sqlapi_string_set_wide_string(SAString* str, const wchar_t* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

#ifdef SA_UNICODE
const char* sqlapi_string_utf8(const SAString* str)
{
	assert(str);
	return str->GetUTF8Chars();
}

size_t sqlapi_string_utf8_length(const SAString* str)
{
	assert(str);
	return str->GetUTF8CharsLength();
}

void sqlapi_string_set_utf8_string(SAString* str, const char* src, size_t len)
{
	assert(str);
	SAString s;
	s.SetUTF8Chars(src, len);
	*str = s;
}
#endif

const void* sqlapi_string_binary(const SAString* str)
{
	assert(str);
	return (const void*)(*str);
}

size_t sqlapi_string_binary_length(const SAString* str)
{
	assert(str);
	return str->GetBinaryLength();
}

void sqlapi_string_set_binary_string(SAString* str, const void* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

SANumeric* sqlapi_alloc_numeric(const SANumeric* src)
{
	SANumeric* num = new SANumeric();
	if (src)
	{
		*num = *src;
	}
	return num;
}

SAString* sqlapi_numeric_string(const SANumeric* num)
{
	assert(num);
	SAString* str = new SAString();
	*str = num->operator SAString();
	return str;
}

unsigned char sqlapi_numeric_precision(const SANumeric* num)
{
	assert(num);
	return num->precision;
}

unsigned char sqlapi_numeric_scale(const SANumeric* num)
{
	assert(num);
	return num->scale;
}

unsigned char sqlapi_numeric_sign(const SANumeric* num)
{
	assert(num);
	return num->sign;
}

double sqlapi_numeric_double(const SANumeric* num)
{
	assert(num);
	double val = *num;
	return val;
}

sa_int64_t sqlapi_numeric_int64(const SANumeric* num)
{
	assert(num);
	sa_int64_t val = *num;
	return val;
}

sa_uint64_t sqlapi_numeric_uint64(const SANumeric* num)
{
	assert(num);
	sa_uint64_t val = *num;
	return val;
}

void sqlapi_numeric_set_string(SANumeric* num, const SAChar* val)
{
	assert(num);
	*num = val;
}

void sqlapi_numeric_set_double(SANumeric* num, double val)
{
	assert(num);
	*num = val;
}

void sqlapi_numeric_set_int64(SANumeric* num, sa_int64_t val)
{
	assert(num);
	*num = val;
}

void sqlapi_numeric_set_uint64(SANumeric* num, sa_uint64_t val)
{
	assert(num);
	*num = val;
}

SADateTime* sqlapi_alloc_datetime(const SADateTime* src)
{
	SADateTime* dt = new SADateTime();
	if (src)
	{
		*dt = *src;
	}
	return dt;
}

SAString* sqlapi_datetime_string(const SADateTime* dt)
{
	assert(dt);
	SAString* str = new SAString();
	*str = dt->operator SAString();
	return str;
}

struct tm sqlapi_datetime_tm(const SADateTime* dt)
{
	assert(dt);
	struct tm val = *dt;
	return val;
}

double sqlapi_datetime_double(const SADateTime* dt)
{
	assert(dt);
	double val = *dt;
	return val;
}

int sqlapi_datetime_year(const SADateTime* dt)
{
	assert(dt);
	return dt->GetYear();
}

int sqlapi_datetime_month(const SADateTime* dt)
{
	assert(dt);
	return dt->GetMonth();
}

int sqlapi_datetime_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDay();
}

int sqlapi_datetime_week_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDayOfWeek();
}

int sqlapi_datetime_year_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDayOfYear();
}

int sqlapi_datetime_hour(const SADateTime* dt)
{
	assert(dt);
	return dt->GetHour();
}

int sqlapi_datetime_min(const SADateTime* dt)

{
	assert(dt);
	return dt->GetMinute();
}

int sqlapi_datetime_sec(const SADateTime* dt)

{
	assert(dt);
	return dt->GetSecond();
}

const SAChar* sqlapi_datetime_timezone(const SADateTime* dt)
{
	assert(dt);
	return dt->Timezone();
}

unsigned int sqlapi_datetime_fraction(const SADateTime* dt)
{
	assert(dt);
	return dt->Fraction();
}

void sqlapi_datetime_set_tm(SADateTime* dt, struct tm val)
{
	assert(dt);
	*dt = val;
}

void sqlapi_datetime_set_double(SADateTime* dt, double val)
{
	assert(dt);
	*dt = val;
}

void sqlapi_datetime_set_datetime(SADateTime* dt, int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, unsigned int nFraction, const SAChar* timezone)
{
	assert(dt);
	*dt = SADateTime(nYear, nMonth, nDay, nHour, nMin, nSec, nFraction, timezone);
}

void sqlapi_datetime_set_date(SADateTime* dt, int nYear, int nMonth, int nDay)
{
	assert(dt);
	*dt = SADateTime(nYear, nMonth, nDay);
}

void sqlapi_datetime_set_time(SADateTime* dt, int nHour, int nMin, int nSec, unsigned int nFraction)
{
	assert(dt);
	*dt = SADateTime(nHour, nMin, nSec, nFraction);
}

SABool_t sqlapi_datetime_has_date(const SADateTime* dt)
{
	assert(dt);
	return dt->hasDate() ? SA_True : SA_False;
}

SABool_t sqlapi_datetime_has_time(const SADateTime* dt)
{
	assert(dt);
	return dt->hasTime() ? SA_True : SA_False;
}

#include "osdep.h"

static SAException noErrorException(SA_No_Error, 0, 0, _TSA(""));

/*! \file
\brief SQLAPI++ C interface functions

SQLAPI++ C interface functions are built on C++ classes and methods.
They are compiled by C++ compiler but can be used in pure C code - just include
the same SQLAPI.h header file in your sources, compile and link them with
SQLAPI++ library.

SQLAPI++ C functions interact with C++ interfaces by using 'handles' -
pointers to SQLAPI++ objects that are declared as structs for C code.

*/

/*! Allocates the Library error handle.

This function allocates SAException* handle that can be used for getting error details.

After the work is done the received error handle should be released with sqlapi_free_error function.
*/
SAException * sqlapi_alloc_error()
{
	return new SAException(SA_No_Error, 0, 0, _TSA(""));
}

/*! Releases all error handle related resources.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.

\code

SAString* err = sqlapi_alloc_error();
...
sqlapi_free_error(&err);

\endcode
*/
void sqlapi_free_error(SAException** perr /*!< Pointer to error handle */)
{
	assert(perr);
	if (NULL != *perr)
		delete* perr;
	*perr = NULL;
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

This function returns the error message associated with SAException* handle.

\see SAException::ErrText
*/
const SAChar* sqlapi_error_message(const SAException* err)
{
	assert(err);
	return err->ErrMessage();
}

/*! Gets the SAException error native code.

This function returns DBMS error native code associated with SAException* handle.

\see SAException::ErrNativeCode
*/
int sqlapi_error_native_code(const SAException* err)
{
	assert(err);
	return err->ErrNativeCode();
}

/*! Gets the SAException error position.

This function returns DBMS error position associated with SAException* handle.

\see SAException::ErrPos
*/
int sqlapi_error_pos(const SAException* err)
{
	assert(err);
	return err->ErrPos();
}

/*! Gets the SAException error class.

This function returns the error class associated with SAException* handle.

\see SAException::ErrClass
*/
SAErrorClass_t sqlapi_error_class(const SAException* err)
{
	assert(err);
	return err->ErrClass();
}

/*! Gets the SAException nested error.

This function returns the nested error associated with SAException* handle.

\see SAException::NestedException
*/
const SAException* sqlapi_error_nested(const SAException* err)
{
	assert(err);
	return err->NestedException();
}

/*! Checks if SAException handle contains DBMS error information.

*/
SABool_t sqlapi_has_error(const SAException* err)
{
	assert(err);
	return err->ErrClass() == SA_No_Error ? SA_False : SA_True;
}

/*! Allocates new API handle.

After the work is done the received API handle should be released with sqlapi_free function.
*/
SAPI* sqlapi_alloc_api()
{
	return new SAPI();
}

/*! Releases all API handle related resources.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_api(SAPI** papi /*!< Pointer to SAPI handle */)
{
	assert(papi);
	if (NULL != *papi)
		delete* papi;
	*papi = NULL;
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

\return SA_No_Error if success, actual error class if failure.
*/
SAErrorClass_t sqlapi_init(SAPI* api, SAClient_t type, SAException* err/* = 0*/)
{
	assert(api);

	try
	{
		api->setClient(type);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Allocates new connection handle.

After the work is done the received connection handle should be released with sqlapi_free_connection function.
*/
SAConnection* sqlapi_alloc_connection(SAPI* api)
{
	assert(api);

	return new SAConnection(api);
}


/*! Releases all connection handle related resources.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_connection(SAConnection** pcon /*!< Pointer to SAConnection handle */)
{
	assert(pcon);
	if (NULL != *pcon)
		delete* pcon;
	*pcon = NULL;
}

/*! Sets SAConnection handle option.

\see SAConnection::setOption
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
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Disconnects SAConnection handle.

\param conn The connection handle
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::Disconnect
*/
SAErrorClass_t sqlapi_disconnect(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Disconnect();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Checks if SAConnection is connected.

\param conn The connection handle
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::isConnected
*/
SABool_t sqlapi_is_connected(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		return conn->isConnected() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}

		return SA_ReturnError;
	}
}

/*! Checks if SAConnection is alive.

\param conn The connection handle
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::isAlive
*/
SABool_t sqlapi_is_alive(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		return conn->isAlive() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}

		return SA_ReturnError;
	}
}

/*! Resets SAConnection handle.

\param conn The connection handle

\see SAConnection::Reset
*/
void sqlapi_reset_connection(SAConnection* conn)
{
	assert(conn);
	conn->Reset();
}

/*! Commits the database session changes.

\param conn The connection handle
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::Commit
*/
SAErrorClass_t sqlapi_commit(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Commit();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Rollbacks the database session changes.

\param conn The connection handle
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::Rollback
*/
SAErrorClass_t sqlapi_rollback(SAConnection* conn, SAException* err)
{
	assert(conn);

	try
	{
		conn->Rollback();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Changes the database session auto-commit mode.

\param conn The connection handle
\param mode The auto-commit mode
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::setAutoCommit
*/
SAErrorClass_t sqlapi_set_auto_commit(SAConnection* conn, SAAutoCommit_t mode, SAException* err)
{
	assert(conn);

	try
	{
		conn->setAutoCommit(mode);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Changes the database session isolation level.

\param conn The connection handle
\param level The isolation level
\param err The error handle for the detailed diagnostic or 0

\see SAConnection::setIsolationLevel
*/
SAErrorClass_t sqlapi_set_isolation_level(SAConnection* conn, SAIsolationLevel_t level, SAException* err)
{
	assert(conn);

	try
	{
		conn->setIsolationLevel(level);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Allocates new command handle.

\param conn The SAConnection handle

After the work is done the received command handle should be released with sqlapi_free_command function.
*/
SACommand* sqlapi_alloc_command(SAConnection* conn)
{
	assert(conn);

	return new SACommand(conn);
}

/*! Releases all command handle related resources.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_command(SACommand** pcmd /*!< Pointer to SACommand handle */)
{
	assert(pcmd);
	if (NULL != *pcmd)
		delete* pcmd;
	*pcmd = NULL;
}

/*! Sets SACommand handle option.

\see SACommand::setOption
*/
void sqlapi_set_command_option(SACommand* cmd, const SAChar* szOption, const SAChar* szValue)
{
	assert(cmd);

	cmd->setOption(szOption) = szValue;
}

/*! Executes SQL command.

\param cmd The command handle
\param szQuery SQL command (or 0 - then he previously prepared command executed again)
\param err The error handle for the detailed diagnostic or 0

*/
SAErrorClass_t sqlapi_execute(SACommand* cmd, const SAChar* szQuery, SAException* err)
{
	assert(cmd);

	try
	{
		if (szQuery)
			cmd->setCommandText(szQuery);

		cmd->Execute();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Un-executes SQL command.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

*/
SAErrorClass_t sqlapi_unexecute(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		cmd->UnExecute();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Closes the specified SACommand object.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

*/
SAErrorClass_t sqlapi_close_command(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		cmd->Close();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return x.ErrClass();
	}

	return SA_No_Error;
}

/*! Returns number of rows affected by last DML operation.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

*/
sa_uint64_t sqlapi_rows_affected(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->RowsAffected();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return sa_uint64_t(-1);
}

/*! Resets SACommand handle.

\param cmd The command handle

\see SACommand::Reset
*/
void sqlapi_reset_command(SACommand* cmd)
{
	assert(cmd);
	cmd->Reset();
}

/*! Checks if any result set exists.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::isResultSet
*/
SABool_t sqlapi_is_result_set(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->isResultSet() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Fetches next row of the result set.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FetchNext
*/
SABool_t sqlapi_fetch_next(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchNext() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Fetches previous row of the result set.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FetchPrior
*/
SABool_t sqlapi_fetch_prior(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchPrior() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Fetches the first row of the result set.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FetchFirst
*/
SABool_t sqlapi_fetch_first(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchFirst() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Fetches the last row of the result set.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FetchLast
*/
SABool_t sqlapi_fetch_last(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchLast() ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Fetches the specified row of the result set.

\param cmd The command handle
\param offset The row offset
\param relative The offset specified is relative or absolute
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FetchPos
*/
SABool_t sqlapi_fetch_pos(SACommand* cmd, int offset, SABool_t relative, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FetchPos(offset, SA_True == relative ? true : false) ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Returns the command parameters count.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::ParamCount
*/
int sqlapi_param_count(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->ParamCount();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

/*! Returns SAParam handle.

\param cmd The command handle
\param nIndex The index of the parameter
\param err The error handle for the detailed diagnostic or 0

\see SACommand::ParamByIndex
*/
SAParam* sqlapi_param_by_index(SACommand* cmd, int nIndex, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->ParamByIndex(nIndex);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

/*! Returns SAParam handle.

\param cmd The command handle
\param szParamByName The name of the parameter
\param err The error handle for the detailed diagnostic or 0

\see SACommand::Param
*/
SAParam* sqlapi_param_by_name(SACommand* cmd, const SAChar* szParamByName, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Param(szParamByName);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

/*! Returns SAParam type.

\param par The parameter handle

\see SAParam::ParamType
*/
SADataType_t sqlapi_param_type(const SAParam* par)
{
	assert(par);
	return par->ParamType();
}

/*! Returns SAParam direction.

\param par The parameter handle

\see SAParam::ParamDirType
*/
SAParamDirType_t sqlapi_param_direction(const SAParam* par)
{
	assert(par);
	return par->ParamDirType();
}

/*! Returns SAParam native type.

\param par The parameter handle

\see SAParam::ParamNativeType
*/
int sqlapi_param_native_type(const SAParam* par)
{
	assert(par);
	return par->ParamNativeType();
}

/*! Returns SAParam size.

\param par The parameter handle

\see SAParam::ParamSize
*/
size_t sqlapi_param_size(const SAParam* par)
{
	assert(par);
	return par->ParamSize();
}

/*! Returns SAParam precision.

\param par The parameter handle

\see SAParam::ParamPrecision
*/
int sqlapi_param_precision(const SAParam* par)
{
	assert(par);
	return par->ParamPrecision();
}

/*! Returns SAParam scale.

\param par The parameter handle

\see SACommand::ParamScale
*/
int sqlapi_param_scale(const SAParam* par)
{
	assert(par);
	return par->ParamScale();
}

/*! Returns parameter value handle.

\param cmd The command handle
\param nParamByID The parameter index
\param err The error handle for the detailed diagnostic or 0
*/
const SAValueRead* sqlapi_param_value(SACommand* cmd, int nParamByID, SAException* err)
{
	return sqlapi_param(cmd, nParamByID, err);
}

/*! Returns parameter value handle.

\param cmd The command handle
\param szParamByName The parameter name
\param err The error handle for the detailed diagnostic or 0
*/
const SAValueRead* sqlapi_param_value_by_name(SACommand* cmd, const SAChar* szParamByName, SAException* err)
{
	return sqlapi_param_by_name(cmd, szParamByName, err);
}

/*! Sets the parameter value as short integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_short(SAParam* par, short val)
{
	assert(par);
	par->setAsShort() = val;
}

/*! Sets the parameter value as unsigned short integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_ushort(SAParam* par, unsigned short val)
{
	assert(par);
	par->setAsUShort() = val;
}

/*! Sets the parameter value as integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_int32(SAParam* par, sa_int32_t val)
{
	assert(par);
	par->setAsInt32() = val;
}

/*! Sets the parameter value as unsigned integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_uint32(SAParam* par, sa_uint32_t val)
{
	assert(par);
	par->setAsUInt32() = val;
}

/*! Sets the parameter value as 64-bit integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_int64(SAParam* par, sa_int64_t val)
{
	assert(par);
	par->setAsInt64() = val;
}

/*! Sets the parameter value as unsigned 64-bit integer.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_uint64(SAParam* par, sa_uint64_t val)
{
	assert(par);
	par->setAsUInt64() = val;
}

/*! Sets the parameter value as string.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_string(SAParam* par, const SAString* val)
{
	assert(par);
	par->setAsString() = *val;
}

/*! Sets the parameter value as numeric.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_numeric(SAParam* par, const SANumeric* val)
{
	assert(par);
	par->setAsNumeric() = *val;
}

/*! Sets the parameter value as date/time.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_datetime(SAParam* par, const SADateTime* val)
{
	assert(par);
	par->setAsDateTime() = *val;
}

/*! Sets the parameter value as double.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_double(SAParam* par, double val)
{
	assert(par);
	par->setAsDouble() = val;
}

/*! Sets the parameter value as binary data.

\param par The parameter handle
\param val The parameter value
*/
void sqlapi_param_set_bytes(SAParam* par, const SAString* val)
{
	assert(par);
	par->setAsBytes() = *val;
}

/*! Returns parameter handle.

\param cmd The command handle
\param nParamByID The parameter index
\param err The error handle for the detailed diagnostic or 0
*/
SAParam* sqlapi_param(SACommand* cmd, int nParamByID, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Param(nParamByID);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

/*! Returns the result set field count.

\param cmd The command handle
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FieldCount
*/
int sqlapi_field_count(SACommand* cmd, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FieldCount();
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return 0;
}

/*! Checks if the field exists in the result set.

\param cmd The command handle
\param szField The field name
\param err The error handle for the detailed diagnostic or 0

\see SACommand::FieldExists
*/
SABool_t sqlapi_field_exists(SACommand* cmd, const SAChar* szField, SAException* err)
{
	assert(cmd);

	try
	{
		return cmd->FieldExists(szField) ? SA_True : SA_False;
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
		return SA_ReturnError;
	}
}

/*! Returns the result set field handle.

\param cmd The command handle
\param nField The field index (starts with 1)
\param err The error handle for the detailed diagnostic or 0

\see SACommand::Field
*/
const SAField* sqlapi_field(SACommand* cmd, int nField, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Field(nField);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return NULL;
}

/*! Returns the result set field value handle.

\param cmd The command handle
\param nField The field index
\param err The error handle for the detailed diagnostic or 0
*/
const SAValueRead* sqlapi_field_value(SACommand* cmd, int nField, SAException* err)
{
	return sqlapi_field(cmd, nField, err);
}

/*! Returns the result set field handle.

\param cmd The command handle
\param szField The field name
\param err The error handle for the detailed diagnostic or 0

\see SACommand::Field
*/
const SAField* sqlapi_field_by_name(SACommand* cmd, const SAChar* szField, SAException* err)
{
	assert(cmd);

	try
	{
		return &cmd->Field(szField);
	}
	catch (const SAException& x)
	{
		if (NULL != err)
		{
			*err = x;
		}
	}

	return NULL;
}

/*! Returns the result set field value handle.

\param cmd The command handle
\param szField The field name
\param err The error handle for the detailed diagnostic or 0
*/
const SAValueRead* sqlapi_field_value_by_name(SACommand* cmd, const SAChar* szField, SAException* err)
{
	return sqlapi_field_by_name(cmd, szField, err);
}

/*! Returns SAField name.

\param field The field handle

\see SAField::Name
*/
const SAChar* sqlapi_field_name(const SAField* field)
{
	assert(field);
	return field->Name();
}

/*! Returns SAField type.

\param field The field handle

\see SAField::FieldType
*/
SADataType_t sqlapi_field_type(const SAField* field)
{
	assert(field);
	return field->FieldType();
}

/*! Returns SAField native type.

\param field The field handle

\see SAField::FieldNativeType
*/
int sqlapi_field_native_type(const SAField* field)
{
	assert(field);
	return field->FieldNativeType();
}

/*! Returns SAField size.

\param field The field handle

\see SAField::FieldSize
*/
size_t sqlapi_field_data_size(const SAField* field)
{
	assert(field);
	return field->FieldSize();
}

/*! Returns SAField precision.

\param field The field handle

\see SAField::FieldPrecision
*/
int sqlapi_field_precision(const SAField* field)
{
	assert(field);
	return field->FieldPrecision();
}

/*! Returns SAField scale.

\param field The field handle

\see SAField::FieldScale
*/
int sqlapi_field_scale(const SAField* field)
{
	assert(field);
	return field->FieldScale();
}

/*! Returns the binary data of the value.

\param val The value handle
*/
SAString* sqlapi_value_as_bytes(const SAValueRead* val)
{
	assert(val);
	return new SAString(val->asBytes());
}

/*! Returns the resultset associated with the value.

\param val The value handle
*/
const SACommand* sqlapi_value_as_cursor(const SAValueRead* val)
{
	assert(val);
	return val->asCursor();
}

/*! Returns the double value.

\param val The value handle
*/
double sqlapi_value_as_double(const SAValueRead* val)
{
	assert(val);
	return val->asDouble();
}

/*! Returns the date/time value.

\param val The value handle
*/
SADateTime* sqlapi_value_as_datetime(const SAValueRead* val)
{
	assert(val);
	SADateTime* dt = new SADateTime();
	*dt = val->asDateTime();
	return dt;
}

/*! Returns the numeric value.

\param val The value handle
*/
SANumeric* sqlapi_value_as_numeric(const SAValueRead* val)
{
	assert(val);
	SANumeric* numeric = new SANumeric();
	*numeric = val->asNumeric();
	return numeric;
}

/*! Returns the string value.

\param val The value handle
*/
SAString* sqlapi_value_as_string(const SAValueRead* val)
{
	assert(val);
	return new SAString(val->asString());
}

/*! Checks if the value is NULL.
*/
SABool_t sqlapi_value_is_null(const SAValueRead* val)
{
	assert(val);
	return val->isNull() ? SA_True : SA_False;
}

/*! Returns the short value.

\param val The value handle
*/
short sqlapi_value_as_short(const SAValueRead* val)
{
	assert(val);
	return val->asShort();
}

/*! Returns the unsigned short value.

\param val The value handle
*/
unsigned short sqlapi_value_as_ushort(const SAValueRead* val)
{
	assert(val);
	return val->asUShort();
}

/*! Returns the 32-bit integer value.

\param val The value handle
*/
sa_int32_t sqlapi_value_as_int32(const SAValueRead* val)
{
	assert(val);
	return val->asInt32();
}

/*! Returns the unsigned 32-bit integer value.

\param val The value handle
*/
sa_uint32_t sqlapi_value_as_uint32(const SAValueRead* val)
{
	assert(val);
	return val->asUInt32();
}

/*! Returns the 64-bit integer value.

\param val The value handle
*/
sa_int64_t sqlapi_value_as_int64(const SAValueRead* val)
{
	assert(val);
	return val->asInt64();
}

/*! Returns the unsigned 64-bit integer value.

\param val The value handle
*/
sa_uint64_t sqlapi_value_as_uint64(const SAValueRead* val)
{
	assert(val);
	return val->asUInt64();
}

/*! Allocates new string handle.

After the work is done the received string handle should be released with sqlapi_free_string function.
*/
SAString* sqlapi_alloc_string(const SAString* src)
{
	SAString* str = new SAString();
	if (src)
	{
		*str = *src;
	}
	return str;
}

/*! Releases the string handle.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_string(SAString** pstr /*!< Pointer to SAString handle */)
{
	assert(pstr);
	if (NULL != *pstr)
		delete* pstr;
	*pstr = NULL;
}

/*! Returns the multi-byte string stored with SAString handle.

\param str The string handle
*/
const char* sqlapi_string_mb(const SAString* str)
{
	assert(str);
	return str->GetMultiByteChars();
}

/*! Returns the multi-byte string length stored with SAString handle.

\param str The string handle
*/
size_t sqlapi_string_mb_length(const SAString* str)
{
	assert(str);
	return str->GetMultiByteCharsLength();
}

/*! Sets the multi-byte string into SAString handle.

\param str The string handle
\param src The source multi-byte string
\param len The source string data length
*/
void sqlapi_string_set_mb_string(SAString* str, const char* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

/*! Returns the wide string stored with SAString handle.

\param str The string handle
*/
const wchar_t* sqlapi_string_wide(const SAString* str)
{
	assert(str);
	return str->GetWideChars();
}

/*! Returns the wide string length stored with SAString handle.

\param str The string handle
*/
size_t sqlapi_string_wide_length(const SAString* str)
{
	assert(str);
	return str->GetWideCharsLength();
}

/*! Sets the wide string into SAString handle.

\param str The string handle
\param src The source wide string
\param len The source string data length
*/
void sqlapi_string_set_wide_string(SAString* str, const wchar_t* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

#ifdef SA_UNICODE
/*! Returns the UTF-8 string stored with SAString handle.

\param str The string handle
*/
const char* sqlapi_string_utf8(const SAString* str)
{
	assert(str);
	return str->GetUTF8Chars();
}

/*! Returns the UTF-8 string length stored with SAString handle.

\param str The string handle
*/
size_t sqlapi_string_utf8_length(const SAString* str)
{
	assert(str);
	return str->GetUTF8CharsLength();
}

/*! Sets the UTF-8 string into SAString handle.

\param str The string handle
\param src The source UTF-8 string
\param len The source string data length
*/
void sqlapi_string_set_utf8_string(SAString* str, const char* src, size_t len)
{
	assert(str);
	SAString s;
	s.SetUTF8Chars(src, len);
	*str = s;
}
#endif

/*! Returns the binary data stored with SAString handle.

\param str SAString handle
*/
const void* sqlapi_string_binary(const SAString* str)
{
	assert(str);
	return (const void*)(*str);
}

/*! Returns the binary data length stored with SAString handle.

\param str SAString handle
*/
size_t sqlapi_string_binary_length(const SAString* str)
{
	assert(str);
	return str->GetBinaryLength();
}

/*! Sets the binary data into SAString handle.

\param str SAString handle
\param src The source binary buffer
\param len The source binary buffer length
*/
void sqlapi_string_set_binary_string(SAString* str, const void* src, size_t len)
{
	assert(str);
	SAString s(src, len);
	*str = s;
}

/*! Allocates new numeric handle.

After the work is done the received numeric handle should be released with sqlapi_free_numeric function.
*/
SANumeric* sqlapi_alloc_numeric(const SANumeric* src)
{
	SANumeric* num = new SANumeric();
	if (src)
	{
		*num = *src;
	}
	return num;
}

/*! Releases the numeric handle.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_numeric(SANumeric** pnum /*!< Pointer to SANumeric handle */)
{
	assert(pnum);
	if (NULL != *pnum)
		delete* pnum;
	*pnum = NULL;
}

/*! Converts SANumeric handle value into SAString.

After the work is done the received SAString handle should be released with sqlapi_free function.
*/
SAString* sqlapi_numeric_string(const SANumeric* num)
{
	assert(num);
	SAString* str = new SAString();
	*str = num->operator SAString();
	return str;
}

/*! Returns SANumeric precision.

\param num SANumeric handle
*/
unsigned char sqlapi_numeric_precision(const SANumeric* num)
{
	assert(num);
	return num->precision;
}

/*! Returns SANumeric scale.

\param num SANumeric handle
*/
unsigned char sqlapi_numeric_scale(const SANumeric* num)
{
	assert(num);
	return num->scale;
}

/*! Returns SANumeric sign.

\param num SANumeric handle
*/
unsigned char sqlapi_numeric_sign(const SANumeric* num)
{
	assert(num);
	return num->sign;
}

/*! Converts SANumeric handle value into double

\param num SANumeric handle
*/
double sqlapi_numeric_double(const SANumeric* num)
{
	assert(num);
	double val = *num;
	return val;
}

/*! Converts SANumeric handle value into 64-bit integer

\param num SANumeric handle
*/
sa_int64_t sqlapi_numeric_int64(const SANumeric* num)
{
	assert(num);
	sa_int64_t val = *num;
	return val;
}

/*! Converts SANumeric handle value into unsigned 64-bit integer

\param num SANumeric handle
*/
sa_uint64_t sqlapi_numeric_uint64(const SANumeric* num)
{
	assert(num);
	sa_uint64_t val = *num;
	return val;
}

/*! Converts character string into SANumeric handle value

\param num SANumeric handle
\param val character string
*/
void sqlapi_numeric_set_string(SANumeric* num, const SAChar* val)
{
	assert(num);
	*num = val;
}

/*! Converts double into SANumeric handle value

\param num SANumeric handle
\param val character string
*/
void sqlapi_numeric_set_double(SANumeric* num, double val)
{
	assert(num);
	*num = val;
}

/*! Converts 64-bit integer into SANumeric handle value

\param num SANumeric handle
\param val character string
*/
void sqlapi_numeric_set_int64(SANumeric* num, sa_int64_t val)
{
	assert(num);
	*num = val;
}

/*! Converts unsigned 64-bit integer into SANumeric handle value

\param num SANumeric handle
\param val character string
*/
void sqlapi_numeric_set_uint64(SANumeric* num, sa_uint64_t val)
{
	assert(num);
	*num = val;
}

/*! Allocates new datetime handle.

After the work is done the received datetime handle should be released with sqlapi_free_datetime function.
*/
SADateTime* sqlapi_alloc_datetime(const SADateTime* src)
{
	SADateTime* dt = new SADateTime();
	if (src)
	{
		*dt = *src;
	}
	return dt;
}

/*! Releases the datetime handle.

Function checks that the parameter passed to it points to non-zero handle.

After all handle related structures are successfully released the handle pointer is set to 0.
*/
void sqlapi_free_datetime(SADateTime** pdt /*!< Pointer to SADateTime handle */)
{
	assert(pdt);
	if (NULL != *pdt)
		delete* pdt;
	*pdt = NULL;
}

/*! Converts SADateTime handle value into SAString.

After the work is done the received SAString handle should be released with sqlapi_free function.
*/
SAString* sqlapi_datetime_string(const SADateTime* dt)
{
	assert(dt);
	SAString* str = new SAString();
	*str = dt->operator SAString();
	return str;
}

/*! Converts SADateTime handle value into struct tm

\param dt SADateTime handle
*/
struct tm sqlapi_datetime_tm(const SADateTime* dt)
{
	assert(dt);
	struct tm val = *dt;
	return val;
}

/*! Converts SADateTime handle value into double

\param dt SADateTime handle
*/
double sqlapi_datetime_double(const SADateTime* dt)
{
	assert(dt);
	double val = *dt;
	return val;
}

/*! Returns the year of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetYear
*/
int sqlapi_datetime_year(const SADateTime* dt)
{
	assert(dt);
	return dt->GetYear();
}

/*! Returns the month of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetMonth
*/
int sqlapi_datetime_month(const SADateTime* dt)
{
	assert(dt);
	return dt->GetMonth();
}

/*! Returns the day of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetDay
*/
int sqlapi_datetime_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDay();
}

/*! Returns the week day of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetDayOfWeek
*/
int sqlapi_datetime_week_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDayOfWeek();
}

/*! Returns the year day of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetDayOfYear
*/
int sqlapi_datetime_year_day(const SADateTime* dt)
{
	assert(dt);
	return dt->GetDayOfYear();
}

/*! Returns the hour of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetHour
*/
int sqlapi_datetime_hour(const SADateTime* dt)
{
	assert(dt);
	return dt->GetHour();
}

/*! Returns the minute of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetHour
*/
int sqlapi_datetime_min(const SADateTime* dt)

{
	assert(dt);
	return dt->GetMinute();
}

/*! Returns the second of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::GetSecond
*/
int sqlapi_datetime_sec(const SADateTime* dt)

{
	assert(dt);
	return dt->GetSecond();
}

/*! Returns the timezone of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::Timezone
*/
const SAChar* sqlapi_datetime_timezone(const SADateTime* dt)
{
	assert(dt);
	return dt->Timezone();
}

/*! Returns the fraction of SADateTime handle value

\param dt SADateTime handle

\see SADateTime::Fraction
*/
unsigned int sqlapi_datetime_fraction(const SADateTime* dt)
{
	assert(dt);
	return dt->Fraction();
}

/*! Converts struct tm into SADateTime handle value

\param dt SADateTime handle
\param val struct tm
*/
void sqlapi_datetime_set_tm(SADateTime* dt, struct tm val)
{
	assert(dt);
	*dt = val;
}

/*! Converts double into SADateTime handle value

\param dt SADateTime handle
\param val struct tm
*/
void sqlapi_datetime_set_double(SADateTime* dt, double val)
{
	assert(dt);
	*dt = val;
}

/*! Sets SADateTime handle datetime value
*/
void sqlapi_datetime_set_datetime(SADateTime* dt, int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, unsigned int nFraction, const SAChar* timezone)
{
	assert(dt);
	*dt = SADateTime(nYear, nMonth, nDay, nHour, nMin, nSec, nFraction, timezone);
}

/*! Sets SADateTime handle date value
*/
void sqlapi_datetime_set_date(SADateTime* dt, int nYear, int nMonth, int nDay)
{
	assert(dt);
	*dt = SADateTime(nYear, nMonth, nDay);
}

/*! Sets SADateTime handle time value
*/
void sqlapi_datetime_set_time(SADateTime* dt, int nHour, int nMin, int nSec, unsigned int nFraction)
{
	assert(dt);
	*dt = SADateTime(nHour, nMin, nSec, nFraction);
}

/*! Checks if SADateTime handle value has date part
*/
SABool_t sqlapi_datetime_has_date(const SADateTime* dt)
{
	assert(dt);
	return dt->hasDate() ? SA_True : SA_False;
}

/*! Checks if SADateTime handle value has time part
*/
SABool_t sqlapi_datetime_has_time(const SADateTime* dt)
{
	assert(dt);
	return dt->hasTime() ? SA_True : SA_False;
}

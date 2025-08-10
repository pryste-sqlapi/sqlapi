#include "osdep.h"
#include <vcclr.h>

#using <System.dll>

using namespace System;
using namespace System::IO;
using namespace System::Reflection;
using namespace System::Runtime::CompilerServices;
using namespace System::Runtime::InteropServices;
using namespace System::Security::Permissions;

static void IntoBinaryWriterReader(
	SAPieceType_t ePieceType,
	void* pBuf,
	size_t nLen,
	size_t nBlobSize,
	void* pAddlData) {
	GCHandle h = GCHandle::FromIntPtr(IntPtr(pAddlData));
	BinaryWriter^ writer = (BinaryWriter^)h.Target;
	unsigned char* buffer = (unsigned char*)pBuf;
	for (int i = 0; i < nLen; ++i)
		writer->Write(buffer[i]);
}

static size_t  FromBinaryReaderWriter(
	SAPieceType_t& ePieceType,
	void* pBuf,
	size_t nLen,
	void* pAddlData) {
	GCHandle h = GCHandle::FromIntPtr(IntPtr(pAddlData));
	BinaryReader^ reader = (BinaryReader^)h.Target;		
	unsigned char* buffer = (unsigned char*)pBuf;
	int i = 0;
	for (; i < nLen && reader->BaseStream->Position < reader->BaseStream->Length; ++i)
		buffer[i] = reader->ReadByte();
	if (reader->BaseStream->Position >= reader->BaseStream->Length)
		ePieceType = SA_LastPiece;
	return i;
}

namespace SQLAPI {
	public enum class Client { NotSpecified, ODBC, Oracle, SQLServer, InterBase, SQLBase, DB2, Informix, Sybase, MySQL, PostgreSQL, SQLite, SQLAnywhere, CubeSQL, DuckDB, MariaDB };
	public enum class ErrorClass { NoError, UserGenerated, Library, DBMS };
	public enum class IsolationLevel { Unknown, Snapshot, ReadUncommitted, ReadCommitted, RepeatableRead, Serializable };
	public enum class AutoCommit { Unknown, Off, On };
	public enum class ParamDirType { Input, InputOutput, Output, Return };

	SAClient_t ClientToInt(Client t) {
		switch (t)
		{
		case Client::ODBC:
			return SA_ODBC_Client;
		case Client::Oracle:
			return SA_Oracle_Client;
		case Client::SQLServer:
			return SA_SQLServer_Client;
		case Client::InterBase:
			return SA_InterBase_Client;
		case Client::SQLBase:
			return SA_SQLBase_Client;
		case Client::DB2:
			return SA_DB2_Client;
		case Client::Informix:
			return SA_Informix_Client;
		case Client::Sybase:
			return SA_Sybase_Client;
		case Client::MySQL:
			return SA_MySQL_Client;
		case Client::PostgreSQL:
			return SA_PostgreSQL_Client;
		case Client::SQLite:
			return SA_SQLite_Client;
		case Client::SQLAnywhere:
			return SA_SQLAnywhere_Client;
		case Client::CubeSQL:
			return SA_CubeSQL_Client;
		case Client::DuckDB:
			return SA_DuckDB_Client;
		case Client::MariaDB:
			return SA_MariaDB_Client;
		default:
			return SA_Client_NotSpecified;
		}
	}

	public ref class Exception : public System::Exception {
	public:
		Exception(const SAException& x) : System::Exception(gcnew String((const SAChar*)x.ErrText())), m_Impl(x) { }
		int ErrPos() {
			return m_Impl.ErrPos();
		}
		int ErrNativeCode() {
			return m_Impl.ErrNativeCode();
		}
		String^ ErrText() {
			return gcnew String((const SAChar*)m_Impl.ErrText());
		}
		String^ ErrMessage() {
			return gcnew String((const SAChar*)m_Impl.ErrMessage());
		}
		ErrorClass ErrClass() {
			switch (m_Impl.ErrClass())
			{
			case SA_UserGenerated_Error:
				return ErrorClass::UserGenerated;
			case SA_Library_Error:
				return ErrorClass::Library;
			case SA_DBMS_API_Error:
				return ErrorClass::DBMS;
			default:
				return ErrorClass::NoError;
			}
		}
		Exception^ NestedException() {
			return NULL != m_Impl.NestedException() ? gcnew Exception(*m_Impl.NestedException()) : nullptr;
		}
	private:
		const SAException& m_Impl;
	};

	public ref class API {
	public:
		API() : m_Impl(new SAPI()) {}
		API(bool unload) : m_Impl(new SAPI(unload)) {}
		API(Client t) : m_Impl(new SAPI(ClientToInt(t))) {}
		API(Client t, bool unload) : m_Impl(new SAPI(ClientToInt(t), unload)) {}
		~API() {
			delete m_Impl;
		}
		void setOption(String^ opt, String^ val) {
			pin_ptr<const wchar_t> wOpt = PtrToStringChars(opt);
			pin_ptr<const wchar_t> wVal = PtrToStringChars(val);
			m_Impl->setOption((const wchar_t*)wOpt) = (const wchar_t*)wVal;
		}
		void setClient(Client t) {
			try {
				m_Impl->setClient(ClientToInt(t));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}

		}

		SAPI* getAPI() { return m_Impl; }
	protected:
		!API() {
			delete m_Impl;
		}
	private:
		SAPI* m_Impl;
	};

	public ref class Connection {
	public:
		Connection() : m_Impl(new SAConnection()) {}
		Connection(API^ api) : m_Impl(new SAConnection()) {
			setAPI(api);
		}
		~Connection() {
			delete m_Impl;
		}
		void setAPI(API^ api) {
			try {
				m_Impl->setAPI(api->getAPI());
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Connect(String^ connStr, String^ usr, String^ pwd) {
			pin_ptr<const wchar_t> wConnStr = PtrToStringChars(connStr);
			pin_ptr<const wchar_t> wUsr = PtrToStringChars(usr);
			pin_ptr<const wchar_t> wPwd = PtrToStringChars(pwd);
			try {
				m_Impl->Connect((const wchar_t*)wConnStr, (const wchar_t*)wUsr, (const wchar_t*)wPwd);
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Connect(String^ connStr, String^ usr, String^ pwd, Client t) {
			pin_ptr<const wchar_t> wConnStr = PtrToStringChars(connStr);
			pin_ptr<const wchar_t> wUsr = PtrToStringChars(usr);
			pin_ptr<const wchar_t> wPwd = PtrToStringChars(pwd);
			try {
				m_Impl->Connect((const wchar_t*)wConnStr, (const wchar_t*)wUsr, (const wchar_t*)wPwd, ClientToInt(t));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		int ClientVersion() {
			try {
				return m_Impl->ClientVersion();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		int ServerVersion() {
			try {
				return m_Impl->ServerVersion();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		String^ ServerVersionString() {
			try {
				return gcnew String((const SAChar*)m_Impl->ServerVersionString());
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean isConnected() {
			return m_Impl->isConnected();
		}
		Boolean isAlive() {
			return m_Impl->isAlive();
		}
		void Disconnect() {
			try {
				m_Impl->Disconnect();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Destroy() {
			m_Impl->Destroy();
		}
		void Commit() {
			try {
				m_Impl->Commit();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Rollback() {
			try {
				m_Impl->Rollback();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void setIsolationLevel(IsolationLevel t) {
			SAIsolationLevel_t il = SA_LevelUnknown;
			switch (t)
			{
			case IsolationLevel::ReadCommitted:
				il = SA_ReadCommitted;
				break;
			case IsolationLevel::ReadUncommitted:
				il = SA_ReadUncommitted;
				break;
			case IsolationLevel::RepeatableRead:
				il = SA_RepeatableRead;
				break;
			case IsolationLevel::Serializable:
				il = SA_Serializable;
				break;
			case IsolationLevel::Snapshot:
				il = SA_Snapshot;
				break;
			}
			try {
				m_Impl->setIsolationLevel(il);
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		IsolationLevel IsolationLevel() {
			SAIsolationLevel_t il = m_Impl->IsolationLevel();
			switch (il)
			{
			case SA_ReadCommitted:
				return IsolationLevel::ReadCommitted;
			case SA_ReadUncommitted:
				return IsolationLevel::ReadUncommitted;
			case SA_RepeatableRead:
				return IsolationLevel::RepeatableRead;
			case SA_Serializable:
				return IsolationLevel::Serializable;
			case SA_Snapshot:
				return IsolationLevel::Snapshot;
			default:
				return IsolationLevel::Unknown;
			}
		}
		void setAutoCommit(AutoCommit t) {
			SAAutoCommit_t ac = SA_AutoCommitUnknown;
			switch (t)
			{
			case SQLAPI::AutoCommit::Off:
				ac = SA_AutoCommitOff;
				break;
			case SQLAPI::AutoCommit::On:
				ac = SA_AutoCommitOn;
				break;
			}
			try {
				m_Impl->setAutoCommit(ac);
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		AutoCommit AutoCommit() {
			SAAutoCommit_t ac = m_Impl->AutoCommit();
			switch (ac)
			{
			case SA_AutoCommitOff:
				return SQLAPI::AutoCommit::Off;
			case SA_AutoCommitOn:
				return SQLAPI::AutoCommit::On;
			default:
				return SQLAPI::AutoCommit::Unknown;
			}
		}
		void setOption(String^ opt, String^ val) {
			pin_ptr<const wchar_t> wOpt = PtrToStringChars(opt);
			pin_ptr<const wchar_t> wVal = PtrToStringChars(val);
			m_Impl->setOption((const wchar_t*)wOpt) = (const wchar_t*)wVal;
		}
		SAConnection* getConn() {
			return m_Impl;
		}
	protected:
		!Connection() {
			delete m_Impl;
		}
	private:
		SAConnection* m_Impl;
	};

	public enum class DataType { Unknown, Bool, Short, UShort, Int32, UInt32, Int64, UInt64, Double, Numeric, DateTime, Interval, String, Bytes, LongBinary, LongChar, BLob, CLob, Cursor, SpecificToDBMS };

	ref class Command;

	public ref class ValueRead {
	public:
		ValueRead(const SAValueRead& x) : val(x) { }
		Boolean isNull() {
			return val.isNull();
		}
		Boolean asBool() {
			return val.asBool();
		}
		Int16 asInt16() {
			return val.asShort();
		}
		UInt16 asUInt16() {
			return val.asUShort();
		}
		Int32 asInt32() {
			return val.asInt32();
		}
		UInt32 asUInt32() {
			return val.asUInt32();
		}
		Int64 asInt64() {
			return val.asInt64();
		}
		UInt64 asUInt64() {
			return val.asUInt64();
		}
		Double asDouble() {
			return val.asDouble();
		}
		String^ asString() {
			return gcnew String((const SAChar*)val.asString());
		}
		array<unsigned char>^ asBytes() {
			SAString sData = val.asBytes();
			if (sData.GetBinaryLength() > Int32::MaxValue)
				SAException::throwUserException(-1, _TSA("Data too long"));
			array<unsigned char>^ data = gcnew array<unsigned char>(Int32(sData.GetBinaryLength()));
			for (int i = 0; i < sData.GetBinaryLength(); ++i)
				data[i] = ((unsigned char*)(sData.GetBinaryData()))[i];
			return data;
		}
		Command^ asCursor();
		Boolean hasDate() {
			return val.DataType() == SA_dtDateTime && val.asDateTime().hasDate();
		}
		Boolean hasTime() {
			return val.DataType() == SA_dtDateTime && val.asDateTime().hasTime();
		}
		DateTime^ asDateTime() {
			SADateTime x = val.asDateTime();
			return gcnew DateTime(x.GetYear(), x.GetMonth(), x.GetDay(), x.GetHour(), x.GetMinute(), x.GetSecond(), x.Fraction() / 1000000);
		}
		DateTimeOffset^ asDateTimeOffset() {
			DateTimeOffset^ v = gcnew DateTimeOffset();
			DateTimeOffset::TryParse(asString(), *v);
			return v;
		}
		Decimal asNumeric() {
			Decimal^ v = gcnew Decimal(0.0);
			Decimal::TryParse(asString(), *v);
			return *v;
		}
		SQLAPI::DataType DataType() {
			return IntToDataType(val.DataType());
		}
	protected:
		SQLAPI::DataType IntToDataType(SADataType_t t) {
			switch (t)
			{
			case SA_dtBool:
				return DataType::Bool;
			case SA_dtShort:
				return DataType::Short;
			case SA_dtUShort:
				return DataType::UShort;
			case SA_dtInt32:
				return DataType::Int32;
			case SA_dtUInt32:
				return DataType::UInt32;
			case SA_dtInt64:
				return DataType::Int64;
			case SA_dtUInt64:
				return DataType::UInt64;
			case SA_dtDouble:
				return DataType::Double;
			case SA_dtNumeric:
				return DataType::Numeric;
			case SA_dtDateTime:
				return DataType::DateTime;
			case SA_dtInterval:
				return DataType::Interval;
			case SA_dtString:
				return DataType::String;
			case SA_dtBytes:
				return DataType::Bytes;
			case SA_dtLongBinary:
				return DataType::LongBinary;
			case SA_dtLongChar:
				return DataType::LongChar;
			case SA_dtBLob:
				return DataType::BLob;
			case SA_dtCLob:
				return DataType::CLob;
			case SA_dtCursor:
				return DataType::Cursor;
			case SA_dtSpecificToDBMS:
				return DataType::SpecificToDBMS;
			default:
				return DataType::Unknown;
			}
		}
		SADataType_t DataTypeToInt(SQLAPI::DataType t)
		{
			switch (t)
			{
			case DataType::Bool:
				return SA_dtBool;
			case DataType::Short:
				return SA_dtShort;
			case DataType::UShort:
				return SA_dtUShort;
			case DataType::Int32:
				return SA_dtInt32;
			case DataType::UInt32:
				return SA_dtUInt32;
			case DataType::Int64:
				return SA_dtInt64;
			case DataType::UInt64:
				return SA_dtUInt64;
			case DataType::Double:
				return SA_dtDouble;
			case DataType::Numeric:
				return SA_dtNumeric;
			case DataType::DateTime:
				return SA_dtDateTime;
			case DataType::Interval:
				return SA_dtInterval;
			case DataType::String:
				return SA_dtString;
			case DataType::Bytes:
				return SA_dtBytes;
			case DataType::LongBinary:
				return SA_dtLongBinary;
			case DataType::LongChar:
				return SA_dtLongChar;
			case DataType::BLob:
				return SA_dtBLob;
			case DataType::CLob:
				return SA_dtCLob;
			case DataType::Cursor:
				return SA_dtCursor;
			case DataType::SpecificToDBMS:
				return SA_dtSpecificToDBMS;
			default:
				return SA_dtUnknown;
			}
		}
	private:
		const SAValueRead& val;
	};

	public ref class Value : public ValueRead {
	public:
		Value(SAValue& x) : ValueRead(x), value(x) { }
		void setAsNull() {
			value.setAsNull();
		}
		void setAsDefault() {
			value.setAsDefault();
		}
		void setAsUnknown() {
			value.setAsUnknown();
		}
		Boolean isDefault() {
			return value.isDefault();
		}
		Boolean% setAsBool() {
			return value.setAsBool();
		}
		Int16% setAsShort() {
			return value.setAsShort();
		}
		UInt16% setAsUShort() {
			return value.setAsUShort();
		}
		Int32% setAsInt32() {
			return value.setAsInt32();
		}
		UInt32% setAsUInt32() {
			return value.setAsUInt32();
		}
		Int64% setAsInt64() {
			return value.setAsInt64();
		}
		UInt64% setAsUInt64() {
			return value.setAsUInt64();
		}
		Double% setAsDouble() {
			return value.setAsDouble();
		}
		void setAsDateTime(DateTime^ v) {
			value.setAsDateTime() = SADateTime(v->Year, v->Month, v->Day, v->Hour, v->Minute, v->Second, v->Millisecond * 1000000);
		}
		void setAsNumeric(Decimal v) {
			String^ sval = v.ToString();
			pin_ptr<const wchar_t> wsval = PtrToStringChars(sval);
			value.setAsNumeric() = SAString((const wchar_t*)wsval);
		}
		void setAsString(const String^ v) {
			copyString(value.setAsString(), v);
		}
		void setAsBytes(const array<unsigned char>^ v) {
			copyBytes(value.setAsBytes(), v);
		}
	private:
		void copyString(SAString& x, const String^ v) {
			pin_ptr<const wchar_t> wX = PtrToStringChars(v);
			x = (const wchar_t*)wX;
		}
		void copyBytes(SAString& x, const array<unsigned char>^ v) {
			unsigned char* szData = (unsigned char*)x.GetBinaryBuffer(v->Length);
			for (int i = 0; i < v->Length; ++i)
				szData[i] = v[i];
			x.ReleaseBinaryBuffer(v->Length);
		}
		SAValue& value;
	};

	public ref class Param : public Value {
	public:
		Param(SAParam& x) : Value(x), m_Impl(x) { }
		String^ Name() {
			return gcnew String((const wchar_t*)m_Impl.Name());
		}
		property SQLAPI::DataType DataType {
			SQLAPI::DataType get() {
				return IntToDataType(m_Impl.ParamType());
			}
			void set(SQLAPI::DataType v) {
				m_Impl.setParamType(DataTypeToInt(v));
			}
		}
		property Int32 NativeType {
			Int32 get() {
				return m_Impl.ParamNativeType();
			}
			void set(Int32 v) {
				m_Impl.setParamNativeType(v);
			}
		}
		property size_t Size {
			size_t get() {
				return m_Impl.ParamSize();
			}
			void set(size_t v) {
				m_Impl.setParamSize(v);
			}
		}
		property Int32 Precisison {
			Int32 get() {
				return m_Impl.ParamPrecision();
			}
			void set(Int32 v) {
				m_Impl.setParamPrecision(v);
			}
		}
		property Int32 Scale {
			Int32 get() {
				return m_Impl.ParamScale();
			}
			void set(Int32 v) {
				m_Impl.setParamScale(v);
			}
		}
		Boolean isInput() {
			return m_Impl.isInput();
		}
		Boolean isOutput() {
			return m_Impl.isOutput();
		}
		property SQLAPI::ParamDirType DirType {
			SQLAPI::ParamDirType get() {
				switch (m_Impl.ParamDirType())
				{
				case SA_ParamInputOutput:
					return ParamDirType::InputOutput;
				case SA_ParamOutput:
					return ParamDirType::Output;
				case SA_ParamReturn:
					return ParamDirType::Return;
				default:
					return ParamDirType::Input;
				}
			}
			void set(SQLAPI::ParamDirType v) {
				SAParamDirType_t t = SA_ParamInput;
				switch (v)
				{
				case SQLAPI::ParamDirType::InputOutput:
					t = SA_ParamInputOutput;
					break;
				case SQLAPI::ParamDirType::Output:
					t = SA_ParamOutput;
					break;
				case SQLAPI::ParamDirType::Return:
					t = SA_ParamReturn;
					break;
				default:
					t = SA_ParamInput;
					break;
				}
				m_Impl.setParamDirType(t);
			}
		}
		void setOption(String^ opt, String^ val) {
			pin_ptr<const wchar_t> wOpt = PtrToStringChars(opt);
			pin_ptr<const wchar_t> wVal = PtrToStringChars(val);
			m_Impl.setOption((const wchar_t*)wOpt) = (const wchar_t*)wVal;
		}
		void setAsBLob(BinaryReader^ reader, size_t nWriteSize) {
			void* voidPtr = GCHandle::ToIntPtr(GCHandle::Alloc(reader)).ToPointer();
			m_Impl.setAsBLob(FromBinaryReaderWriter, nWriteSize, voidPtr);
		}
		void setAsCLob(BinaryReader^ reader, size_t nWriteSize) {
			void* voidPtr = GCHandle::ToIntPtr(GCHandle::Alloc(reader)).ToPointer();
			m_Impl.setAsCLob(FromBinaryReaderWriter, nWriteSize, voidPtr);
		}
		void setAsLongBinary(BinaryReader^ reader, size_t nWriteSize) {
			void* voidPtr = GCHandle::ToIntPtr(GCHandle::Alloc(reader)).ToPointer();
			m_Impl.setAsLongBinary(FromBinaryReaderWriter, nWriteSize, voidPtr);
		}
		void setAsLongChar(BinaryReader^ reader, size_t nWriteSize) {
			void* voidPtr = GCHandle::ToIntPtr(GCHandle::Alloc(reader)).ToPointer();
			m_Impl.setAsLongChar(FromBinaryReaderWriter, nWriteSize, voidPtr);
		}
	private:
		SAParam& m_Impl;
	};

	public ref class Field : public ValueRead {
	public:
		Field(SAField& x) : ValueRead(x), m_Impl(x) { }
		String^ Name() {
			return gcnew String((const wchar_t*)m_Impl.Name());
		}
		Int32 Precision() {
			return m_Impl.FieldPrecision();
		}
		Int32 Scale() {
			return m_Impl.FieldScale();
		}
		Int32 NativeType() {
			return m_Impl.FieldNativeType();
		}
		Int32 Pos() {
			return m_Impl.Pos();
		}
		Boolean isRequired() {
			return m_Impl.isFieldRequired();
		}
		property size_t Size {
			size_t get() {
				return m_Impl.FieldSize();
			}
			void set(size_t v) {
				m_Impl.setFieldSize(Int32(v));
			}
		}
		property SQLAPI::DataType DataType {
			SQLAPI::DataType get() {
				return IntToDataType(m_Impl.FieldType());
			}
			void set(SQLAPI::DataType v) {
				m_Impl.setFieldType(DataTypeToInt(v));
			}
		}
		void setOption(String^ opt, String^ val) {
			pin_ptr<const wchar_t> wOpt = PtrToStringChars(opt);
			pin_ptr<const wchar_t> wVal = PtrToStringChars(val);
			m_Impl.setOption((const wchar_t*)wOpt) = (const wchar_t*)wVal;
		}
		void setManualReader() {
			m_Impl.setLongOrLobReaderMode(SALongOrLobReaderModes_t::SA_LongOrLobReaderManual);
		}
		void ReadLongOrLob(BinaryWriter^ writer, size_t nReaderWantedSize) {			 
			void* voidPtr = GCHandle::ToIntPtr(GCHandle::Alloc(writer)).ToPointer();
			m_Impl.ReadLongOrLob(IntoBinaryWriterReader, nReaderWantedSize, voidPtr);
			GCHandle h = GCHandle::FromIntPtr(IntPtr(voidPtr));
			h.Free();
		}
	private:
		SAField& m_Impl;
	};

	public ref class Command {
	public:
		Command() : m_Impl(new SACommand()), autoDelete(true) {}
		Command(Connection^ conn) : m_Impl(new SACommand()), autoDelete(true) {
			setConnection(conn);
		}
		Command(Connection^ conn, String^ cmd) : m_Impl(new SACommand()), autoDelete(true) {
			setConnection(conn);
			setCommandText(cmd);
		}
		Command(SACommand* x) : m_Impl(x), autoDelete(false) {}
		~Command() {
			if (autoDelete)
				delete m_Impl;
		}
		void setConnection(Connection^ conn) {
			m_Impl->setConnection(conn->getConn());
		}
		void setCommandText(String^ cmd) {
			pin_ptr<const wchar_t> wCmd = PtrToStringChars(cmd);
			m_Impl->setCommandText(wCmd);
		}
		void setCommandTextRaw(String^ cmd) {
			pin_ptr<const wchar_t> wCmd = PtrToStringChars(cmd);
			m_Impl->setCommandText(wCmd, SA_CmdSQLStmtRaw);
		}
		void Execute() {
			try {
				m_Impl->Execute();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void UnExecute() {
			try {
				m_Impl->UnExecute();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Close() {
			try {
				m_Impl->Close();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void Destroy() {
			m_Impl->Destroy();
		}
		Int32 ParamCount() {
			try {
				return m_Impl->ParamCount();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		SQLAPI::Param^ ParamByIndex(int i) {
			try {
				return gcnew SQLAPI::Param(m_Impl->ParamByIndex(i));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		SQLAPI::Param^ Param(int i) {
			try {
				return gcnew SQLAPI::Param(m_Impl->Param(i));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		SQLAPI::Param^ Param(String^ name) {
			pin_ptr<const wchar_t> wName = PtrToStringChars(name);
			try {
				return gcnew SQLAPI::Param(m_Impl->Param((const wchar_t*)wName));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean isResultSet() {
			return m_Impl->isResultSet();
		}
		UInt64 RowsAffected() {
			return m_Impl->RowsAffected();
		}
		Boolean FetchNext() {
			try {
				return m_Impl->FetchNext();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean FeFetchPriortchFirst() {
			try {
				return m_Impl->FetchPrior();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean FetchFirst() {
			try {
				return m_Impl->FetchFirst();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean FetchLast() {
			try {
				return m_Impl->FetchLast();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Boolean FetchPos(Int32 offset, Boolean relative) {
			try {
				return m_Impl->FetchPos(offset, relative);
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		Int32 FieldCount() {
			try {
				return m_Impl->FieldCount();
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		SQLAPI::Field^ Field(Int32 i) {
			try {
				return gcnew SQLAPI::Field(m_Impl->Field(i));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		property SQLAPI::Field^ default[int] {
			SQLAPI::Field^ get(int i) {
				return gcnew SQLAPI::Field(m_Impl->Field(i));
			}
		}
			bool FieldExists(String^ name) {
			pin_ptr<const wchar_t> wName = PtrToStringChars(name);
			try {
				return m_Impl->FieldExists((const wchar_t*)wName);
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		SQLAPI::Field^ Field(String^ name) {
			pin_ptr<const wchar_t> wName = PtrToStringChars(name);
			try {
				return gcnew SQLAPI::Field(m_Impl->Field((const wchar_t*)wName));
			}
			catch (SAException& x) {
				throw gcnew Exception(x);
			}
		}
		void setOption(String^ opt, String^ val) {
			pin_ptr<const wchar_t> wOpt = PtrToStringChars(opt);
			pin_ptr<const wchar_t> wVal = PtrToStringChars(val);
			m_Impl->setOption((const wchar_t*)wOpt) = (const wchar_t*)wVal;			
		}
	protected:
		!Command() {
			if (autoDelete)
				delete m_Impl;
		}
	private:
		bool autoDelete;
		SACommand* m_Impl;
	};

	Command^ ValueRead::asCursor() {
		return gcnew Command(val.asCursor());
	}
}
// flags: o1
// File-backed record reader (inferred name f104FileRd_0097A435; "tFileRd" in older notes):
// a cGZPersistDBSerialRecord_0097A435 at +4 behind a file-record interface at +0, two
// embedded cRZFile objects (+0x48 reader, +0xC8 temp file) and a state dword
// at +0x148. Constructor 0x00979985, destructor 0x00979761, scalar deleting
// destructor 0x009799E5 (compiler generated), Open 0x0097A435.
// (cGZPersistDBSerialRecord_0097A435 declarations below copied from GZPersistDBRecord2.cpp)
// cGZPersistDBSerialRecord_0097A435: a database record read and written as a typed
// stream (primary vtable 0x00AD7CF0 in its subclasses). Multi-byte integers
// are stored little-endian unless the record was opened big-endian; floats
// are never swapped. The record is also a cRZOStream_0097A435 (+0x1C) and a cRZIStream_0097A435
// (+0x2C) and shares cGZPersistDBRecord's reference count. Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here.
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cGZPersistDBRecord.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZSerializable.h"

class cRZOStream_0097A435 : public cIGZOStream
{
public:
	cRZOStream_0097A435(bool useLittleEndian);
	virtual ~cRZOStream_0097A435();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool SetSint8(int8_t value);
	virtual bool SetUint8(uint8_t value);
	virtual bool SetSint16(int16_t value);
	virtual bool SetUint16(uint16_t value);
	virtual bool SetSint32(int32_t value);
	virtual bool SetUint32(uint32_t value);
	virtual bool SetSint64(int64_t value);
	virtual bool SetUint64(uint64_t value);
	virtual bool SetFloat32(float value);
	virtual bool SetFloat64(double value);
	virtual bool SetRZCharStr(const char *str);
	virtual bool SetGZStr(const cIGZString &str);
	virtual bool SetGZSerializable(const cIGZSerializable &data);
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();

	virtual bool Init(bool useLittleEndian);
	virtual bool Shutdown();

protected:
	void EncodeStringLength_0097A435(uint32_t length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

class cRZIStream_0097A435 : public cIGZIStream
{
public:
	cRZIStream_0097A435(bool useLittleEndian);
	virtual ~cRZIStream_0097A435();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual bool GetSint8(int8_t &out);
	virtual bool GetUint8(uint8_t &out);
	virtual bool GetSint16(int16_t &out);
	virtual bool GetUint16(uint16_t &out);
	virtual bool GetSint32(int32_t &out);
	virtual bool GetUint32(uint32_t &out);
	virtual bool GetSint64(int64_t &out);
	virtual bool GetUint64(uint64_t &out);
	virtual bool GetFloat32(float &out);
	virtual bool GetFloat64(double &out);
	virtual bool GetRZCharStr(char *buffer, uint32_t size);
	virtual bool GetGZStr(cIGZString &out);
	virtual bool GetGZSerializable(cIGZSerializable &out);
	virtual void SetUserData(cIGZVariant *data);
	virtual cIGZVariant *GetUserData();

	virtual bool Init(bool useLittleEndian);
	virtual bool Shutdown();

protected:
	void DecodeStringLength_0097A435(uint32_t &length);

	uint32_t refCount;
	bool useLittleEndian;
	cRZAutoRefCount<cIGZVariant> userData;
};

class cGZPersistDBSerialRecord_0097A435 :
	public cIGZPersistDBSerialRecord,
	public cGZPersistDBRecord,
	public cRZOStream_0097A435,
	public cRZIStream_0097A435
{
public:
	cGZPersistDBSerialRecord_0097A435(cGZPersistResourceKey const &key, cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x00975CB5
	cGZPersistDBSerialRecord_0097A435(cIGZPersistDBSegment *segment, bool useLittleEndian);   // 0x009761C4
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord();
	virtual bool SetRZCharStr(const char *str);   // 0x00976A6E (cRZOStream_0097A435 slot)
	virtual bool SetGZStr(const cIGZString &str);     // 0x00975B6B
	virtual bool SetVoid(const void *buffer, uint32_t size);   // 0x00975C10
	virtual bool GetGZStr(cIGZString &out);           // 0x00975B9A
	virtual bool Skip(uint32_t bytes);                // 0x00975C34
	virtual bool GetError() const;                    // 0x0094A5EA
	virtual bool GetVoid(void *buffer, uint32_t size);   // 0x00975C08

	virtual bool GetFieldUint8(uint8_t &value);
	virtual bool GetFieldUint8(uint8_t *array, uint32_t length);
	virtual bool GetFieldSint8(int8_t &value);
	virtual bool GetFieldSint8(int8_t *array, uint32_t length);
	virtual bool GetFieldUint16(uint16_t &value);
	virtual bool GetFieldUint16(uint16_t *array, uint32_t length);
	virtual bool GetFieldSint16(int16_t &value);
	virtual bool GetFieldSint16(int16_t *array, uint32_t length);
	virtual bool GetFieldUint32(uint32_t &value);
	virtual bool GetFieldUint32(uint32_t *array, uint32_t length);
	virtual bool GetFieldSint32(int32_t &value);
	virtual bool GetFieldSint32(int32_t *array, uint32_t length);
	virtual bool GetFieldUint64(uint64_t &value);
	virtual bool GetFieldUint64(uint64_t *array, uint32_t length);
	virtual bool GetFieldSint64(int64_t &value);
	virtual bool GetFieldSint64(int64_t *array, uint32_t length);
	virtual bool GetFieldFloat32(float &value);
	virtual bool GetFieldFloat32(float *array, uint32_t length);
	virtual bool GetFieldFloat64(double &value);
	virtual bool GetFieldFloat64(double *array, uint32_t length);
	virtual bool GetFieldString(cIGZString &string);
	virtual bool GetFieldResKey(cGZPersistResourceKey &key);
	virtual bool GetFieldVariant(cIGZVariant **outPtr);
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;

	virtual bool SetFieldUint8(uint8_t value);
	virtual bool SetFieldUint8(uint8_t const *array, uint32_t length);
	virtual bool SetFieldSint8(int8_t value);
	virtual bool SetFieldSint8(int8_t const *array, uint32_t length);
	virtual bool SetFieldUint16(uint16_t value);
	virtual bool SetFieldUint16(uint16_t const *array, uint32_t length);
	virtual bool SetFieldSint16(int16_t value);
	virtual bool SetFieldSint16(int16_t const *array, uint32_t length);
	virtual bool SetFieldUint32(uint32_t value);
	virtual bool SetFieldUint32(uint32_t const *array, uint32_t length);
	virtual bool SetFieldSint32(int32_t value);
	virtual bool SetFieldSint32(int32_t const *array, uint32_t length);
	virtual bool SetFieldUint64(uint64_t value);
	virtual bool SetFieldUint64(uint64_t const *array, uint32_t length);
	virtual bool SetFieldSint64(int64_t value);
	virtual bool SetFieldSint64(int64_t const *array, uint32_t length);
	virtual bool SetFieldFloat32(float value);
	virtual bool SetFieldFloat32(float const *array, uint32_t length);
	virtual bool SetFieldFloat64(double value);
	virtual bool SetFieldFloat64(double const *array, uint32_t length);
	virtual bool SetFieldString(cIGZString const &string);
	virtual bool SetFieldResKey(cGZPersistResourceKey const &key);
	virtual bool SetFieldVariant(cIGZVariant const *variant);
	virtual bool SetFieldVoid(void const *data, uint32_t length) = 0;

protected:
	bool useLittleEndian;   // +0x3C
};

// cRZFile stand-in (only its constructor and destructor are bound here)
class f104File_0097A435 : public cIGZFile
{
public:
	f104File_0097A435();                     // 0x00918B96 (cRZFile default constructor)
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Open(uint32_t accessFlags, uint32_t createMode, uint32_t shareFlags);
	virtual bool IsOpen() const;
	virtual bool Close();
	virtual uint32_t Position();
	virtual uint32_t Length();
	virtual bool SetLength(uint32_t length);
	virtual uint32_t SeekToBegin();
	virtual uint32_t SeekToEnd();
	virtual uint32_t SeekToRelativePosition(int32_t offset);
	virtual uint32_t SeekToPosition(int32_t position);
	virtual uint32_t Seek(int32_t offset, int32_t mode);
	virtual bool Read(void *data, uint32_t byteCount);
	virtual bool ReadWithCount(void *data, uint32_t &byteCount);
	virtual bool Write(const void *data, uint32_t byteCount);
	virtual bool WriteWithCount(const void *data, uint32_t &byteCount);
	virtual bool Flush();
	virtual bool Remove();
	virtual bool Rename(const cIGZString &newName);
	virtual bool Exists();
	virtual bool Copy(const cIGZString &srcName, bool overwrite);
	virtual bool Copy(const cIGZFile &srcFile, bool overwrite);
	virtual void GetPath(cIGZString &path) const;
	virtual const cIGZString &GetPath() const;
	virtual const char *GetPathCStr() const;
	virtual void SetPath(const cIGZString &path);
	virtual void SetPath(const char *path);
	virtual bool GetOpenModes(uint32_t &accessFlags, uint32_t &createMode, uint32_t &shareFlags);
	virtual void GetBuffering(uint32_t &readBufferSize, uint32_t &writeBufferSize);
	virtual bool SetBuffering(uint32_t readBufferSize, uint32_t writeBufferSize);
	virtual ~f104File_0097A435();            // 0x00918C70
	char data[0x7C];
};

bool __cdecl f104MakeTemp_0097A435(cIGZString &name, const cIGZString *suffix);   // 0x0091A497

// the file-record interface at +0 (vtable 0x00AD9270 in the reader); the
// methods shared with the record interfaces carry their names
class f104RdIface_0097A435
{
public:
	virtual bool QueryInterface(uint32_t iid, void **outPtr) = 0;
	virtual uint32_t AddRef() = 0;
	virtual uint32_t Release() = 0;
	virtual uint32_t GetSize_0097A435() = 0;
	virtual bool GetFieldVoid(void *data, uint32_t length) = 0;
	virtual bool SetFieldVoid(const void *data, uint32_t length) = 0;
	virtual uint32_t V06_0097A435(uint32_t a, uint32_t b) = 0;
	virtual uint32_t V07_0097A435(uint32_t a, uint32_t b) = 0;
	virtual bool V08_0097A435(uint32_t *out) = 0;
	virtual bool V09_0097A435(uint32_t a, uint32_t b) = 0;
	virtual void Flush() = 0;
	virtual bool V11_0097A435(cIGZString **out) = 0;
	virtual bool V12_0097A435(cIGZString **out) = 0;
	virtual bool V13_0097A435(cIGZString **out) = 0;
	virtual bool V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode) = 0;
	virtual bool V15_0097A435() = 0;
	virtual bool V16_0097A435() = 0;
};

class f104FileRd_0097A435 : public f104RdIface_0097A435, public cGZPersistDBSerialRecord_0097A435
{
public:
	f104FileRd_0097A435(cIGZPersistDBSegment *segment);   // 0x00979985
	virtual ~f104FileRd_0097A435();                        // 0x00979761

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097948A
	virtual uint32_t AddRef();                                   // 0x009794AC
	virtual uint32_t Release();                                  // 0x009794B4
	virtual uint32_t GetSize_0097A435();                                  // 0x0097954B
	virtual bool GetFieldVoid(void *data, uint32_t length);      // 0x0097956F
	virtual bool SetFieldVoid(const void *data, uint32_t length);   // 0x0097959A
	virtual uint32_t V06_0097A435(uint32_t a, uint32_t b);                // 0x009795CC
	virtual uint32_t V07_0097A435(uint32_t a, uint32_t b);                // 0x009795FE
	virtual bool V08_0097A435(uint32_t *out);                             // 0x00979698
	virtual bool V09_0097A435(uint32_t a, uint32_t b);                    // 0x009796BC
	virtual void Flush();                                        // 0x00979630
	virtual bool V11_0097A435(cIGZString **out);                                          // 0x0097A558
	virtual bool V12_0097A435(cIGZString **out);                                          // 0x0097A59C
	virtual bool V13_0097A435(cIGZString **out);                                          // 0x0097A616
	virtual bool V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode);   // Open 0x0097A435
	virtual bool V15_0097A435();                                          // 0x009794BC
	virtual bool V16_0097A435();                                          // 0x009794FD

	virtual bool SetSize(uint32_t size);                         // 0x0093878E (stub)
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord();         // 0x009797CA
	virtual bool GetRZCharStr(char *buffer, uint32_t size);      // 0x0093877E (stub)
	virtual uint32_t GetPosition();                              // 0x0097955D (this = +4)
	virtual bool SeekAbsolute(uint32_t position);                // 0x00979648
	virtual bool SeekRelative(int32_t offset);                   // 0x00979670

protected:
	bool isOpen;         // +0x44
	f104File_0097A435 reader;     // +0x48
	f104File_0097A435 temp;       // +0xC8
	uint32_t state;      // +0x148
};

#pragma code_seg(".text$0097A435")
bool f104FileRd_0097A435::V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode)
{
	state = mode;
	if (mode == 1)
		accessFlags = 1;
	else if (mode == 2 || mode == 3)
		accessFlags = 2;
	if (isOpen)
		return false;
	cIGZFile *f = &reader;
	f->SetPath(*path);
	f->SetBuffering(0x1000, 0x1000);
	if (state == 2)
	{
		cRZString tmp;
		if (!f104MakeTemp_0097A435(tmp, 0))
			return false;
		cIGZFile *t = &temp;
		t->SetPath(tmp);
		if (!t->Copy(*f, true))
			return false;
	}
	bool ok;
	switch (state)
	{
	case 1:
		ok = f->Open(1, 2, 1);
		break;
	case 2:
		ok = f->Open(2, 4, 1);
		break;
	case 3:
		ok = f->Open(2, 0, 1);
		break;
	default:
		V16_0097A435();
		return false;
	}
	if (!ok)
	{
		V16_0097A435();
		return false;
	}
	key.type = loc->type;
	key.group = loc->group;
	key.instance = loc->instance;
	isOpen = true;
	return true;
}






#pragma code_seg()
// submitted: e2-a; model claude-fable-5-2

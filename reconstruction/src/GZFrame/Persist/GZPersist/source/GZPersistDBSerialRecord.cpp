// flags: o1
// cGZPersistDBSerialRecord: a database record read and written as a typed
// stream (primary vtable 0x00AD7CF0 in its subclasses). Multi-byte integers
// are stored little-endian unless the record was opened big-endian; floats
// are never swapped. The record is also a cRZOStream (+0x1C) and a cRZIStream
// (+0x2C) and shares cGZPersistDBRecord's reference count. Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here.
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "sc4_asm.h"
#include "cIGZString.h"
#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cRZIStream.h"
#include "cRZOStream.h"
#include "cGZPersistDBSerialRecord.h"

uint64_t __stdcall RZSwap64(uint64_t value);

class cIGZPersistDBSegment;

// (Sint8/16/32/64 share the Uint bodies, folded by the linker)

#pragma code_seg(".text$00975A17")
bool cGZPersistDBSerialRecord::QueryInterface(uint32_t iid, void **outPtr)
{
	switch (iid)
	{
	default:
		return cGZPersistDBRecord::QueryInterface(iid, outPtr);
	case 0xC56B8F08:   // GZIID_cIGZPersistDBSerialRecord
		*outPtr = static_cast<cIGZPersistDBSerialRecord *>(this);
		break;
	case 0xC51B11CB:   // GZIID_cIGZOStream
		*outPtr = static_cast<cIGZOStream *>(this);
		break;
	case 0x051B11BD:   // GZIID_cIGZIStream
		*outPtr = static_cast<cIGZIStream *>(this);
		break;
	}
	AddRef();
	return true;
}

#pragma code_seg(".text$00975A67")
uint32_t cGZPersistDBSerialRecord::AddRef()
{
	return ++cGZPersistDBRecord::refCount;
}

#pragma code_seg(".text$00975A70")
uint32_t cGZPersistDBSerialRecord::Release()
{
	return cGZPersistDBRecord::Release();
}

#pragma code_seg(".text$00975A86")
bool cGZPersistDBSerialRecord::GetFieldFloat32(float &value)
{
	return GetFieldVoid(&value, sizeof(value));
}

#pragma code_seg(".text$00975A94")
bool cGZPersistDBSerialRecord::GetFieldFloat32(float *array, uint32_t length)
{
	return GetFieldVoid(array, length * sizeof(float));
}

#pragma code_seg(".text$00975AA8")
bool cGZPersistDBSerialRecord::GetFieldFloat64(double &value)
{
	return GetFieldVoid(&value, sizeof(value));
}

#pragma code_seg(".text$00975AB6")
bool cGZPersistDBSerialRecord::GetFieldFloat64(double *array, uint32_t length)
{
	return GetFieldVoid(array, length * sizeof(double));
}

#pragma code_seg(".text$00975ACA")
bool cGZPersistDBSerialRecord::GetFieldResKey(cGZPersistResourceKey &key)
{
	if (!GetFieldUint32(key.type))
		return false;
	if (!GetFieldUint32(key.group))
		return false;
	return GetFieldUint32(key.instance);
}

#pragma code_seg(".text$00975B19")
bool cGZPersistDBSerialRecord::SetFieldFloat32(float value)
{
	return SetFieldVoid(&value, sizeof(value));
}

#pragma code_seg(".text$00975B2B")
bool cGZPersistDBSerialRecord::SetFieldFloat32(float const *array, uint32_t length)
{
	return SetFieldVoid(array, length * sizeof(float));
}

#pragma code_seg(".text$00975B42")
bool cGZPersistDBSerialRecord::SetFieldFloat64(double value)
{
	return SetFieldVoid(&value, sizeof(value));
}

#pragma code_seg(".text$00975B54")
bool cGZPersistDBSerialRecord::SetFieldFloat64(double const *array, uint32_t length)
{
	return SetFieldVoid(array, length * sizeof(double));
}

#pragma code_seg(".text$00975BB5")
bool cGZPersistDBSerialRecord::SetFieldResKey(cGZPersistResourceKey const &key)
{
	if (!SetFieldUint32(key.type))
		return false;
	if (!SetFieldUint32(key.group))
		return false;
	return SetFieldUint32(key.instance);
}

#pragma code_seg(".text$00975D13")
bool cGZPersistDBSerialRecord::GetFieldUint16(uint16_t &value)
{
	bool result = GetFieldVoid(&value, sizeof(value));
	if (!useLittleEndian)
		value = RZSwap16(value);
	return result;
}

#pragma code_seg(".text$00975D4C")
bool cGZPersistDBSerialRecord::GetFieldUint16(uint16_t *array, uint32_t length)
{
	bool result = GetFieldVoid(array, length * sizeof(uint16_t));
	if (!useLittleEndian)
	{
		for (uint32_t i = 0; i < length; i++)
			array[i] = RZSwap16(array[i]);
	}
	return result;
}

#pragma code_seg(".text$00975D9A")
bool cGZPersistDBSerialRecord::GetFieldUint32(uint32_t *array, uint32_t length)
{
	bool result = GetFieldVoid(array, length * sizeof(uint32_t));
	if (!useLittleEndian)
	{
		for (uint32_t i = 0; i < length; i++)
			array[i] = RZSwap32(array[i]);
	}
	return result;
}

#pragma code_seg(".text$00975DE5")
bool cGZPersistDBSerialRecord::GetFieldUint32(uint32_t &value)
{
	bool result = GetFieldVoid(&value, sizeof(value));
	if (!useLittleEndian)
		value = RZSwap32(value);
	return result;
}

#pragma code_seg(".text$00975E19")
bool cGZPersistDBSerialRecord::GetFieldUint64(uint64_t &value)
{
	bool result = GetFieldVoid(&value, sizeof(value));
	if (!useLittleEndian)
		value = RZSwap64(value);
	return result;
}

#pragma code_seg(".text$00975E49")
bool cGZPersistDBSerialRecord::GetFieldUint64(uint64_t *array, uint32_t length)
{
	bool result = GetFieldVoid(array, length * sizeof(uint64_t));
	if (!useLittleEndian)
	{
		for (uint32_t i = 0; i < length; i++)
			array[i] = RZSwap64(array[i]);
	}
	return result;
}

#pragma code_seg(".text$00975E97")
bool cGZPersistDBSerialRecord::SetFieldUint16(uint16_t value)
{
	value = useLittleEndian ? value : RZSwap16(value);
	return SetFieldVoid(&value, sizeof(value));
}

// (big-endian data is swapped into a copy: on the stack for up to 256
// elements, else on the heap)
#pragma code_seg(".text$00975ED0")
bool cGZPersistDBSerialRecord::SetFieldUint16(uint16_t const *array, uint32_t length)
{
	if (useLittleEndian)
		return SetFieldVoid(array, length * sizeof(uint16_t));

	uint16_t stackBuffer[256];
	uint16_t *heapBuffer = length > 256 ? new uint16_t[length] : 0;
	uint16_t *buffer = heapBuffer ? heapBuffer : stackBuffer;
	for (uint32_t i = 0; i < length; i++)
		buffer[i] = RZSwap16(array[i]);
	bool result = SetFieldVoid(buffer, length * sizeof(uint16_t));
	delete[] heapBuffer;
	return result;
}

#pragma code_seg(".text$00975F74")
bool cGZPersistDBSerialRecord::SetFieldUint32(uint32_t value)
{
	value = useLittleEndian ? value : RZSwap32(value);
	return SetFieldVoid(&value, sizeof(value));
}

#pragma code_seg(".text$00975FA4")
bool cGZPersistDBSerialRecord::SetFieldUint32(uint32_t const *array, uint32_t length)
{
	if (useLittleEndian)
		return SetFieldVoid(array, length * sizeof(uint32_t));

	uint32_t stackBuffer[256];
	uint32_t *heapBuffer = length > 256 ? new uint32_t[length] : 0;
	uint32_t *buffer = heapBuffer ? heapBuffer : stackBuffer;
	for (uint32_t i = 0; i < length; i++)
		buffer[i] = RZSwap32(array[i]);
	bool result = SetFieldVoid(buffer, length * sizeof(uint32_t));
	delete[] heapBuffer;
	return result;
}

#pragma code_seg(".text$00976049")
bool cGZPersistDBSerialRecord::SetFieldUint64(uint64_t value)
{
	uint64_t data;
	if (useLittleEndian)
		data = value;
	else
		data = RZSwap64(value);
	return SetFieldVoid(&data, sizeof(data));
}

#pragma code_seg(".text$0097608B")
bool cGZPersistDBSerialRecord::SetFieldUint64(uint64_t const *array, uint32_t length)
{
	if (useLittleEndian)
		return SetFieldVoid(array, length * sizeof(uint64_t));

	uint64_t stackBuffer[256];
	uint64_t *heapBuffer = length > 256 ? new uint64_t[length] : 0;
	uint64_t *buffer = heapBuffer ? heapBuffer : stackBuffer;
	for (uint32_t i = 0; i < length; i++)
		buffer[i] = RZSwap64(array[i]);
	bool result = SetFieldVoid(buffer, length * sizeof(uint64_t));
	delete[] heapBuffer;
	return result;
}

// (the length first, then the characters)
#pragma code_seg(".text$00976139")
bool cGZPersistDBSerialRecord::SetFieldString(cIGZString const &string)
{
	uint32_t length = string.Strlen();
	if (SetFieldUint32(length))
		return SetFieldVoid(string.Data(), length);
	return false;
}

#pragma code_seg()

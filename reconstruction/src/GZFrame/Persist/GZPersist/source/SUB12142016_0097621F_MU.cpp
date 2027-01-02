// flags: o1
// stream (primary vtable 0x00AD7CF0 in its subclasses). Multi-byte integers
// are stored little-endian unless the record was opened big-endian; floats
// are never swapped. The record is also a cRZOStream (+0x1C) and a cRZIStream
// (+0x2C) and shares cGZPersistDBRecord's reference count. Layout and method
// set follow Scion; methods Scion's sources reproduce exactly are linked from
// Scion and only declared here.
#include <string>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cIGZVariant.h"
#include "cRZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBRecord.h"
#include "cGZPersistDBRecord.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZSerializable.h"
#include "cRZIStream.h"
#include "cRZOStream.h"
#include "cGZPersistDBSerialRecord.h"

// cGZPersistDBSerialRecord Get/SetFieldVariant (stream type ids differ from cIGZVariant::Type)

class f110VarStub_0097621F
{
public:
	f110VarStub_0097621F();   // 0x009166D4 (cRZVariant constructor)
	uint32_t data[5];
};

#define SCALAR_CASE_0097621F(id, getter, ctype, setter) \
	case id: \
	{ \
		uint32_t v; \
		ok = getter(*(ctype *)&v); \
		if (ok) \
			variant->setter(v); \
		break; \
	}

#define ARRAY_CASE_0097621F(id, ctype, gtype, getter, setter) \
	case id: \
	{ \
		if (!GetFieldUint32(count)) \
		{ \
			ok = false; \
			break; \
		} \
		ctype stackBuf[0x80]; \
		ctype *heap = count > 0x80 ? new ctype[count] : 0; \
		ctype *buf = heap ? heap : stackBuf; \
		ok = getter((gtype *)buf, count); \
		variant->setter(buf, count); \
		delete[] heap; \
		break; \
	}

#pragma code_seg(".text$0097621F")
bool cGZPersistDBSerialRecord::GetFieldVariant(cIGZVariant **outPtr)
{
	uint32_t count = 0;
	uint32_t type;
	if (!GetFieldUint32(type))
		return false;
	cIGZVariant *variant = (cIGZVariant *)new f110VarStub_0097621F;
	variant->AddRef();
	bool ok;
	switch (type)
	{
	case 0:
		ok = true;
		break;
	case 11:
	{
		bool b;
		ok = GetFieldUint8(*(uint8_t *)&b);
		if (ok)
			variant->SetValBool(b != 0);
		break;
	}
	SCALAR_CASE_0097621F(1, GetFieldUint8, uint8_t, SetValUint8)
	SCALAR_CASE_0097621F(5, GetFieldSint8, int8_t, SetValSint8)
	SCALAR_CASE_0097621F(2, GetFieldUint16, uint16_t, SetValUint16)
	SCALAR_CASE_0097621F(6, GetFieldSint16, int16_t, SetValSint16)
	SCALAR_CASE_0097621F(3, GetFieldUint32, uint32_t, SetValUint32)
	SCALAR_CASE_0097621F(7, GetFieldSint32, int32_t, SetValSint32)
	case 4:
	{
		uint64_t v;
		ok = GetFieldUint64(v);
		if (ok)
			variant->SetValUint64(v);
		break;
	}
	case 8:
	{
		int64_t v;
		ok = GetFieldSint64(v);
		if (ok)
			variant->SetValSint64(v);
		break;
	}
	case 9:
	{
		float v;
		ok = GetFieldFloat32(v);
		if (ok)
			variant->SetValFloat32(v);
		break;
	}
	case 10:
	{
		double v;
		ok = GetFieldFloat64(v);
		if (ok)
			variant->SetValFloat64(v);
		break;
	}
	SCALAR_CASE_0097621F(12, GetFieldUint8, uint8_t, SetValRZChar)
	case 0x8000:
	{
		if (!GetFieldUint32(count))
		{
			ok = false;
			break;
		}
		uint8_t stackBuf[0x80];
		uint8_t *heap = count > 0x80 ? new uint8_t[count] : 0;
		uint8_t *buf = heap ? heap : stackBuf;
		ok = GetFieldVoid(buf, count);
		variant->RefVoid(buf, count);
		delete[] heap;
		break;
	}
	ARRAY_CASE_0097621F(0x800B, bool, uint8_t, GetFieldUint8, RefBool)
	ARRAY_CASE_0097621F(0x8001, uint8_t, uint8_t, GetFieldUint8, RefUint8)
	ARRAY_CASE_0097621F(0x8005, int8_t, int8_t, GetFieldSint8, RefSint8)
	ARRAY_CASE_0097621F(0x8002, uint16_t, uint16_t, GetFieldUint16, RefUint16)
	ARRAY_CASE_0097621F(0x8006, int16_t, int16_t, GetFieldSint16, RefSint16)
	ARRAY_CASE_0097621F(0x8003, uint32_t, uint32_t, GetFieldUint32, RefUint32)
	ARRAY_CASE_0097621F(0x8007, int32_t, int32_t, GetFieldSint32, RefSint32)
	ARRAY_CASE_0097621F(0x8004, uint64_t, uint64_t, GetFieldUint64, RefUint64)
	ARRAY_CASE_0097621F(0x8008, int64_t, int64_t, GetFieldSint64, RefSint64)
	ARRAY_CASE_0097621F(0x8009, float, float, GetFieldFloat32, RefFloat32)
	ARRAY_CASE_0097621F(0x800A, double, double, GetFieldFloat64, RefFloat64)
	ARRAY_CASE_0097621F(0x8011, char, uint8_t, GetFieldUint8, RefChar)
	ARRAY_CASE_0097621F(0x8010, uint16_t, uint16_t, GetFieldUint16, RefRZUnicodeChar)
	case 0x800C:
	{
		cRZString str;
		ok = GetFieldString(str);
		variant->RefRZChar((char *)str.data(), str.size());
		break;
	}
	default:
		variant->Release();
		return false;
	}
	if (ok)
	{
		*outPtr = variant;
		return true;
	}
	variant->Release();
	return false;
}
#pragma code_seg()

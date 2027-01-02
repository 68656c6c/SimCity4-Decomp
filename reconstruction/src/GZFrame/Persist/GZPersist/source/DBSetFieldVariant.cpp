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
#include "sc4_asm.h"
#include "cIGZVariant.h"
#include "cRZString.h"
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

uint32_t h13MapCode(uint32_t code);   // 0x0097567E

#define SET_SCALAR(id, getter, setter) \
	case id: \
		ok = setter(variant->getter()); \
		break;

#define SET_ARRAY(id, getter, setter) \
	case id: \
	{ \
		uint32_t count = variant->GetCount(); \
		ok = SetFieldUint32(count); \
		if (ok) \
			ok = setter(variant->getter(), count); \
		break; \
	}

#pragma code_seg(".text$00976AB2")
bool cGZPersistDBSerialRecord::SetFieldVariant(cIGZVariant const *variant)
{
	bool ok = false;
	uint32_t id = h13MapCode(variant->GetType());
	if (SetFieldUint32(id))
	{
	switch (id)
	{
		case 0:
			ok = true;
			break;
		case 11:
			ok = SetFieldUint8(variant->AsBool());
			break;
		SET_SCALAR(1, AsUint8, SetFieldUint8)
		SET_SCALAR(5, AsSint8, SetFieldSint8)
		SET_SCALAR(2, AsUint16, SetFieldUint16)
		SET_SCALAR(6, AsSint16, SetFieldSint16)
		SET_SCALAR(3, AsUint32, SetFieldUint32)
		SET_SCALAR(7, AsSint32, SetFieldSint32)
		SET_SCALAR(4, AsUint64, SetFieldUint64)
		SET_SCALAR(8, AsSint64, SetFieldSint64)
		SET_SCALAR(9, AsFloat32, SetFieldFloat32)
		SET_SCALAR(10, AsFloat64, SetFieldFloat64)
		SET_SCALAR(0x10, AsRZUnicodeChar, SetFieldUint16)
		case 12:
		case 0x11:
			ok = SetFieldUint8(variant->AsRZChar());
			break;
		case 0x800B:
		{
			uint32_t count = variant->GetCount();
			ok = SetFieldUint32(count);
			if (ok)
				ok = SetFieldVoid(variant->RefBool(), count);
			break;
		}
		SET_ARRAY(0x8001, RefUint8, SetFieldUint8)
		SET_ARRAY(0x8005, RefSint8, SetFieldSint8)
		SET_ARRAY(0x8002, RefUint16, SetFieldUint16)
		SET_ARRAY(0x8006, RefSint16, SetFieldSint16)
		SET_ARRAY(0x8003, RefUint32, SetFieldUint32)
		SET_ARRAY(0x8007, RefSint32, SetFieldSint32)
		SET_ARRAY(0x8004, RefUint64, SetFieldUint64)
		SET_ARRAY(0x8008, RefSint64, SetFieldSint64)
		SET_ARRAY(0x8009, RefFloat32, SetFieldFloat32)
		SET_ARRAY(0x800A, RefFloat64, SetFieldFloat64)
		case 0x8011:
		{
			uint32_t count = variant->GetCount();
			ok = SetFieldUint32(count);
			if (ok)
				ok = SetFieldUint8((const uint8_t *)variant->RefChar(), count);
			break;
		}
		SET_ARRAY(0x8010, RefRZUnicodeChar, SetFieldUint16)
		case 0x800C:
		{
			uint32_t count = variant->GetCount();
			cRZString str(variant->RefRZChar(), count);
			ok = SetFieldString(str);
			break;
		}
		case 0x8000:
			ok = SetFieldUint32(variant->GetCount());
			if (ok)
				ok = SetFieldVoid(variant->RefVoid(), variant->GetCount());
			break;
	}
	}
	return ok;
}
#pragma code_seg()

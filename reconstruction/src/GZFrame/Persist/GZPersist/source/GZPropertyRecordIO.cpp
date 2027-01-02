// flags: o1
// cGZPropertyRecordIO (inferred name; vtable 0x00AD9978): the binary value
// stream behind the property arrays (cGZPropertyArray, w14_prop.cpp). It wraps a
// cIGZPersistDBSerialRecord at +4, keeps the running read position (+8, starting
// after the 4-byte header) and the record's size (+0xC), and fails a read that
// would run past the end. Writes go straight to the record. The interface
// (cIGZPropertyIO, inferred) has one read and one write method per value type,
// with the method names of cSLTokenSerialRecordIO_Text (Mac builds), the text flavour.
#include "gzcom.h"
#include "cIGZString.h"
#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cGZPropertyRecordIO.h"

class cIGZPersistDBSegment;

struct cGZGuid
{
	uint32_t a;
	uint16_t b;
	uint16_t c;
};

#pragma code_seg(".text$0097EB78")
cGZPropertyRecordIO::cGZPropertyRecordIO(cIGZPersistDBSerialRecord *source)
{
	record = source;
	size = source->GetSize();
	position = 4;
}

#pragma code_seg(".text$0097EBA0")
bool cGZPropertyRecordIO::ReadTokenDef(cGZGuid *value)
{
	position += 8;
	if (position >= size)
		return false;
	bool ok = record->GetFieldUint32(value->a);
	if (ok)
	{
		ok = record->GetFieldUint16(value->b);
		if (ok)
			ok = record->GetFieldUint16(value->c);
	}
	return ok;
}

#pragma code_seg(".text$0097ED17")
bool cGZPropertyRecordIO::Read(cGZPersistResourceKey *value)
{
	position += 12;
	if (position >= size)
		return false;
	return record->GetFieldResKey(*value);
}

#pragma code_seg(".text$0097ECDE")
bool cGZPropertyRecordIO::Read(cIGZString *value)
{
	bool ok = record->GetFieldString(*value);
	if (ok)
	{
		position += value->Strlen() + 4;
		if (position > size)
			return false;
	}
	return ok;
}

#pragma code_seg(".text$0097ECC5")
bool cGZPropertyRecordIO::Read(double *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldFloat64(*value);
}

#pragma code_seg(".text$0097ECAC")
bool cGZPropertyRecordIO::Read(float *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldFloat32(*value);
}

#pragma code_seg(".text$0097EC93")
bool cGZPropertyRecordIO::Read(int64_t *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldSint64(*value);
}

#pragma code_seg(".text$0097EC7A")
bool cGZPropertyRecordIO::Read(uint64_t *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldUint64(*value);
}

#pragma code_seg(".text$0097EC61")
bool cGZPropertyRecordIO::Read(int32_t *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldSint32(*value);
}

#pragma code_seg(".text$0097EC48")
bool cGZPropertyRecordIO::Read(uint32_t *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldUint32(*value);
}

#pragma code_seg(".text$0097EC2F")
bool cGZPropertyRecordIO::Read(int16_t *value)
{
	position += 2;
	if (position >= size)
		return false;
	return record->GetFieldSint16(*value);
}

#pragma code_seg(".text$0097EC16")
bool cGZPropertyRecordIO::Read(uint16_t *value)
{
	position += 2;
	if (position >= size)
		return false;
	return record->GetFieldUint16(*value);
}

#pragma code_seg(".text$0097EBFE")
bool cGZPropertyRecordIO::Read(int8_t *value)
{
	position++;
	if (position >= size)
		return false;
	return record->GetFieldSint8(*value);
}

#pragma code_seg(".text$0097EBE6")
bool cGZPropertyRecordIO::Read(uint8_t *value)
{
	position++;
	if (position >= size)
		return false;
	return record->GetFieldUint8(*value);
}

#pragma code_seg(".text$0097ED30")
bool cGZPropertyRecordIO::WriteTokenDef(char const *name, cGZGuid *value)
{
	bool ok = record->SetFieldUint32(value->a);
	if (ok)
	{
		record->SetFieldUint16(value->b);
		record->SetFieldUint16(value->c);
	}
	return ok;
}

#pragma code_seg(".text$0097EE5C")
bool cGZPropertyRecordIO::Write(cGZPersistResourceKey *value)
{
	return record->SetFieldResKey(*value);
}

#pragma code_seg(".text$0097EE51")
bool cGZPropertyRecordIO::Write(cIGZString *value)
{
	return record->SetFieldString(*value);
}

#pragma code_seg(".text$0097EE38")
bool cGZPropertyRecordIO::Write(double *value)
{
	return record->SetFieldFloat64(*value);
}

#pragma code_seg(".text$0097EE20")
bool cGZPropertyRecordIO::Write(float *value)
{
	return record->SetFieldFloat32(*value);
}

#pragma code_seg(".text$0097EE09")
bool cGZPropertyRecordIO::Write(int64_t *value)
{
	return record->SetFieldSint64(*value);
}

#pragma code_seg(".text$0097EDF2")
bool cGZPropertyRecordIO::Write(uint64_t *value)
{
	return record->SetFieldUint64(*value);
}

#pragma code_seg(".text$0097EDDE")
bool cGZPropertyRecordIO::Write(int32_t *value)
{
	return record->SetFieldSint32(*value);
}

#pragma code_seg(".text$0097EDCA")
bool cGZPropertyRecordIO::Write(uint32_t *value)
{
	return record->SetFieldUint32(*value);
}

#pragma code_seg(".text$0097EDB4")
bool cGZPropertyRecordIO::Write(int16_t *value)
{
	return record->SetFieldSint16(*value);
}

#pragma code_seg(".text$0097ED9E")
bool cGZPropertyRecordIO::Write(uint16_t *value)
{
	return record->SetFieldUint16(*value);
}

#pragma code_seg(".text$0097ED8B")
bool cGZPropertyRecordIO::Write(int8_t *value)
{
	return record->SetFieldSint8(*value);
}

#pragma code_seg(".text$0097ED78")
bool cGZPropertyRecordIO::Write(uint8_t *value)
{
	return record->SetFieldUint8(*value);
}

#pragma code_seg()

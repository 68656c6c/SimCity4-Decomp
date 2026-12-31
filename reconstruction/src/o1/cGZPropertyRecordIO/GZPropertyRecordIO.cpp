// flags: o1
// cGZPropertyRecordIO (inferred name; vtable 0x00AD9978): the binary value
// stream behind the property arrays (cGZPropertyArray, w14_prop.cpp). It wraps a
// cIGZPersistDBSerialRecord at +4, keeps the running read position (+8, starting
// after the 4-byte header) and the record's size (+0xC), and fails a read that
// would run past the end. Writes go straight to the record. The interface
// (cIGZPropertyIO, inferred) has one read and one write method per value type.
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
bool cGZPropertyRecordIO::ReadGuid(cGZGuid *value)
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
bool cGZPropertyRecordIO::ReadKey(cGZPersistResourceKey *value)
{
	position += 12;
	if (position >= size)
		return false;
	return record->GetFieldResKey(*value);
}

#pragma code_seg(".text$0097ECDE")
bool cGZPropertyRecordIO::ReadString(cIGZString *value)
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
bool cGZPropertyRecordIO::ReadFloat64(double *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldFloat64(*value);
}

#pragma code_seg(".text$0097ECAC")
bool cGZPropertyRecordIO::ReadFloat32(float *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldFloat32(*value);
}

#pragma code_seg(".text$0097EC93")
bool cGZPropertyRecordIO::ReadSint64(int64_t *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldSint64(*value);
}

#pragma code_seg(".text$0097EC7A")
bool cGZPropertyRecordIO::ReadUint64(uint64_t *value)
{
	position += 8;
	if (position >= size)
		return false;
	return record->GetFieldUint64(*value);
}

#pragma code_seg(".text$0097EC61")
bool cGZPropertyRecordIO::ReadSint32(int32_t *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldSint32(*value);
}

#pragma code_seg(".text$0097EC48")
bool cGZPropertyRecordIO::ReadUint32(uint32_t *value)
{
	position += 4;
	if (position >= size)
		return false;
	return record->GetFieldUint32(*value);
}

#pragma code_seg(".text$0097EC2F")
bool cGZPropertyRecordIO::ReadSint16(int16_t *value)
{
	position += 2;
	if (position >= size)
		return false;
	return record->GetFieldSint16(*value);
}

#pragma code_seg(".text$0097EC16")
bool cGZPropertyRecordIO::ReadUint16(uint16_t *value)
{
	position += 2;
	if (position >= size)
		return false;
	return record->GetFieldUint16(*value);
}

#pragma code_seg(".text$0097EBFE")
bool cGZPropertyRecordIO::ReadSint8(int8_t *value)
{
	position++;
	if (position >= size)
		return false;
	return record->GetFieldSint8(*value);
}

#pragma code_seg(".text$0097EBE6")
bool cGZPropertyRecordIO::ReadUint8(uint8_t *value)
{
	position++;
	if (position >= size)
		return false;
	return record->GetFieldUint8(*value);
}

#pragma code_seg(".text$0097ED30")
bool cGZPropertyRecordIO::WriteGuid(char const *name, cGZGuid *value)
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
bool cGZPropertyRecordIO::WriteKey(cGZPersistResourceKey *value)
{
	return record->SetFieldResKey(*value);
}

#pragma code_seg(".text$0097EE51")
bool cGZPropertyRecordIO::WriteString(cIGZString *value)
{
	return record->SetFieldString(*value);
}

#pragma code_seg(".text$0097EE38")
bool cGZPropertyRecordIO::WriteFloat64(double *value)
{
	return record->SetFieldFloat64(*value);
}

#pragma code_seg(".text$0097EE20")
bool cGZPropertyRecordIO::WriteFloat32(float *value)
{
	return record->SetFieldFloat32(*value);
}

#pragma code_seg(".text$0097EE09")
bool cGZPropertyRecordIO::WriteSint64(int64_t *value)
{
	return record->SetFieldSint64(*value);
}

#pragma code_seg(".text$0097EDF2")
bool cGZPropertyRecordIO::WriteUint64(uint64_t *value)
{
	return record->SetFieldUint64(*value);
}

#pragma code_seg(".text$0097EDDE")
bool cGZPropertyRecordIO::WriteSint32(int32_t *value)
{
	return record->SetFieldSint32(*value);
}

#pragma code_seg(".text$0097EDCA")
bool cGZPropertyRecordIO::WriteUint32(uint32_t *value)
{
	return record->SetFieldUint32(*value);
}

#pragma code_seg(".text$0097EDB4")
bool cGZPropertyRecordIO::WriteSint16(int16_t *value)
{
	return record->SetFieldSint16(*value);
}

#pragma code_seg(".text$0097ED9E")
bool cGZPropertyRecordIO::WriteUint16(uint16_t *value)
{
	return record->SetFieldUint16(*value);
}

#pragma code_seg(".text$0097ED8B")
bool cGZPropertyRecordIO::WriteSint8(int8_t *value)
{
	return record->SetFieldSint8(*value);
}

#pragma code_seg(".text$0097ED78")
bool cGZPropertyRecordIO::WriteUint8(uint8_t *value)
{
	return record->SetFieldUint8(*value);
}

#pragma code_seg()

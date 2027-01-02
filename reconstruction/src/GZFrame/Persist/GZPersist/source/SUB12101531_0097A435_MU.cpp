// flags: o1
// File-backed record reader (inferred name cGZDBSDFRecord; "tFileRd" in older notes):
// a cGZPersistDBSerialRecord at +4 behind a file-record interface at +0, two
// embedded cRZFile objects (+0x48 reader, +0xC8 temp file) and a state dword
// at +0x148. Constructor 0x00979985, destructor 0x00979761, scalar deleting
// destructor 0x009799E5 (compiler generated), Open 0x0097A435.
// (cGZPersistDBSerialRecord declarations below copied from GZPersistDBRecord2.cpp)
// cGZPersistDBSerialRecord: a database record read and written as a typed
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
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cGZPersistDBRecord.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSerialRecord.h"
#include "cIGZSerializable.h"
#include "cRZIStream.h"
#include "cRZOStream.h"
#include "cGZPersistDBSerialRecord.h"
#include "cGZDBSDFRecord.h"

bool __cdecl f104MakeTemp_0097A435(cIGZString &name, const cIGZString *suffix);   // 0x0091A497

#pragma code_seg(".text$0097A435")
bool cGZDBSDFRecord::V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode)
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
		V16();
		return false;
	}
	if (!ok)
	{
		V16();
		return false;
	}
	key.type = loc->type;
	key.group = loc->group;
	key.instance = loc->instance;
	isOpen = true;
	return true;
}

#pragma code_seg()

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
#include "sc4_asm.h"
#include "cIGZVariant.h"
#include "cGZPersistResourceKey.h"
#include "cRZFile.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZSerializable.h"
#include "f104RdIface.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cRZIStream.h"
#include "cRZOStream.h"
#include "cGZPersistDBSerialRecord.h"
#include "cGZDBSDFRecord.h"

extern uint32_t gSeekModes[];   // 0x00AD8F84
int __cdecl f104PathA(cRZString &path, cIGZString *dest, bool flag);   // 0x0091A93D
int __cdecl f104PathB(cRZString &path, cIGZString *dest);              // 0x00918417

// the file-record interface at +0 (vtable 0x00AD9270 in the reader); the

#pragma code_seg(".text$0097948A")
bool cGZDBSDFRecord::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0x856C8D04)
		return cGZPersistDBSerialRecord::QueryInterface(iid, outPtr);
	*outPtr = this;
	AddRef();
	return true;
}

#pragma code_seg(".text$0097A558")
bool cGZDBSDFRecord::GetPath(cIGZString **out)
{
	if (!isOpen)
		return false;
	cRZString *s = new cRZString;
	s->AddRef();
	cIGZFile *f = &reader;
	f->GetPath(*s);
	*out = s;
	return true;
}

#pragma code_seg(".text$0097A59C")
bool cGZDBSDFRecord::GetName(cIGZString **out)
{
	if (!isOpen)
		return false;
	cRZString *s = new cRZString;
	s->AddRef();
	cRZString tmp;
	cIGZFile *f = &reader;
	f->GetPath(tmp);
	f104PathA(tmp, s, true);
	*out = s;
	return true;
}

#pragma code_seg(".text$0097A616")
bool cGZDBSDFRecord::GetExtension(cIGZString **out)
{
	if (!isOpen)
		return false;
	cRZString *s = new cRZString;
	s->AddRef();
	cRZString tmp;
	cIGZFile *f = &reader;
	f->GetPath(tmp);
	f104PathB(tmp, s);
	*out = s;
	return true;
}

#pragma code_seg(".text$009796BC")
bool cGZDBSDFRecord::Seek(uint32_t offset, uint32_t whence)
{
	if (!isOpen)
		return false;
	cIGZFile *f = &reader;
	if (offset > (uint32_t)f->Length())
		return false;
	int32_t mode = gSeekModes[whence];
	bool ok = f->Seek(offset, mode) != -1;
	return ok;
}

#pragma code_seg(".text$009794AC")
uint32_t cGZDBSDFRecord::AddRef()
{
	return cGZPersistDBSerialRecord::AddRef();
}

#pragma code_seg(".text$009794B4")
uint32_t cGZDBSDFRecord::Release()
{
	return cGZPersistDBSerialRecord::Release();
}

#pragma code_seg(".text$00979761")
cGZDBSDFRecord::~cGZDBSDFRecord()
{
	if (reader.IsOpen() || temp.IsOpen())
		V16();
}

#pragma code_seg(".text$00979985")
cGZDBSDFRecord::cGZDBSDFRecord(cIGZPersistDBSegment *seg)
	: cGZPersistDBSerialRecord(seg, true), isOpen(false), state(0)
{
}

#pragma code_seg()

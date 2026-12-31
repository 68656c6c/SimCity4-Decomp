// flags: o1
// cGZPersistBinaryReader: reads serialized resources from a binary stream
// (vtable 0x00ADA340). Unlike Scion's interface, every read takes a leading
// argument it does not use (by its position, presumably the field name the
// text readers and writers use). The current stream is the top of a stack of
// per-resource records. Layout follows Scion; methods Scion's sources
// reproduce exactly are linked from Scion and only declared here.
#include <deque>
#include <vector>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZIStream.h"
#include "cIGZPersistReader.h"
#include "cGZPersistBinaryReader.h"

class cIGZPersistResource2;

// (as Scion's: the copy constructor adds a reference)

#pragma code_seg(".text$009819C8")
bool cGZPersistBinaryReader::QueryInterface(uint32_t iid, void **outPtr)
{
	if (outPtr == NULL)
		return false;
	switch (iid)
	{
	case 1:
		*outPtr = this;
		AddRef();
		return true;
	case 0xFB0C4344:
		*outPtr = this;
		AddRef();
		return true;
	default:
		return false;
	}
}
#pragma code_seg()

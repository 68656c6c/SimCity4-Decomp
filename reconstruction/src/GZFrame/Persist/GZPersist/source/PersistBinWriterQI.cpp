// flags: o1
// cGZPersistBinaryWriter (clsid 0xBB100367, vtable 0x00ADA210): writes
// serialized resources to a binary stream. As with the reader, every write
// takes a leading argument it does not use (presumably the field name the
// ASCII writer prints). Output goes to the stream of the writer on top of a
// stack of surveyor writers (cGZPersistSurveyorWriter, clsid 0xBB194C78, which
// WriteRoot() creates through COM and runs first to collect the objects and
// dependent resources). Names marked (inferred) come from evidence, not symbols.
#include <deque>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"
#include "cGZPersistBinaryWriter.h"

class cIGZPersistResource2;

#pragma code_seg(".text$00981A8F")
bool cGZPersistBinaryWriter::QueryInterface(uint32_t iid, void **outPtr)
{
	if (outPtr == NULL)
		return false;
	switch (iid)
	{
	case 1:
		*outPtr = this;
		AddRef();
		return true;
	case 0x1B0AAB0E:
		*outPtr = this;
		AddRef();
		return true;
	default:
		return false;
	}
}
#pragma code_seg()

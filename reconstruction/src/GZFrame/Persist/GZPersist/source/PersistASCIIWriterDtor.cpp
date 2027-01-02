// flags: o1
// cGZPersistASCIIWriter (clsid 0x3B0AB2B4, vtable 0x00ADA288): writes
// serialized resources as indented text, for debugging. Same layout as the
// binary writer: reference count at +4 and the stack of surveyor writers at
// +8, whose top supplies the (text) output stream. Methods that are identical
// to the binary writer's (QueryInterface, AddRef, Release, the IGZUnknown
// WriteObjectRef overload, OutputStream) are folded with them by the linker
// and only declared here. Names marked (inferred) come from evidence.
#include <deque>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistResource.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistResource2.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"
#include "cGZPersistASCIIWriter.h"

// The stack of surveyors is a deque whose constructor (0x0089223D) and
// destructor (0x00983105) the original did not inline.

#pragma code_seg(".text$0098329F")
cGZPersistASCIIWriter::~cGZPersistASCIIWriter()
{
}

#pragma code_seg()

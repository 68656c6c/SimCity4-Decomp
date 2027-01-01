// flags: o1
// cGZPersistDBSegment: the base of the resource database segments (vtable
// 0x00AD8CA0); it serializes access with a critical section and forwards to
// the Do* methods of the concrete segment. Layout and method set follow
// Scion; methods Scion's sources reproduce exactly are linked from Scion and
// only declared here. The interface's two Init overloads share one group of
// slots (as MSVC lays out overloads), which puts Lock at slot 12.
#include "gzcom.h"
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$00976179")
cGZPersistDBSegment::cGZPersistDBSegment()
	: refCount(0)
{
}

#pragma code_seg()

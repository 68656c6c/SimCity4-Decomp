// flags: o1
// cGZPersistDBRecord: the base of the resource database records (vtable
// 0x00AD8D48), holding its key and a reference to the segment it came from.
// Layout and method set follow Scion; methods Scion's sources reproduce
// exactly are linked from Scion and only declared here.
#include "gzcom.h"
#include "cIGZPersistDBRecord.h"
#include "cIGZPersistDBSegment.h"
#include "cGZPersistDBRecord.h"

#pragma code_seg(".text$009759A0")
bool cGZPersistDBRecord::QueryInterface(uint32_t iid, void **outPtr)
{
	// (GZIID_cIGZPersistDBRecord, GZIID_cIGZUnknown; the goto reproduces the
	// original block order)
	if (iid == 0xE56B8F03)
		goto found;
	if (iid == 1)
	{
found:
		*outPtr = this;
		AddRef();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009759CE")
uint32_t cGZPersistDBRecord::Release()
{
	if (refCount > 1)
		return --refCount;
	delete this;
	return 0;
}

#pragma code_seg(".text$009759ED")
bool cGZPersistDBRecord::Close()
{
	bool succeeded = false;
	if (segment)
	{
		succeeded = segment->CloseRecord(this);
		if (segment)
		{
			segment->Release();
			segment = 0;
		}
	}
	return succeeded;
}

#pragma code_seg()

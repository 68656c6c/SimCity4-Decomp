#include <list>
#include <new>
#include <stddef.h>
#include "cISC4Occupant.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cISC4OccupantManager.h"
#include "cGZAllocatorServiceSTLAllocator.h"

struct cIGZPersistDBSegment_006B2760;
struct cSaveRecord_006B2760
{
	int segment;
	int record;
	cIGZOStream *stream;
	int state;
	cSaveRecord_006B2760(cIGZPersistDBSegment_006B2760 *segment, uint32_t group, uint32_t type, int instance, int flags);   // 0x5D9F00
	~cSaveRecord_006B2760();   // 0x5D9D50
	bool IsOpen();    // 0x5D9670
};
struct cIFloraBase_006B2760 { virtual void vfn_0x0_006B2760(); };
struct cSC4FloraOccupant_006B2760 : cIFloraBase_006B2760, cISC4Occupant, cIGZSerializable {};
typedef std::list<cISC4Occupant *, cGZAllocatorServiceSTLAllocator<cISC4Occupant *> > OccupantList_006B2760;
struct cSC4FloraSimulator_006B2760
{
	char pad_0x0[0x14];
	cISC4OccupantManager *occupantManager;
	bool SaveObliterated(cIGZPersistDBSegment_006B2760 *segment);
};

#pragma code_seg(".text$006B2760")
bool cSC4FloraSimulator_006B2760::SaveObliterated(cIGZPersistDBSegment_006B2760 *segment)
{
	OccupantList_006B2760 occupants;
	occupantManager->GetOccupantsByOccupantManagerCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), 0, 0, 0x74758926, -1);
	uint32_t count = occupants.size();
	{
		cSaveRecord_006B2760 record(segment, 0xc9bb3fc6, 0xc9bb3fc7, 1, 0);
		if (record.IsOpen())
			record.stream->SetUint32(count);
	}
	OccupantList_006B2760::iterator end = occupants.end();
	OccupantList_006B2760::iterator it = occupants.begin();
	int instance = 0;
	for (; it != end; ++it, ++instance)
	{
		cISC4Occupant *occupant = *it;
		cSC4FloraOccupant_006B2760 *flora = static_cast<cSC4FloraOccupant_006B2760 *>(occupant);
		cSaveRecord_006B2760 record(segment, 0xc9bb3fc6, 0x4a664f83, instance, 0);
		if (record.IsOpen())
		{
			flora->ClearFlag(1);
			flora->Write(*record.stream);
			flora->SetFlag(1);
		}
		occupant->Release();
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

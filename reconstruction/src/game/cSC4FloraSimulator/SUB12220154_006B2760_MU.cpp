#include "cIGZOStream.h"
#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

// cSC4AutoSaveStream of the Mac build, with what is used here. There is no shared header for it.
struct cSC4AutoSaveStream_006B2760
{
	int segment;
	int record;
	cIGZOStream *stream;
	int state;
	cSC4AutoSaveStream_006B2760(cIGZPersistDBSegment *segment, uint32_t type, uint32_t group, uint32_t instance, int flags);   // 0x005D9F00
	~cSC4AutoSaveStream_006B2760();   // 0x005D9D50
	bool IsOpen();   // 0x005D9670
};

struct cSC4FloraOccupant_006B2760 : cISC4FloraOccupant, cISC4Occupant, cIGZSerializable {};

#pragma code_seg(".text$006B2760")
bool cSC4FloraSimulator::SaveObliterated(cIGZPersistDBSegment *segment)
{
	SC4OccupantList occupants;
	occupantManager->GetOccupantsByOccupantManagerCells(reinterpret_cast<std::list<cISC4Occupant *> &>(occupants), 0, 0, 0x74758926, -1);
	uint32_t count = occupants.size();
	{
		cSC4AutoSaveStream_006B2760 record(segment, 0xc9bb3fc6, 0xc9bb3fc7, 1, 0);
		if (record.IsOpen())
			record.stream->SetUint32(count);
	}
	SC4OccupantList::iterator end = occupants.end();
	SC4OccupantList::iterator it = occupants.begin();
	int instance = 0;
	for (; it != end; ++it, ++instance)
	{
		cISC4Occupant *occupant = *it;
		cSC4FloraOccupant_006B2760 *flora = static_cast<cSC4FloraOccupant_006B2760 *>(occupant);
		cSC4AutoSaveStream_006B2760 record(segment, 0xc9bb3fc6, 0x4a664f83, instance, 0);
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

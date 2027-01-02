#include <stddef.h>
#include "cIGZIStream.h"
#include "cISC4FloraOccupant.h"
#include "cISC4Occupant.h"
#include "cISC4OccupantManager.h"
#include "cSC4FloraSimulator.h"

// cSC4AutoSaveStream of the Mac build, with what is used here. There is no shared header for it.
struct cSC4AutoSaveStream_006B0660
{
	int segment;
	int record;
	cIGZIStream *stream;
	int state;
	cSC4AutoSaveStream_006B0660(cIGZPersistDBSegment *segment, uint32_t group, uint32_t instance, int number);
	~cSC4AutoSaveStream_006B0660();
	bool IsOpen();
};

// cSC4FloraOccupant of the Mac build, 0x5c bytes, its bases and its memory. There is no shared header for it.
struct cSC4FloraOccupantBases_006B0660 : cISC4FloraOccupant, cISC4Occupant, cIGZSerializable {};
struct cSC4FloraOccupant_006B0660
{
	static void *operator new(size_t size);   // 0x00472960
	cSC4FloraOccupant_006B0660();   // 0x00472B30, the constructor
	char unknown_0x00[0x5c];
};

#pragma code_seg(".text$006B0660")
bool cSC4FloraSimulator::LoadObliterated(cIGZPersistDBSegment *segment)
{
	uint32_t count = 0;
	{
		cSC4AutoSaveStream_006B0660 stream(segment, 0xc9bb3fc6, 0xc9bb3fc7, 1);
		if (stream.IsOpen())
			stream.stream->GetUint32(count);
	}
	if (occupantManager == 0)
		return false;
	for (uint32_t i = 0; i < count; i++)
	{
		cSC4AutoSaveStream_006B0660 stream(segment, 0xc9bb3fc6, 0x4a664f83, i);
		if (stream.IsOpen())
		{
			cSC4FloraOccupantBases_006B0660 *flora = reinterpret_cast<cSC4FloraOccupantBases_006B0660 *>(new cSC4FloraOccupant_006B0660);
			static_cast<cISC4FloraOccupant *>(flora)->AddRef();
			static_cast<cIGZSerializable *>(flora)->Read(*stream.stream);
			static_cast<cISC4Occupant *>(flora)->Init();
			occupantManager->InsertOccupant(static_cast<cISC4Occupant *>(flora), 0);
			static_cast<cISC4FloraOccupant *>(flora)->Release();
		}
	}
	return true;
}
#pragma code_seg()

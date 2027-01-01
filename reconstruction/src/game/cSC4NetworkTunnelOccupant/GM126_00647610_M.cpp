#include "cIGZIStream.h"
#include "cSC4NetworkOccupant.h"

bool SC4ReadGZSerializable(cIGZIStream &stream, uint32_t iid, void **object, bool unknown);   // 0x005D9730

#pragma code_seg(".text$00647610")
bool cSC4NetworkTunnelOccupant::Read(cIGZIStream &stream)
{
	uint8_t hasOtherEnd;
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2) return false;
	if (cSC4NetworkOccupantWithPreBuiltModel::Read(stream)) {
		stream.GetUint8(hasOtherEnd);
		if (hasOtherEnd)
			SC4ReadGZSerializable(stream, 0x8a4bd52b, otherEnd.AsPPVoid(), false);
		else
			otherEnd = 0;
	}
	return !stream.GetError();
}
#pragma code_seg()

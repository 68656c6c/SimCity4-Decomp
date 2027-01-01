#include "cIGZOStream.h"
#include "cSC4NetworkOccupant.h"

void SC4WriteGZSerializable(cIGZOStream &stream, const cIGZUnknown *object);   // 0x005D99A0

#pragma code_seg(".text$00647580")
bool cSC4NetworkTunnelOccupant::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);	// the version
	if (cSC4NetworkOccupantWithPreBuiltModel::Write(stream)) {
		cISC4NetworkOccupant *occupant = otherEnd;
		cRZAutoRefCount<cIGZSerializable> object;
		if (occupant && occupant->QueryInterface(0xe4fda3d4, (void **)object.AsPPObj())) {
			stream.SetUint8(1);
			SC4WriteGZSerializable(stream, object);
		} else
			stream.SetUint8(0);
	}
	return !stream.GetError();
}
#pragma code_seg()

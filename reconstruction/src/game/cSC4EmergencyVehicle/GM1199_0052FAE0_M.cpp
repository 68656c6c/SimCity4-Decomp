#include "SC4LoadSave.h"
#include "cIGZIStream.h"
#include "cISC4Occupant.h"
#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052FAE0")
bool cSC4EmergencyVehicle::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;
	bool result = cSC4Vehicle::Read(stream);
	if (result)
	{
		stream >> dispatchDestination;
		SC4ReadGZSerializable(stream, 0x26bb767e, reinterpret_cast<void **>(&sourceOccupant), false);   // GZIID of cISC4Occupant
		stream.GetUint8(repathAttempts);
		stream.GetUint16(callNumber);
		uint32_t state;
		stream.GetUint32(state);
		dispatchState = state;
	}
	return result;
}
#pragma code_seg()

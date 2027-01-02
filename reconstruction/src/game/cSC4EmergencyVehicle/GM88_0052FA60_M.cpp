#include "SC4LoadSave.h"
#include "cIGZOStream.h"
#include "cISC4Occupant.h"
#include "cSC4EmergencyVehicle.h"

#pragma code_seg(".text$0052FA60")
bool cSC4EmergencyVehicle::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	bool result = cSC4Vehicle::Write(stream);
	if (result)
	{
		stream << dispatchDestination;
		SC4WriteGZSerializable(stream, sourceOccupant);
		stream.SetUint8(repathAttempts);
		stream.SetUint16(callNumber);
		stream.SetUint32(dispatchState);
	}
	return result;
}
#pragma code_seg()

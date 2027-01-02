#include "cIGZIStream.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E04E0")
bool cSC4PoliceSimulator::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 8)
		return false;

	if (cSC4ProtectionSimulator::Read(stream))
	{
		SC4ReadGZSerializable(stream, 0x223e2b67, (void **)&jailDepartmentBudget, false);
		stream >> fundedJails;
		stream >> jails;
		stream.GetSint32(jailCapacity);
		stream.GetSint32(jailPopulation);
		stream.GetSint32(criminals);
		stream.GetSint32(arrestsLastMonth);
		stream.GetSint32(arrests);
		stream.GetSint32(unsolvedCrimes);
		stream.GetSint32(crimesLastMonth);
		stream.GetSint32(crimes);
		if (version > 7)
			SC4ReadGZSerializable(stream, 0xc9c00435, helicopters.AsPPVoid(), false);
	}
	isLoaded = true;
	return !stream.GetError();
}
#pragma code_seg()

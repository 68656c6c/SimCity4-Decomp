#include "cIGZOStream.h"
#include "cISC4DepartmentBudget.h"
#include "cSC4PoliceSimulator.h"

#pragma code_seg(".text$006E03F0")
bool cSC4PoliceSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(8);
	if (cSC4ProtectionSimulator::Write(stream))
	{
		SC4WriteGZSerializable(stream, jailDepartmentBudget);
		stream << fundedJails;
		stream << jails;
		stream.SetSint32(jailCapacity);
		stream.SetSint32(jailPopulation);
		stream.SetSint32(criminals);
		stream.SetSint32(arrestsLastMonth);
		stream.SetSint32(arrests);
		stream.SetSint32(unsolvedCrimes);
		stream.SetSint32(crimesLastMonth);
		stream.SetSint32(crimes);
		SC4WriteGZSerializable(stream, static_cast<cIGZSerializable *>(helicopters.p));
	}
	return !stream.GetError();
}
#pragma code_seg()

#include "cIGZIStream.h"
#include "cISC4DepartmentBudget.h"
#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F5920")
bool cSC4ProtectionSimulator::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version > 3)
		return false;

	SC4ReadGZSerializable(stream, 0x223e2b67, reinterpret_cast<void **>(&departmentBudget), false);
	stream >> tractIterator;
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&protectionGrid), false);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&unadjustedGrid), false);
	stream >> stations;
	stream.GetSint32(zonedTracts);
	stream.GetSint32(zonedTotal);
	stream.GetSint32(coveredTracts);
	stream.GetFloat32(averageCoverage);
	float value;
	if (version >= 3)
	{
		stream.GetFloat32(value);
		percentCoverage = value;
	}
	else
	{
		stream.GetFloat32(value);
		percentCoverage = value * 0.01f;
	}
	stream >> isOnStrike;
	stream.GetUint32(strikeStartDate);
	stream.GetUint32(nextCallNumber);
	return !stream.GetError();
}
#pragma code_seg()

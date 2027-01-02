#include "cIGZOStream.h"
#include "cISC4DepartmentBudget.h"
#include "cSC4ProtectionSimulator.h"

#pragma code_seg(".text$006F5850")
bool cSC4ProtectionSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(3);
	SC4WriteGZSerializable(stream, departmentBudget);
	stream << tractIterator;
	SC4WriteGZSerializable(stream, protectionGrid);
	SC4WriteGZSerializable(stream, unadjustedGrid);
	stream << stations;
	stream.SetSint32(zonedTracts);
	stream.SetSint32(zonedTotal);
	stream.SetSint32(coveredTracts);
	stream.SetFloat32(averageCoverage);
	stream.SetFloat32(percentCoverage);
	stream << isOnStrike;
	stream.SetUint32(strikeStartDate);
	stream.SetUint32(nextCallNumber);
	return !stream.GetError();
}
#pragma code_seg()

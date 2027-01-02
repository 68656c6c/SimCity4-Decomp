#include "cIGZIStream.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFFE0")
bool cSC4FloraSimulator::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2)
		return false;

	stream >> isFloraEnabled;
	stream >> isSimulationEnabled;
	stream >> isPropagationEnabled;
	stream >> isFloraPreserved;
	stream.GetFloat32(citySizeX);
	stream.GetFloat32(citySizeZ);
	stream.GetSint32(cellCountX);
	stream.GetSint32(cellCountZ);
	stream.GetUint32(currentDate);
	stream.GetUint32(updatePeriod);
	stream.GetUint32(tractsPerMonth);
	stream.GetUint32(seedsPerMonth);
	stream.GetUint8(isLoaded);
	stream >> tractIterator;
	stream >> random;
	stream >> deadOccupants;
	stream.GetFloat32(removalDays);
	stream.GetFloat32(removalsDue);
	return !stream.GetError();
}
#pragma code_seg()

#include "cIGZOStream.h"
#include "cSC4FloraSimulator.h"

#pragma code_seg(".text$006AFEE0")
bool cSC4FloraSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	stream << isFloraEnabled;
	stream << isSimulationEnabled;
	stream << isPropagationEnabled;
	stream << isFloraPreserved;
	stream.SetFloat32(citySizeX);
	stream.SetFloat32(citySizeZ);
	stream.SetSint32(cellCountX);
	stream.SetSint32(cellCountZ);
	stream.SetUint32(currentDate);
	stream.SetUint32(updatePeriod);
	stream.SetUint32(tractsPerMonth);
	stream.SetUint32(seedsPerMonth);
	stream.SetUint8(isLoaded);
	stream << tractIterator;
	stream << random;
	stream << deadOccupants;
	stream.SetFloat32(removalDays);
	stream.SetFloat32(removalsDue);
	return !stream.GetError();
}
#pragma code_seg()

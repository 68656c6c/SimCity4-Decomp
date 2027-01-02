#include "cIGZOStream.h"
#include "cISC4SimGrid.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E3380")
bool cSC4PollutionSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(4);
	int i;
	for (i = 0; i < 4; ++i)
		SC4WriteGZSerializable(stream, sourceGrids[i]);
	for (i = 0; i < 4; ++i)
		SC4WriteGZSerializable(stream, pollutionGrids[i]);
	stream.SetUint32(currentCellX);
	stream.SetUint32(currentCellZ);
	stream << waterTreatmentPlants;
	stream << incinerators;
	stream << wasteToEnergyBuildings;
	stream << recyclingCenters;
	stream.SetUint32(recyclingCenterCount);
	stream.SetUint32(averageAir);
	stream.SetUint32(averageWater);
	stream.SetSint32(totalAir);
	stream.SetSint32(totalWater);
	stream.SetSint32(waterProduced);
	stream.SetSint32(waterTreated);
	stream.SetSint32(lastWaterProduced);
	stream.SetSint32(lastWaterTreated);
	stream.SetUint32(developedTracts);
	stream.SetUint16(averageGarbage);
	stream.SetUint32(incineratorCapacity);
	stream.SetUint32(wasteToEnergyCapacity);
	stream.SetFloat32(recyclingCenterEffect.value);
	stream.SetUint8(isGarbageUncollected);
	stream.SetUint32(totalGarbageUncollected);
	stream.SetSint64(field_0x1c0);
	stream.SetSint64(lastGarbageExpenses);
	stream.SetUint32(lastGarbageAbducted);
	stream.SetSint64(lastGarbageProduced);
	stream.SetSint64(lastGarbageImported);
	stream.SetSint64(lastGarbageExported);
	stream.SetFloat64(lastGarbageRecycled);
	stream.SetSint64(lastGarbageIncinerated);
	stream.SetSint64(lastGarbageConvertedToEnergy);
	stream.SetSint64(lastGarbageLandfilled);
	stream.SetSint64(garbageProduced);
	stream.SetSint64(garbageImported);
	stream.SetSint64(garbageExported);
	stream.SetFloat64(garbageRecycled);
	stream.SetSint64(garbageIncinerated);
	stream.SetSint64(garbageConvertedToEnergy);
	stream.SetSint64(garbageLandfilled);
	stream.SetUint32(garbageAbducted);
	stream.SetSint32(garbageExportLimit);
	stream.SetUint32(activeLandfillCells);
	stream.SetUint32(tractsPerDay);
	stream << tractIterator;
	stream.SetUint8(hasRadiationChanged);
	stream.SetUint8(hasAirChanged);
	stream.SetUint8(hasWaterChanged);
	stream.SetUint8(hasGarbageChanged);
	stream.SetFloat32(efficiency);
	stream.SetSint32(garbageSupply);
	stream.SetSint32(garbageCapacity);
	SC4WriteGZSerializable(stream, departmentBudget);
	return true;
}
#pragma code_seg()

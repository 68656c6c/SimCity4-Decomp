#include "cIGZIStream.h"
#include "cISC4SimGrid.h"
#include "cRZString.h"
#include "cSC4PollutionSimulator.h"

#pragma code_seg(".text$006E5270")
bool cSC4PollutionSimulator::Read(cIGZIStream &stream)
{
	uint16_t version;
	float value;
	int32_t i;
	stream.GetUint16(version);
	if (version > 4)
		return false;
	for (i = 0; i < 4; i++)
		SC4ReadGZSerializable(stream, 0xc9bd939a, (void **)&sourceGrids[i], false);
	for (i = 0; i < 4; i++)
		SC4ReadGZSerializable(stream, 0xc9bd939a, (void **)&pollutionGrids[i], false);
	uint32_t *cell = &currentCellX;   // and currentCellZ
	stream.GetUint32(*cell);
	cell++;
	stream.GetUint32(*cell);
	stream >> waterTreatmentPlants;
	stream >> incinerators;
	stream >> wasteToEnergyBuildings;
	stream >> recyclingCenters;
	stream.GetUint32(recyclingCenterCount);
	stream.GetUint32(averageAir);
	stream.GetUint32(averageWater);
	stream.GetSint32(totalAir);
	stream.GetSint32(totalWater);
	stream.GetSint32(waterProduced);
	stream.GetSint32(waterTreated);
	stream.GetSint32(lastWaterProduced);
	stream.GetSint32(lastWaterTreated);
	stream.GetUint32(developedTracts);
	if (version < 3)
	{
		cRZString oldName;   // not kept
		stream.GetGZStr(oldName);
	}
	stream.GetUint16(averageGarbage);
	stream.GetUint32(incineratorCapacity);
	stream.GetUint32(wasteToEnergyCapacity);
	stream.GetFloat32(value);
	recyclingCenterEffect = value;
	stream.GetUint8(isGarbageUncollected);
	stream.GetUint32(totalGarbageUncollected);
	stream.GetSint64(field_0x1c0);
	stream.GetSint64(lastGarbageExpenses);
	if (version >= 4)
		stream.GetUint32(lastGarbageAbducted);
	stream.GetSint64(lastGarbageProduced);
	stream.GetSint64(lastGarbageImported);
	stream.GetSint64(lastGarbageExported);
	stream.GetFloat64(lastGarbageRecycled);
	stream.GetSint64(lastGarbageIncinerated);
	stream.GetSint64(lastGarbageConvertedToEnergy);
	stream.GetSint64(lastGarbageLandfilled);
	stream.GetSint64(garbageProduced);
	stream.GetSint64(garbageImported);
	stream.GetSint64(garbageExported);
	stream.GetFloat64(garbageRecycled);
	stream.GetSint64(garbageIncinerated);
	stream.GetSint64(garbageConvertedToEnergy);
	stream.GetSint64(garbageLandfilled);
	stream.GetUint32(garbageAbducted);
	stream.GetSint32(garbageExportLimit);
	stream.GetUint32(activeLandfillCells);
	stream.GetUint32(tractsPerDay);
	stream >> tractIterator;
	stream.GetUint8(reinterpret_cast<uint8_t &>(hasRadiationChanged));
	stream.GetUint8(reinterpret_cast<uint8_t &>(hasAirChanged));
	stream.GetUint8(reinterpret_cast<uint8_t &>(hasWaterChanged));
	stream.GetUint8(reinterpret_cast<uint8_t &>(hasGarbageChanged));
	if (version < 3)
		stream.GetUint32(reinterpret_cast<uint32_t &>(value));
	stream.GetFloat32(value);
	efficiency = value;
	stream.GetSint32(garbageSupply);
	stream.GetSint32(garbageCapacity);
	SC4ReadGZSerializable(stream, 0x223e2b67, departmentBudget.AsPPVoid(), false);
	isLoaded = true;
	return true;
}
#pragma code_seg()

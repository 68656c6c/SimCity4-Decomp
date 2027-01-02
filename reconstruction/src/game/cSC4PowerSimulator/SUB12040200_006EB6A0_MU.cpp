#include "cIGZOStream.h"
#include "cISC4DepartmentBudget.h"
#include "cISC4Occupant.h"
#include "cISC4PowerPoleOccupant.h"
#include "cISC4SimGrid.h"
#include "cSC4PowerSimulator.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006EB6A0")
bool cSC4PowerSimulator::Write(cIGZOStream &stream)
{
	stream.SetUint16(6);
	SC4WriteGZSerializable(stream, departmentBudget);
	stream.SetSint32(currentMonth);
	stream.SetSint32(currentProduction);
	stream.SetSint32(currentConsumption);
	stream.SetFloat32(reserve);
	stream.SetSint32(consumerCount);
	stream.SetSint32(poweredConsumerCount);
	stream.SetSint32(unpoweredConsumerCount);
	stream.SetSint32(monthlyRequirement);
	stream.SetSint64(infrastructureCost);
	stream.SetSint32(monthlyProduction);
	stream.SetSint32(monthlyConsumption);
	stream.SetSint32(monthlyImport);
	stream.SetSint32(monthlyExport);
	stream.SetSint32(monthlyDemand);
	SC4WriteGZSerializable(stream, poweredGrid);
	uint32_t countX = consumptionMap.size();
	uint32_t countZ = consumptionMap[0].size();
	stream.SetUint32(countX);
	stream.SetUint32(countZ);
	uint32_t i, j;
	for (i = 0; i < countX; i++)
		for (j = 0; j < countZ; j++)
			stream.SetSint16(consumptionMap[i][j]);
	for (i = 0; i < 12; i++)
		for (j = 0; j < 10; j++)
			stream.SetSint32(monthlyConsumptionByPowerType[i][j]);
	for (i = 0; i < 10; i++)
		stream.SetSint32(annualConsumption[i]);
	stream.SetSint32(powerPlantCount);
	for (i = 0; i < 10; i++)
		stream.SetSint32(powerPlantCountByType[i]);
	std::list<PowerPlantNode>::iterator end = powerPlants.end();
	for (std::list<PowerPlantNode>::iterator it = powerPlants.begin(); it != end; ++it)
	{
		stream.SetUint32(it->state);
		SC4WriteGZSerializable(stream, it->plant);
	}
	stream.SetUint32(powerPoleCount);
	stream.SetUint32(distressedPoleCount);
	for (i = 0; i < powerPoleCount; i++)
		SC4WriteGZSerializable(stream, powerPoles[i]);
	stream.SetUint32(bitWordCount);
	for (i = 0; i < bitWordCount; i++)
		stream.SetUint32(currentGridBits[i]);
	for (i = 0; i < bitWordCount; i++)
		stream.SetUint32(wireBits[i]);
	for (i = 0; i < bitWordCount; i++)
		stream.SetUint32(poweredBits[i]);
	for (i = 0; i < bitWordCount; i++)
		stream.SetUint32(newPoweredBits[i]);
	stream.SetUint8(unknown_0x2d8);
	stream.SetUint8(unknown_0x330);
	stream.SetSint32(strikeStartDate);
	stream.SetUint8(isUpdateNeeded);
	stream.SetUint8(isNewMonth);
	stream.SetUint32(step);
	return true;
}
#pragma code_seg()

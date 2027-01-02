#include <list>
#include <vector>
#include "cIGZIStream.h"
#include "cISC4PowerPoleOccupant.h"
#include "cSC4PowerSimulator.h"
#include "SC4LoadSave.h"

// a map of rows; the game's resize takes the new row by reference. Its body is visible (from the asm at
// 0x004623F0, not byte-verified): the original does not destroy the empty row after the call.
class cConsumptionMap_006F0880 : public std::vector<std::vector<short> >
{
public:
	void resize(size_type count, const std::vector<short> &row)   // 0x004623F0
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), row);
	}
};

#pragma code_seg(".text$006F0880")
// Restores the power simulator from a savegame stream.
bool cSC4PowerSimulator::Read(cIGZIStream &stream)
{
	isInitialized = true;
	uint16_t version;
	stream.GetUint16(version);
	if (version > 6)
		return false;
	SC4ReadGZSerializable(stream, 0x223e2b67, reinterpret_cast<void **>(&departmentBudget), 0);
	stream.GetSint32(currentMonth);
	stream.GetSint32(currentProduction);
	stream.GetSint32(currentConsumption);
	if (version >= 6)
	{
		float value;
		stream.GetFloat32(value);
		reserve = value;
	}
	else
	{
		int32_t percent;
		stream.GetSint32(percent);
		reserve = percent * 0.01f;
	}
	stream.GetSint32(consumerCount);
	stream.GetSint32(poweredConsumerCount);
	stream.GetSint32(unpoweredConsumerCount);
	stream.GetSint32(monthlyRequirement);
	stream.GetSint64(infrastructureCost);
	stream.GetSint32(monthlyProduction);
	stream.GetSint32(monthlyConsumption);
	stream.GetSint32(monthlyImport);
	stream.GetSint32(monthlyExport);
	stream.GetSint32(monthlyDemand);
	SC4ReadGZSerializable(stream, 0xc9bd939a, reinterpret_cast<void **>(&poweredGrid), 0);
	uint32_t width, height;
	stream.GetUint32(width);
	stream.GetUint32(height);
	reinterpret_cast<cConsumptionMap_006F0880 &>(consumptionMap).resize(width, std::vector<int16_t>());
	for (uint32_t x = 0; x < width; x++)
	{
		consumptionMap[x].resize(height, 0);
		for (uint32_t z = 0; z < height; z++)
			stream.GetSint16(consumptionMap[x][z]);
	}
	for (int month = 0; month < 12; month++)
		for (int type = 0; type < 10; type++)
			stream.GetSint32(monthlyConsumptionByPowerType[month][type]);
	for (int type = 0; type < 10; type++)
		stream.GetSint32(annualConsumption[type]);
	stream.GetSint32(powerPlantCount);
	for (int i = 0; i < 10; i++)
		stream.GetSint32(powerPlantCountByType[i]);
	for (int plant = 0; plant < powerPlantCount; plant++)
	{
		uint32_t state;
		stream.GetUint32(state);
		PowerPlantNode entry;
		entry.state = state;
		entry.plant = 0;
		SC4ReadGZSerializable(stream, 0x26bb767e, reinterpret_cast<void **>(&entry.plant), 0);
		powerPlants.push_back(entry);
	}
	stream.GetUint32(powerPoleCount);
	stream.GetUint32(distressedPoleCount);
	powerPoles.resize(powerPoleCount, 0);
	for (uint32_t pole = 0; pole < powerPoleCount; pole++)
		SC4ReadGZSerializable(stream, 0xa8c86142, reinterpret_cast<void **>(&powerPoles[pole]), 0);
	stream.GetUint32(bitWordCount);
	uint32_t i;
	currentGridBits = new uint32_t[bitWordCount];
	for (i = 0; i < bitWordCount; i++)
		stream.GetUint32(currentGridBits[i]);
	wireBits = new uint32_t[bitWordCount];
	for (i = 0; i < bitWordCount; i++)
		stream.GetUint32(wireBits[i]);
	poweredBits = new uint32_t[bitWordCount];
	for (i = 0; i < bitWordCount; i++)
		stream.GetUint32(poweredBits[i]);
	newPoweredBits = new uint32_t[bitWordCount];
	for (i = 0; i < bitWordCount; i++)
		stream.GetUint32(newPoweredBits[i]);
	stream.GetUint8((uint8_t &)unknown_0x2d8);
	stream.GetUint8((uint8_t &)unknown_0x330);
	stream.GetSint32(strikeStartDate);
	stream.GetUint8((uint8_t &)isUpdateNeeded);
	stream.GetUint8((uint8_t &)isNewMonth);
	unknown_0x330 = 0;
	uint32_t value;
	stream.GetUint32(value);
	step = value;
	return true;
}
#pragma code_seg()

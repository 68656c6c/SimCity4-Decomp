
#include <vector>
typedef unsigned int uint32_t;

struct cRZRect
{
	cRZRect(int newLeft, int newTop, int newRight, int newBottom) : left(newLeft), top(newTop), right(newRight), bottom(newBottom) {}
	int left, top, right, bottom;
};
class SpiralIterator_0072BE50
{
public:
	SpiralIterator_0072BE50() : range(0x80000000, 0x80000000, 0x7fffffff, 0x7fffffff), clockwise_0072BE50(true), steps(0)
	{
		Reset(0, 0);
	}
	void SetBounds(int left, int top, int right, int bottom)
	{
		range = cRZRect(left, top, right, bottom);
		if (range.right < range.left)
			range.right = range.left;
		if (range.bottom < range.top)
			range.bottom = range.top;
	}
	void Reset(int x, int z);              // 0x0043FE10
	bool GetNext(int &cellX, int &cellZ);  // 0x00440850
private:
	int x, z;
	int ringX, ringZ;
	cRZRect range;                  // +0x10
	bool clockwise_0072BE50;                 // +0x20
	bool boundsChanged;             // +0x21
	int direction;                  // +0x24
	char state, alongX, finished;   // +0x28
	int steps;                      // +0x2c
};
class cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **object);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
};
class cISC4Lot_0072BE50 : public cIGZUnknown
{
};
class cISC4LotConfiguration_0072BE50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void GetSize(uint32_t &sizeX, uint32_t &sizeZ);   // 0x1c
};
class cISC4LotConfigurationManager_0072BE50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void vfn_0x1c_0072BE50();
	virtual void vfn_0x20_0072BE50();
	virtual void vfn_0x24_0072BE50();
	virtual void vfn_0x28_0072BE50();
	virtual void vfn_0x2c_0072BE50();
	virtual void vfn_0x30_0072BE50();
	virtual void vfn_0x34_0072BE50();
	virtual void vfn_0x38_0072BE50();
	virtual void vfn_0x3c_0072BE50();
	virtual void vfn_0x40_0072BE50();
	virtual void vfn_0x44_0072BE50();
	virtual void vfn_0x48_0072BE50();
	virtual void vfn_0x4c_0072BE50();
	virtual void vfn_0x50_0072BE50();
	virtual void vfn_0x54_0072BE50();
	virtual void CreateGenericLotConfiguration(cISC4LotConfiguration_0072BE50 **configuration, uint32_t type);   // 0x58
};
class cISC4LotDeveloper_0072BE50;
class cISC4BuildingDevelopmentSimulator_0072BE50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void vfn_0x1c_0072BE50();
	virtual void vfn_0x20_0072BE50();
	virtual void vfn_0x24_0072BE50();
	virtual void vfn_0x28_0072BE50();
	virtual void GetAllBuildingTypes(std::vector<unsigned long> &types);   // 0x2c
	virtual void vfn_0x30_0072BE50(); virtual void vfn_0x34_0072BE50(); virtual void vfn_0x38_0072BE50(); virtual void vfn_0x3c_0072BE50();
	virtual void vfn_0x40_0072BE50(); virtual void vfn_0x44_0072BE50(); virtual void vfn_0x48_0072BE50(); virtual void vfn_0x4c_0072BE50();
	virtual void vfn_0x50_0072BE50(); virtual void vfn_0x54_0072BE50(); virtual void vfn_0x58_0072BE50(); virtual void vfn_0x5c_0072BE50();
	virtual void vfn_0x60_0072BE50(); virtual void vfn_0x64_0072BE50(); virtual void vfn_0x68_0072BE50(); virtual void vfn_0x6c_0072BE50();
	virtual void vfn_0x70_0072BE50(); virtual void vfn_0x74_0072BE50(); virtual void vfn_0x78_0072BE50(); virtual void vfn_0x7c_0072BE50();
	virtual void vfn_0x80_0072BE50(); virtual void vfn_0x84_0072BE50(); virtual void vfn_0x88_0072BE50(); virtual void vfn_0x8c_0072BE50();
	virtual cISC4LotDeveloper_0072BE50 *GetLotDeveloper();   // 0x90
};
class cISC4LotDeveloper_0072BE50 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void ConstructDefaultLot(cISC4Lot_0072BE50 *lot, cISC4LotConfiguration_0072BE50 *configuration, uint32_t type, int flags);   // 0x1c
};
extern cISC4LotConfigurationManager_0072BE50 *gLotConfigurationManager_0072BE50;   // 0x00B43D18
extern cISC4BuildingDevelopmentSimulator_0072BE50 *gBuildingDevelopmentSimulator_0072BE50;           // 0x00B43D68
void __cdecl PumpMessages_0072BE50(int milliseconds, int flags);          // 0x005F9140

// (names of these classes, their methods and members are guesses from the use)
class cIPlopperBase_0072BE50
{
public:
	virtual void vfn_0x00_0072BE50();
};
class cILotPlacer_0072BE50
{
public:
	virtual void vfn_0x00_0072BE50();
	virtual void vfn_0x04_0072BE50();
	virtual void vfn_0x08_0072BE50();
	virtual void vfn_0x0c_0072BE50();
	virtual void vfn_0x10_0072BE50();
	virtual void vfn_0x14_0072BE50();
	virtual void vfn_0x18_0072BE50();
	virtual void vfn_0x1c_0072BE50();
	virtual void vfn_0x20_0072BE50();
	virtual void vfn_0x24_0072BE50();
	virtual void vfn_0x28_0072BE50();
	virtual void vfn_0x2c_0072BE50();
	virtual void vfn_0x30_0072BE50();
	virtual void vfn_0x34_0072BE50();
	virtual void vfn_0x38_0072BE50();
	virtual void vfn_0x3c_0072BE50();
	virtual void vfn_0x40_0072BE50();
	virtual void vfn_0x44_0072BE50();
	virtual void vfn_0x48_0072BE50();
	virtual void vfn_0x4c_0072BE50();
	virtual void vfn_0x50_0072BE50();
	virtual void vfn_0x54_0072BE50();
	virtual bool PlaceLot_0072BE50(int cellX, int cellZ, uint32_t sizeX, uint32_t sizeZ, int facing, cISC4Lot_0072BE50 **lot, int plop, int zone,
	                      cISC4LotConfiguration_0072BE50 *configuration);   // 0x58
};
class cLotPlopper_0072BE50 : public cIPlopperBase_0072BE50, public cILotPlacer_0072BE50
{
public:
	void PlopAllBuildings();

	char pad_0x08[0x20 - 0x08];
	cISC4BuildingDevelopmentSimulator_0072BE50 *developmentSimulator;   // 0x20
	int pad_0x24;
	int cellCountX;                                       // 0x28
	int cellCountZ;                                       // 0x2c
};

#pragma code_seg(".text$0072BE50")
void cLotPlopper_0072BE50::PlopAllBuildings()
{
	cISC4LotConfigurationManager_0072BE50 *configurations = gLotConfigurationManager_0072BE50;
	std::vector<unsigned long> types;
	SpiralIterator_0072BE50 spiral;
	spiral.SetBounds(0, 0, cellCountX - 1, cellCountZ - 1);
	spiral.Reset(cellCountX / 2, cellCountZ / 2);
	int count = 0;
	gBuildingDevelopmentSimulator_0072BE50->GetAllBuildingTypes(types);
	for (std::vector<unsigned long>::iterator it = types.begin(); it != types.end(); ++it)
	{
		uint32_t type = *it;
		cISC4LotConfiguration_0072BE50 *configuration;
		configurations->CreateGenericLotConfiguration(&configuration, type);
		uint32_t sizeX, sizeZ;
		configuration->GetSize(sizeX, sizeZ);
		int cellX, cellZ;
		bool found = spiral.GetNext(cellX, cellZ);
		while (found)
		{
			cISC4Lot_0072BE50 *lot = 0;
			if (PlaceLot_0072BE50(cellX, cellZ, sizeX, sizeZ, 0, &lot, 1, 0, configuration))
			{
				developmentSimulator->GetLotDeveloper()->ConstructDefaultLot(lot, configuration, type, 0);
				lot->Release();
				for (uint32_t i = sizeX + 1; i > 0; i--)
					spiral.GetNext(cellX, cellZ);
				if (++count % 16 == 0)
					PumpMessages_0072BE50(100, 1);
				break;
			}
			found = spiral.GetNext(cellX, cellZ);
		}
		if (!found)
			break;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

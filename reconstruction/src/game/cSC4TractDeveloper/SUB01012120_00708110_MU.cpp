// cSC4TractDeveloper_00708110::ProposeForLots: proposes a new building of the same size for every lot that is suitable
#include <vector>
#include <map>
#include <set>

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef signed char int8_t;

struct SC4Rect
{
	int left, top, right, bottom;
	int Width() const { return right - left + 1; }
	int Height() const { return bottom - top + 1; }
};
// cISC4BuildingDevelopmentSimulator::ConstructionProfile; only the fields read here are known, the size comes from the frame
struct ConstructionProfile
{
	int purpose;
	char pad_0x04[0xc];
	uint8_t minLandValue, maxLandValue;               // +0x10
	char pad_0x12[0x24 - 0x12];
};
struct BuildingClass_00708110 { int purpose; int wealth; };
class cISC4LotConfiguration
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual void GetSize(uint32_t &width, uint32_t &depth);   // +0x1c
	virtual float GetMaximumSlope();   // +0x20
	virtual float GetMinimumSlope();   // +0x24
	virtual void vfn_0x28();
	virtual uint8_t GetGrowthStage();   // +0x2c
};
class cISC4Lot
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual cISC4LotConfiguration *GetLotConfiguration();   // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual bool GetBoundingRect(SC4Rect &rect);   // +0x38
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual float GetSlope();   // +0x48
	virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual bool GetLocation(int &x, int &z);   // +0x54
	virtual bool GetSize(uint8_t &width, uint8_t &depth);   // +0x58
	virtual int GetFacing();   // +0x5c
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68_00708110(); virtual void vfn_0x6c();
	virtual bool HasRoadAccess();   // +0x70
	virtual bool HasOrganicRoadAccess(int purpose);   // +0x74
	virtual void vfn_0x78_00708110(); virtual void vfn_0x7c_00708110(); virtual void vfn_0x80_00708110();
	virtual int GetState();   // +0x84
	virtual void vfn_0x88_00708110(); virtual void vfn_0x8c_00708110(); virtual void vfn_0x90_00708110();
	virtual bool IsInLivableState();   // +0x94
	virtual bool HasCapacity();   // +0x98
	virtual void vfn_0x9c();
	virtual uint32_t GetDaysSinceLastStateChange();   // +0xa0
	virtual void vfn_0xa4_00708110(); virtual void vfn_0xa8_00708110();
	virtual bool IsHistorical();   // +0xac
	virtual void vfn_0xb0_00708110(); virtual void vfn_0xb4_00708110();
	virtual uint32_t GetBuildingType(bool flag);   // +0xb8
};
class cISC4BuildingDevelopmentSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
	virtual void vfn_0x64(); virtual void vfn_0x68_00708110(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74_00708110();
	virtual void vfn_0x78_00708110(); virtual void vfn_0x7c_00708110(); virtual void vfn_0x80_00708110(); virtual void vfn_0x84_00708110(); virtual void vfn_0x88_00708110();
	virtual void vfn_0x8c_00708110(); virtual void vfn_0x90_00708110(); virtual void vfn_0x94_00708110(); virtual void vfn_0x98_00708110();
	virtual const BuildingClass_00708110 *vfn_0x9c(uint32_t buildingType);   // +0x9c
};
class cISC4LandValueSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual uint8_t GetLandValue(int x, int z);   // +0x18
};
class cISC4LotManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
	virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual int vfn_0x50(int x, int z, int width, int depth, int a, int b, int c);   // +0x50
};
class cISC4ZoneManager
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual int GetZoneType(int x, int z);   // +0x30
};
// result of slot 0x34 of the traffic simulator
class cTrafficCellMap_00708110
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual bool vfn_0x1c(int x, int z);   // +0x1c
};
class cISC4TrafficSimulator
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
	virtual cTrafficCellMap_00708110 *vfn_0x34();   // +0x34
};
class cISC4GrowthDeveloper
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
	virtual void vfn_0x14(); virtual void vfn_0x18();
	virtual int GetPurpose();   // +0x1c
	virtual void vfn_0x20();
	virtual void GetConstructionInfo(ConstructionProfile &profile);   // +0x24
};
struct tProposal_00708110
{
	int kind;
	cISC4Lot *lot;                                    // +0x04
	int x, z;                                         // +0x08
	int facing;                                       // +0x10
	uint8_t width, depth;                             // +0x14
};
bool PurposeMatchesZone_00708110(int purpose, int zone);           // 0x00695390
bool ZoneAllowsGrowthStage_00708110(int stage, int zone);          // 0x00695340
tProposal_00708110 *NewProposal_00708110();                             // 0x00707D90
void DeleteProposal_00708110(tProposal_00708110 *proposal);             // 0x00707320
class cSC4TractDeveloper_00708110
{
public:
	int ProposeForLots();
	int IsLotSuitable(cISC4Lot *lot, bool useCache);  // 0x00707A60
	void FindNetworks_00708110(tProposal_00708110 *proposal);           // 0x00705040
	int EvaluateProposal_00708110(cISC4LotConfiguration *configuration, tProposal_00708110 *proposal, int mode);   // 0x00706500

	char pad_0x00[0x1c];
	cISC4BuildingDevelopmentSimulator *buildingDevelopmentSim;   // +0x1c
	cISC4LandValueSimulator *landValueSim;            // +0x20
	char pad_0x24[8];
	cISC4LotManager *lotManager;                      // +0x2c
	char pad_0x30[8];
	cISC4TrafficSimulator *trafficSim;                // +0x38
	cISC4ZoneManager *zoneManager;                    // +0x3c
	char pad_0x40[0x6c - 0x40];
	bool anyWealth;                                   // +0x6c
	char pad_0x6d[0x80 - 0x6d];
	cISC4GrowthDeveloper *growthDeveloper;            // +0x80
	char pad_0x84[8];
	int stage;                                        // +0x8c
	char pad_0x90[8];
	int wealth;                                       // +0x98
	int purpose;                                      // +0x9c
	char pad_0xa0[0xcc - 0xa0];
	std::set<cISC4Lot *> lots;                        // +0xcc
	std::set<cISC4LotConfiguration *> configurations; // +0xd8
	std::vector<tProposal_00708110 *> proposals;               // +0xe4
	char pad_0xf0[8];
	int rejectedLandValue;                            // +0xf8
	char pad_0xfc[0x108 - 0xfc];
	bool hasUsableLot;                                // +0x108
	char pad_0x109[3];
	std::map<cISC4Lot *, int> lotResults;             // +0x10c
	char pad_0x118[0x170 - 0x118];
	std::vector<std::vector<unsigned long> > outcomeCounts;   // +0x170, 13 rows (0x0070D130); [3] = these proposals, [8] = lot tests
};
// body of 0x00707A60, matched out of line with the same statements; GetZoneType returns an int here (0x00708110 passes it on
// unextended), so the sign extension of its low byte shows the int8_t local
inline int cSC4TractDeveloper_00708110::IsLotSuitable(cISC4Lot *lot, bool useCache)
{
	if (useCache)
	{
		std::map<cISC4Lot *, int>::iterator cached = lotResults.find(lot);
		if (cached != lotResults.end())
			return (*cached).second;
	}
	int x, z;
	ConstructionProfile profile;
	int result = 0x1b;
	lot->GetLocation(x, z);
	growthDeveloper->GetConstructionInfo(profile);
	int8_t zone = zoneManager->GetZoneType(x, z);
	if (!PurposeMatchesZone_00708110(profile.purpose, zone))
		result = 6;
	if (result == 0x1b)
	{
		if (useCache && lot->IsInLivableState() && lot->GetDaysSinceLastStateChange() < 180)
			result = 0x13;
	}
	if (result == 0x1b)
	{
		if (profile.minLandValue || profile.maxLandValue)
		{
			int value = landValueSim->GetLandValue(x, z);
			if (value < profile.minLandValue || value > profile.maxLandValue)
			{
				rejectedLandValue = value;
				result = 0x16;
			}
		}
	}
	if (result == 0x1b)
	{
		int state = lot->GetState();
		if (state == 2 || state >= 5)
			result = 4;
	}
	if (result == 0x1b)
	{
		SC4Rect bounds;
		lot->GetBoundingRect(bounds);
		int test = lotManager->vfn_0x50(bounds.left, bounds.top, bounds.Width(), bounds.Height(), 0, 0, 0);
		if (test != 8 && test != 7)
		{
			switch (test)
			{
			case 0: result = 0; break;
			case 1: result = 4; break;
			case 2: result = 6; break;
			case 3: result = 3; break;
			default: result = 0; break;
			}
		}
	}
	if (result == 0x1b && lot->HasCapacity())
	{
		uint32_t building = lot->GetBuildingType(false);
		if (building)
		{
			const BuildingClass_00708110 *type = buildingDevelopmentSim->vfn_0x9c(building);
			if (type->purpose == 5 || (type->purpose == 7 && purpose == 6))
				result = 0xf;
			else
			{
				if (useCache)
				{
					if (!anyWealth && wealth != type->wealth)
						result = 0x10;
					if (result == 0x1b)
					{
						if (wealth < type->wealth || (type->purpose != purpose && wealth <= type->wealth))
							result = 0x10;
					}
				}
				if (result == 0x1b)
				{
					if (lot->IsHistorical())
						result = 0x12;
				}
				if (result == 0x1b)
				{
					cISC4LotConfiguration *configuration = lot->GetLotConfiguration();
					if (configuration)
					{
						uint8_t oldStage = configuration->GetGrowthStage();
						bool higher = type->wealth == wealth ? stage > oldStage : stage >= oldStage;
						if (!higher)
							result = 0x11;
					}
				}
			}
		}
		else
			result = 4;
	}
	if (result == 0x1b)
	{
		int lotPurpose = growthDeveloper->GetPurpose();
		bool accessible;
		if (lotPurpose != 1)
		{
			if (lotPurpose > 5 && lotPurpose <= 8)
				accessible = lot->HasOrganicRoadAccess(lotPurpose);
			else
				accessible = lot->HasRoadAccess();
		}
		else
			accessible = trafficSim->vfn_0x34()->vfn_0x1c(x, z);
		if (!accessible)
			result = 0x15;
	}
	if (useCache)
		lotResults[lot] = result;
	++outcomeCounts[8][result];
	return result;
}
#pragma code_seg(".text$00708110")
int cSC4TractDeveloper_00708110::ProposeForLots()
{
	int best = 0;
	for (std::set<cISC4Lot *>::iterator it = lots.begin(); it != lots.end(); ++it)
	{
		cISC4Lot *lot = *it;
		int result = IsLotSuitable(lot, true);
		if (lot->GetState() != 3 && result != 6)
			hasUsableLot = true;
		int x, z;
		lot->GetLocation(x, z);
		if (result != 0x1b)
		{
			if (result > best)
				best = result;
		}
		else
		{
			uint8_t lotWidth, lotDepth;
			lot->GetSize(lotWidth, lotDepth);
			float slope = lot->GetSlope();
			for (std::set<cISC4LotConfiguration *>::iterator current = configurations.begin(); current != configurations.end(); ++current)
			{
				cISC4LotConfiguration *configuration = *current;
				uint32_t width, depth;
				configuration->GetSize(width, depth);
				if (width == lotWidth && depth == lotDepth)
				{
					int stage = configuration->GetGrowthStage();
					if (ZoneAllowsGrowthStage_00708110(stage, zoneManager->GetZoneType(x, z)))
					{
						float minimum = configuration->GetMinimumSlope();
						float maximum = configuration->GetMaximumSlope();
						if (minimum <= slope && slope <= maximum)
						{
							tProposal_00708110 *proposal = NewProposal_00708110();
							proposal->kind = 2;
							proposal->lot = lot;
							lot->GetLocation(proposal->x, proposal->z);
							proposal->width = lotWidth;
							proposal->depth = lotDepth;
							proposal->facing = lot->GetFacing();
							FindNetworks_00708110(proposal);
							int proposed = EvaluateProposal_00708110(configuration, proposal, 0);
							if (proposed > best)
								best = proposed;
							if (proposed == 0x1b)
							{
								proposals.push_back(proposal);
								++outcomeCounts[3][0x1b];
								break;
							}
							DeleteProposal_00708110(proposal);
						}
						else
						{
							++outcomeCounts[3][10];
							// codegen-only: both arms are the same statement and the test leaves no code; that the raise to 10 stood here twice is inferred
							// from the registers only (5 in esi at 0x007084AF, the set iterator in esi)
							if ((int)lot > 0)
							{
								if (best < 10)
									best = 10;
							}
							else
							{
								if (best < 10)
									best = 10;
							}
						}
					}
					else
					{
						++outcomeCounts[3][6];
						if (best < 6)
							best = 6;
					}
				}
				else
				{
					++outcomeCounts[3][5];
					if (best < 5)
						best = 5;
				}
			}
		}
	}
	return best;
}
#pragma code_seg()

// Rebuilds the capacity maps (growth cell count at +0x10c, maximum capacity at +0x120) for the tracts under an area of cells.
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;

#include "cRZRect.h"

// walks the cells of an area row by row; as in the matched 0x0072E6A0
class cScanningIterator_006B4B90
{
public:
	cScanningIterator_006B4B90() : x(0), z(0), step(1), area((int)0x80000000, (int)0x80000000, 0x7fffffff, 0x7fffffff)
	{
		Start(0, 0);
	}
	void SetArea(int left, int top, int right, int bottom)
	{
		area = cRZRect(left, top, right, bottom);
		if (area.right < area.left)
			area.right = area.left;
		if (area.bottom < area.top)
			area.bottom = area.top;
	}
	void Start(int startX, int startZ)
	{
		x = startX;
		z = startZ;
		state = 0;
		if (!area.ContainsInclusive(x, z))
			state = 2;
	}
	bool GetNext(int &cellX, int &cellZ)
	{
		if (state == 2)
			return false;
		if (state == 0)
			state = 1;
		else
		{
			x += step;
			if (x > area.right)
			{
				x = area.left;
				z += step;
				if (z > area.bottom)
				{
					state = 2;
					return false;
				}
			}
		}
		cellX = x;
		cellZ = z;
		return true;
	}
	char state;               // 0 not started, 1 running, 2 done
	int x, z;                 // +0x04
	int step;                 // +0x0c
	cRZRect area;             // +0x10
};
template <class T> class cSC4SimGrid_006B4B90
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_006B4B90(); virtual void vfn_0x24_006B4B90(); virtual void vfn_0x28_006B4B90();
	virtual int GetTractShift();    // +0x2c, the method name is inferred
	virtual int GetTractCountX();   // +0x30
	virtual int GetTractCountZ();   // +0x34
	virtual void vfn_0x38_006B4B90(); virtual void vfn_0x3c_006B4B90();
	    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60_006B4B90(); virtual void vfn_0x64_006B4B90();
	virtual void SetTractValue(int x, int z, T value);   // +0x68
};
class cISC4ZoneManager_006B4B90
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual char GetZoneType(int x, int z);   // +0x30
};
class cISC4BuildingDevelopmentSimulator_006B4B90
{
public:
	struct ConstructionProfile_006B4B90
	{
		int zone;             // +0x00
		int field_0x04, field_0x08, field_0x0c;
		bool field_0x10, field_0x11;
		int field_0x14[4];    // TODO(layout): only the size of the frame object is known
	};
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_g0(); virtual void vfn_g1(); virtual void vfn_g2(); virtual void vfn_g3();
	virtual void vfn_h0(); virtual void vfn_h1(); virtual void vfn_h2(); virtual void vfn_h3();
	virtual void vfn_i0(); virtual void vfn_i1(); virtual void vfn_i2(); virtual void vfn_i3();
	virtual void vfn_j0(); virtual void vfn_j1(); virtual void vfn_j2(); virtual void vfn_j3();
	virtual void vfn_k0(); virtual void vfn_k1(); virtual void vfn_k2(); virtual void vfn_k3();
	virtual void vfn_0xb0_006B4B90();
	virtual float GetMaxCapacity(int zone, int purpose, int wealth);   // +0xb4
};
bool IsZoneSuitable_006B4B90(int neededZone, int zone);   // 0x00695390, the name is inferred

inline int RoundToInt_006B4B90(const float &value)
{
	float shifted = value + 12582912.0f;
	return *(int *)&shifted - 0x4B400000;
}

class cSC4GrowthDeveloper_006B4B90
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20_006B4B90();
	virtual void GetConstructionInfo_006B4B90(cISC4BuildingDevelopmentSimulator_006B4B90::ConstructionProfile_006B4B90 &profile) const;   // +0x24
	void UpdateMaxCapacityMap(const cRZRect &cells);   // the name is inferred

	char pad_0x04[0x18];
	cISC4BuildingDevelopmentSimulator_006B4B90 *simulator;   // +0x1c
	char pad_0x20[0x0c];
	cISC4ZoneManager_006B4B90 *zoneManager;                  // +0x2c
	char pad_0x30[8];
	int purpose;                                    // +0x38
	int wealth;                                     // +0x3c
	char pad_0x40[0xcc];
	cSC4SimGrid_006B4B90<uint16_t> *cellCountMap;            // +0x10c
	char pad_0x110[0x10];
	cSC4SimGrid_006B4B90<uint16_t> *maxCapacityMap;          // +0x120
};
#pragma code_seg(".text$006B4B90")
void cSC4GrowthDeveloper_006B4B90::UpdateMaxCapacityMap(const cRZRect &cells)
{
	int shift = maxCapacityMap->GetTractShift();
	int left = cells.left >> shift;
	int top = cells.top >> shift;
	int right = cells.right >> shift;
	int bottom = cells.bottom >> shift;
	if (right > maxCapacityMap->GetTractCountX() - 1)
		right = maxCapacityMap->GetTractCountX() - 1;
	if (bottom > maxCapacityMap->GetTractCountZ() - 1)
		bottom = maxCapacityMap->GetTractCountZ() - 1;
	cISC4BuildingDevelopmentSimulator_006B4B90::ConstructionProfile_006B4B90 profile;
	GetConstructionInfo_006B4B90(profile);
	cScanningIterator_006B4B90 tracts;
	tracts.SetArea(left, top, right, bottom);
	tracts.Start(left, top);
	int tractX, tractZ;
	while (tracts.GetNext(tractX, tractZ))
	{
		float capacity = 0.0f;
		int minX = tractX << shift;
		int minZ = tractZ << shift;
		int maxX = ((tractX + 1) << shift) - 1;
		int maxZ = ((tractZ + 1) << shift) - 1;
		cScanningIterator_006B4B90 iterator;
		iterator.SetArea(minX, minZ, maxX, maxZ);
		iterator.Start(minX, minZ);
		int count = 0;
		int x, z;
		while (iterator.GetNext(x, z))
		{
			int zone = zoneManager->GetZoneType(x, z);
			if (IsZoneSuitable_006B4B90(profile.zone, zone))
			{
				++count;
				capacity += simulator->GetMaxCapacity(zone, purpose, wealth);
			}
		}
		cellCountMap->SetTractValue(tractX, tractZ, count);
		maxCapacityMap->SetTractValue(tractX, tractZ, RoundToInt_006B4B90(capacity));
	}
}
#pragma code_seg()

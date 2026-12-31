#include <list>
#include <vector>
#include "cS3DVector3.h"
#include "cISC4Occupant.h"

class cISCPropertyHolder;
bool GetPropertyValue_006F9BF0(cISCPropertyHolder *holder, unsigned int id, float &value);          // 0x5FD4F0
bool GetPropertyValue_006F9BF0(cISCPropertyHolder *holder, unsigned int id, unsigned int &value);   // 0x5FD480

struct cCell_006F9BF0 { int x, z; };
typedef std::list<cCell_006F9BF0> tCellList_006F9BF0;

// grid of coverage strengths, 0 to 255 per cell
class cCoverageMap_006F9BF0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual int GetCellCountX();                       // +0x30
	virtual int GetCellCountZ();                       // +0x34
	virtual float GetCellSize();                       // +0x38
	virtual void vfn_0x3c();
	virtual float vfn_0x40();
	virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual unsigned char GetCellValue(int x, int z);   // +0x58
	virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void SetCellValue(int x, int z, unsigned char value);   // +0x68
};
class cPopulationMap_006F9BF0
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual unsigned short GetCellValue(int x, int z);  // +0x58
};
class cSC4ResidentialSimulator_006F9BF0
{
public:
	void GetCellsInRange_006F9BF0(cISC4Occupant *occupant, float radius, float cellSize, int cellCountX, int cellCountZ, tCellList_006F9BF0 *cells);   // 0x6F7E00
	void AddCoverage(std::vector<cCoverageMap_006F9BF0 *> &maps, int mapIndex, cISC4Occupant *occupant, unsigned int radiusProperty,
		float radiusFactor, unsigned int strengthProperty, unsigned int divisor, int *newlyCovered);
	char pad_0x00[0x48];
	cPopulationMap_006F9BF0 *populationMaps[3];                  // +0x48, one per wealth level
};
#pragma code_seg(".text$006F9BF0")
void cSC4ResidentialSimulator_006F9BF0::AddCoverage(std::vector<cCoverageMap_006F9BF0 *> &maps, int mapIndex, cISC4Occupant *occupant, unsigned int radiusProperty,
	float radiusFactor, unsigned int strengthProperty, unsigned int divisor, int *newlyCovered)
{
	cCoverageMap_006F9BF0 *map = maps[mapIndex];
	cISCPropertyHolder *properties = occupant->AsPropertyHolder();
	float radius;
	unsigned int strength;
	if (GetPropertyValue_006F9BF0(properties, radiusProperty, radius) && GetPropertyValue_006F9BF0(properties, strengthProperty, strength))
	{
		cS3DVector3 position;
		occupant->GetPosition(reinterpret_cast<cS3DVector3 *>(&position));
		map->vfn_0x40();
		radius *= radiusFactor;
		if (radius > 0.0f)
		{
			tCellList_006F9BF0 cells;
			cells.clear();
			GetCellsInRange_006F9BF0(occupant, radius, map->GetCellSize(), map->GetCellCountX(), map->GetCellCountZ(), &cells);
			for (tCellList_006F9BF0::iterator it = cells.begin(), end = cells.end(); it != end; ++it)
			{
				int x = it->x;
				int z = it->z;
				unsigned char oldValue = map->GetCellValue(x, z);
				unsigned short newValue = static_cast<unsigned short>(strength / divisor + oldValue);
				if (newValue > 255)
					newValue = 255;
				map->SetCellValue(x, z, newValue);
				if (oldValue == 0)
				{
					for (int i = 0; i < mapIndex; ++i)
					{
						if (maps[i]->GetCellValue(x, z) > 0)
							goto nextCell;
					}
					{
						int population = 0;
						for (int wealth = 0; wealth < 3; ++wealth)
							population += populationMaps[wealth]->GetCellValue(x, z);
						*newlyCovered += population;
					}
				}
			nextCell:;
			}
		}
	}
}
#pragma code_seg()

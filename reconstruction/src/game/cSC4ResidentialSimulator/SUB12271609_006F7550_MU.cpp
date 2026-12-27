//@@block 006F7550
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
template <class T> class cSC4SimGrid_006F7550
{
public:
	V4 V4 V1 V1
	virtual int GetCellsPerTract();                              // +0x28: city cells per tract and side
	V1
	virtual unsigned long GetTractCountX();                      // +0x30
	virtual unsigned long GetTractCountZ();                      // +0x34
	V4 V4
	virtual T GetTractValue(unsigned long x, unsigned long z);   // +0x58
};
class cSC4ResidentialSimulator_006F7550
{
public:
	V16
	virtual int GetPopulation_006F7550();                                 // +0x40
	bool GetHQMinAndMaxCellCoords(unsigned long &minX, unsigned long &minZ, unsigned long &maxX, unsigned long &maxZ, float &minValue, float &maxValue);
	float GetTractQuotient_006F7550(cSC4SimGrid_006F7550<float> **values, cSC4SimGrid_006F7550<unsigned short> **populations, unsigned long x, unsigned long z);   // 0x006F6FC0

	char pad_0x04[0x48 - 4];
	cSC4SimGrid_006F7550<unsigned short> *populationGrids[3];                     // +0x48: by wealth
	char pad_0x54[0x88 - 0x54];
	cSC4SimGrid_006F7550<float> *hqGrids[3];                                      // +0x88: by wealth
};
#pragma code_seg(".text$006F7550")
// the city cells in the middle of the populated grid cells with the lowest and the highest health (HQ)
bool cSC4ResidentialSimulator_006F7550::GetHQMinAndMaxCellCoords(unsigned long &minX, unsigned long &minZ, unsigned long &maxX, unsigned long &maxZ, float &minValue, float &maxValue)
{
	if (!GetPopulation_006F7550())
	{
		minX = maxX = 0;
		minZ = maxZ = 0;
		minValue = 0.0f;
		maxValue = 0.0f;
		return false;
	}

	unsigned long width = hqGrids[0]->GetTractCountX();
	unsigned long height = hqGrids[0]->GetTractCountZ();
	minValue = 200.0f;
	maxValue = -200.0f;
	unsigned long lowestX, lowestZ, highestX, highestZ;
	for (unsigned long x = 0; x < width; x++)
	{
		for (unsigned long z = 0; z < height; z++)
		{
			if (populationGrids[0]->GetTractValue(x, z) || populationGrids[1]->GetTractValue(x, z) || populationGrids[2]->GetTractValue(x, z))
			{
				float value = GetTractQuotient_006F7550(hqGrids, populationGrids, x, z);
				if (value < minValue)
				{
					minValue = value;
					lowestX = x;
					lowestZ = z;
				}
				if (value > maxValue)
				{
					maxValue = value;
					highestX = x;
					highestZ = z;
				}
			}
		}
	}

	minX = lowestX * hqGrids[0]->GetCellsPerTract() + hqGrids[0]->GetCellsPerTract() / 2;
	minZ = lowestZ * hqGrids[0]->GetCellsPerTract() + hqGrids[0]->GetCellsPerTract() / 2;
	maxX = highestX * hqGrids[0]->GetCellsPerTract() + hqGrids[0]->GetCellsPerTract() / 2;
	maxZ = highestZ * hqGrids[0]->GetCellsPerTract() + hqGrids[0]->GetCellsPerTract() / 2;
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

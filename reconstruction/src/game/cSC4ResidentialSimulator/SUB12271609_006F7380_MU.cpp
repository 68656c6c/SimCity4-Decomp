template <class T> class cSC4SimGrid_006F7380
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24();
	virtual int GetCellsPerTract();                              // +0x28: city cells per tract and side
	virtual void vfn_0x2c();
	virtual unsigned long GetTractCountX();                      // +0x30
	virtual unsigned long GetTractCountZ();                      // +0x34
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual T GetTractValue(unsigned long x, unsigned long z);   // +0x58
};
class cSC4ResidentialSimulator_006F7380
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual int GetPopulation_006F7380();                                 // +0x40
	bool GetEQMinAndMaxCellCoords(unsigned long &minX, unsigned long &minZ, unsigned long &maxX, unsigned long &maxZ, float &minValue, float &maxValue);
	float GetTractQuotient_006F7380(cSC4SimGrid_006F7380<float> **values, cSC4SimGrid_006F7380<unsigned short> **populations, unsigned long x, unsigned long z);   // 0x006F6FC0

	char pad_0x04[0x48 - 4];
	cSC4SimGrid_006F7380<unsigned short> *populationGrids[3];                     // +0x48: by wealth
	char pad_0x54[0x7c - 0x54];
	cSC4SimGrid_006F7380<float> *eqGrids[3];                                      // +0x7c: by wealth
};
#pragma code_seg(".text$006F7380")
// the city cells in the middle of the populated grid cells with the lowest and the highest education (EQ)
bool cSC4ResidentialSimulator_006F7380::GetEQMinAndMaxCellCoords(unsigned long &minX, unsigned long &minZ, unsigned long &maxX, unsigned long &maxZ, float &minValue, float &maxValue)
{
	if (!GetPopulation_006F7380())
	{
		minX = maxX = 0;
		minZ = maxZ = 0;
		minValue = 0.0f;
		maxValue = 0.0f;
		return false;
	}

	unsigned long width = eqGrids[0]->GetTractCountX();
	unsigned long height = eqGrids[0]->GetTractCountZ();
	minValue = 200.0f;
	maxValue = -200.0f;
	unsigned long lowestX, lowestZ, highestX, highestZ;
	for (unsigned long x = 0; x < width; x++)
	{
		for (unsigned long z = 0; z < height; z++)
		{
			if (populationGrids[0]->GetTractValue(x, z) || populationGrids[1]->GetTractValue(x, z) || populationGrids[2]->GetTractValue(x, z))
			{
				float value = GetTractQuotient_006F7380(eqGrids, populationGrids, x, z);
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

	minX = lowestX * eqGrids[0]->GetCellsPerTract() + eqGrids[0]->GetCellsPerTract() / 2;
	minZ = lowestZ * eqGrids[0]->GetCellsPerTract() + eqGrids[0]->GetCellsPerTract() / 2;
	maxX = highestX * eqGrids[0]->GetCellsPerTract() + eqGrids[0]->GetCellsPerTract() / 2;
	maxZ = highestZ * eqGrids[0]->GetCellsPerTract() + eqGrids[0]->GetCellsPerTract() / 2;
	return true;
}
#pragma code_seg()

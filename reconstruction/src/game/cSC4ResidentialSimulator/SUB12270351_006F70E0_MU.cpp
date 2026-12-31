struct cUint16Grid_006F70E0_006F70E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual unsigned short Get(unsigned x, unsigned y); };   // +0x58
struct cFloatGrid_006F70E0_006F70E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual float Get(unsigned x, unsigned y); };             // +0x58
struct cOutputGrid_006F70E0_006F70E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual unsigned Width(); virtual unsigned Height();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void Set(unsigned x, unsigned y, float value); };
struct cCountGrids_006F70E0_006F70E0 { cUint16Grid_006F70E0_006F70E0 *grid[3]; };
struct cWeightGrids_006F70E0_006F70E0 { cFloatGrid_006F70E0_006F70E0 *grid[3]; };
#pragma code_seg(".text$006F70E0")
// weighted average of three count grids per cell, truncated to a whole number
void __stdcall FUN_006f70e0_006F70E0(cWeightGrids_006F70E0_006F70E0 *weights, cCountGrids_006F70E0_006F70E0 *counts, cOutputGrid_006F70E0_006F70E0 *output, float *minimum, float *maximum)
{
	float lowest = 255.0f;
	float highest = 0.0f;
	for (unsigned x = 0; x < output->Width(); x++)
	{
		for (unsigned y = 0; y < output->Height(); y++)
		{
			unsigned short total = counts->grid[0]->Get(x, y) + counts->grid[1]->Get(x, y) + counts->grid[2]->Get(x, y);
			int average;
			if (total)
			{
				average = (int)(((weights->grid[0]->Get(x, y) * counts->grid[0]->Get(x, y)) + (weights->grid[1]->Get(x, y) * counts->grid[1]->Get(x, y)) + (weights->grid[2]->Get(x, y) * counts->grid[2]->Get(x, y))) / total);
			}
			else
			{
				average = 0;
			}
			float value = (float)average;
			if (lowest > value)
				lowest = value;
			if (highest < value)
				highest = value;
			output->Set(x, y, value);
		}
	}
	if (minimum)
		*minimum = lowest;
	if (maximum)
		*maximum = highest;
}
#pragma code_seg()

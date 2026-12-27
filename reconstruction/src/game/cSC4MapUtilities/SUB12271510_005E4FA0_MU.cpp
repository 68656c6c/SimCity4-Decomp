// cSC4MapUtilities::FloodFillDistanceSetup_005E4FA0: marks each cell of the destination
// grid 0 where the source grid (at its own resolution) holds the given value,
// 0xFF elsewhere. As in the original, every cell of a row is written to the
// row's first byte.
#include <vector>

typedef std::vector<std::vector<unsigned char> > tCellRows_005E4FA0;

// TODO(layout): the 8-bit simulation grid interface; only the slots used here are named
class cISC4SimGrid8_005E4FA0
{
public:
	virtual void vfn_0x00_005E4FA0(); virtual void vfn_0x04_005E4FA0(); virtual void vfn_0x08_005E4FA0(); virtual void vfn_0x0c_005E4FA0();
	virtual void vfn_0x10_005E4FA0(); virtual void vfn_0x14_005E4FA0(); virtual void vfn_0x18_005E4FA0(); virtual void vfn_0x1c_005E4FA0();
	virtual void vfn_0x20_005E4FA0(); virtual void vfn_0x24_005E4FA0(); virtual void vfn_0x28_005E4FA0();
	virtual int GetResolutionShift();   // +0x2c
	virtual int GetRowCount();          // +0x30
	virtual int GetColumnCount();       // +0x34
	virtual void vfn_0x38_005E4FA0(); virtual void vfn_0x3c_005E4FA0();
	virtual void vfn_0x40_005E4FA0(); virtual void vfn_0x44_005E4FA0(); virtual void vfn_0x48_005E4FA0(); virtual void vfn_0x4c_005E4FA0();
	virtual void vfn_0x50_005E4FA0(); virtual void vfn_0x54_005E4FA0(); virtual void vfn_0x58_005E4FA0(); virtual void vfn_0x5c_005E4FA0();
	virtual tCellRows_005E4FA0 *GetCells();               // +0x60
	virtual const tCellRows_005E4FA0 *GetCellsConst();    // +0x64
};

#pragma code_seg(".text$005E4FA0")
void FloodFillDistanceSetup_005E4FA0(cISC4SimGrid8_005E4FA0 *dst, cISC4SimGrid8_005E4FA0 *src, unsigned char value)
{
	if (src && dst)
	{
		tCellRows_005E4FA0 *dstRows = dst->GetCells();
		int rows = dst->GetRowCount();
		int columns = dst->GetColumnCount();
		int shift = dst->GetResolutionShift() - src->GetResolutionShift();
		const tCellRows_005E4FA0 *srcRows = src->GetCellsConst();
		for (int y = 0; y < rows; y++)
		{
			for (int x = 0; x < columns; x++)
			{
				unsigned char *cell = &(*dstRows)[y][0];
				int result;
				if (shift == 0)
				{
					if ((*srcRows)[y][0] == value)
						result = 0;
					else
						result = 0xFF;
					*cell = result;
				}
				else if (shift < 0)
				{
					result = (*srcRows)[y >> -shift][x >> -shift] == value ? 0 : 0xFF;
					*cell = result;
				}
				else
				{
					result = 0xFF;
					int yEnd = (y + 1) << shift;
					int xStart = x << shift;
					int xEnd = (x + 1) << shift;
					for (int sy = y << shift; sy < yEnd; sy++)
					{
						for (int sx = xStart; sx < xEnd; sx++)
						{
							if ((*srcRows)[sy][sx] == value)
							{
								result = 0;
								sy = yEnd;
								sx = xEnd;
							}
						}
					}
					*cell = result;
				}
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

// Sets or clears one flag of the terrain cells inside a rectangle (names inferred).
struct cCellRect_00741F90 { int left, top, right, bottom; };
struct cCellFlags_00741F90 { unsigned short field_0x0 : 14; unsigned short isLocked : 1; unsigned short field_0xf : 1; };
struct cTerrainCell_00741F90 { char pad_0x00[0x22]; cCellFlags_00741F90 flags; };
class cCellGrid_00741F90
{
public:
	void SetLocked(cCellRect_00741F90 *area, bool locked);

	char pad_0x00[0x38];
	int width;              // +0x38
	char pad_0x3c[0x6c - 0x3c];
	cTerrainCell_00741F90 *cells;    // +0x6c
};
#pragma code_seg(".text$00741F90")
void cCellGrid_00741F90::SetLocked(cCellRect_00741F90 *area, bool locked)
{
	for (int z = area->top; z <= area->bottom; z++)
	{
		for (int x = area->left; x <= area->right; x++)
		{
			int index = z * width + x;
			if (locked)
				cells[index].flags.isLocked = 1;
			else
				cells[index].flags.isLocked = 0;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

// flags: o1
// cGZWinGrid_009AA477 slot 44 (cGZWinGrid_009AA477::AddCellToSelection by the class tables): selects or deselects one cell.
#include <list>
typedef int int32_t;

struct cGridCell_009AA477
{
	cGridCell_009AA477(int32_t col, int32_t row) : col(col), row(row) {}
	int32_t col, row;
};
typedef std::list<cGridCell_009AA477> cGridCellList_009AA477;

class cGZWinGrid_009AA477
{
public:
	virtual void vfn_0x00_009AA477(); virtual void vfn_0x04_009AA477(); virtual void vfn_0x08_009AA477(); virtual void vfn_0x0c_009AA477();
	virtual void vfn_0x10_009AA477(); virtual void vfn_0x14_009AA477(); virtual void vfn_0x18_009AA477(); virtual void vfn_0x1c_009AA477();
	virtual void vfn_0x20_009AA477(); virtual void vfn_0x24_009AA477(); virtual void vfn_0x28_009AA477(); virtual void vfn_0x2c_009AA477();
	virtual void vfn_0x30_009AA477(); virtual void vfn_0x34_009AA477(); virtual void vfn_0x38_009AA477(); virtual void vfn_0x3c_009AA477();
	virtual void vfn_0x40_009AA477(); virtual void vfn_0x44_009AA477(); virtual void vfn_0x48_009AA477(); virtual void vfn_0x4c_009AA477();
	virtual void vfn_0x50_009AA477(); virtual void vfn_0x54_009AA477(); virtual void vfn_0x58_009AA477(); virtual void vfn_0x5c_009AA477();
	virtual void vfn_0x60_009AA477(); virtual void vfn_0x64_009AA477(); virtual void vfn_0x68_009AA477(); virtual void vfn_0x6c_009AA477();
	virtual void vfn_0x70_009AA477(); virtual void vfn_0x74_009AA477(); virtual void vfn_0x78_009AA477(); virtual void vfn_0x7c_009AA477();
	virtual void vfn_0x80_009AA477(); virtual void vfn_0x84_009AA477(); virtual void vfn_0x88_009AA477(); virtual void vfn_0x8c_009AA477();
	virtual void vfn_0x90_009AA477(); virtual void vfn_0x94_009AA477(); virtual void vfn_0x98_009AA477(); virtual void vfn_0x9c_009AA477();
	virtual void vfn_0xa0_009AA477(); virtual void vfn_0xa4_009AA477(); virtual void vfn_0xa8_009AA477(); virtual void vfn_0xac_009AA477();
	virtual bool AddCellToSelection(int32_t col, int32_t row, bool select);   // +0xb0
	virtual bool GetCellIsSelected_009AA477(int32_t col, int32_t row);                    // +0xb4
	void RequestRedraw_009AA477();   // 0x009A5FAA

	char pad_0x04[0x18c - 0x04];
	int32_t selectionRule;      // +0x18c, 0: by column, 1: by row, others: single cells
	int32_t maxSelection;       // +0x190
	cGridCellList_009AA477 selection;    // +0x194
};

#pragma code_seg(".text$009AA477")
bool cGZWinGrid_009AA477::AddCellToSelection(int32_t col, int32_t row, bool select)
{
	bool changed = false;
	if (GetCellIsSelected_009AA477(col, row) != select)
	{
		cGridCell_009AA477 cell(col, row);
		int32_t count = selection.size();
		if (select)
		{
			if (count < maxSelection)
			{
				selection.push_back(cell);
				changed = true;
			}
		}
		else if (selectionRule == 0)
		{
			for (cGridCellList_009AA477::iterator it = selection.begin(); it != selection.end(); )
			{
				if (col == it->col)
				{
					// a named iterator, as in the matched list walk of 0x008F8C5A (selection.erase(it++) gives other registers here)
					cGridCellList_009AA477::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
		else if (selectionRule == 1)
		{
			for (cGridCellList_009AA477::iterator it = selection.begin(); it != selection.end(); )
			{
				if (row == it->row)
				{
					cGridCellList_009AA477::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
		else
		{
			for (cGridCellList_009AA477::iterator it = selection.begin(); it != selection.end(); )
			{
				if (col == it->col && row == it->row)
				{
					cGridCellList_009AA477::iterator current = it++;
					selection.erase(current);
					changed = true;
				}
				else
					++it;
			}
		}
	}
	RequestRedraw_009AA477();
	return changed;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

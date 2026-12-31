// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AC369")
bool cGZWinGrid::SetDefaultTextAlignmentByColumns(int32_t first, int32_t count, int32_t value)
{
	int32_t end = first + count;
	for (int32_t i = first; i < end; ++i)
	{
		if (columnFormats.GetCellPtr(i, 0, reinterpret_cast<CellFormatExtra **>(&count)))
			(*reinterpret_cast<CellFormatExtra **>(&count))->alignment = value;
		else
		{
			CellFormatExtra format;
			format.alignment = value;
			columnFormats.InsertCell(i, 0, &format, 0);
		}
	}
	return true;
}

#pragma code_seg(".text$009AC3D2")
bool cGZWinGrid::SetDefaultTextAlignmentByRows(int32_t first, int32_t count, int32_t value)
{
	int32_t end = first + count;
	for (int32_t i = first; i < end; ++i)
	{
		if (rowFormats.GetCellPtr(0, i, reinterpret_cast<CellFormatExtra **>(&count)))
			(*reinterpret_cast<CellFormatExtra **>(&count))->alignment = value;
		else
		{
			CellFormatExtra format;
			format.alignment = value;
			rowFormats.InsertCell(0, i, &format, 0);
		}
	}
	return true;
}
#pragma code_seg()

// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg(".text$009AC269")
bool cGZWinGrid::SetDefaultFontColorByColumns(uint32_t value, int32_t index, int32_t first, int32_t count)
{
	if (static_cast<uint32_t>(index) < 6)
	{
		int32_t i = first;
		int32_t end = first + count;
		for (; i < end; ++i)
		{
			if (!columnFormats.GetCellPtr(i, 0, reinterpret_cast<CellFormatExtra **>(&first)))
			{
				CellFormatExtra format;
				columnFormats.InsertCell(i, 0, &format, 0);
				if (columnFormats.GetCellPtr(i, 0, reinterpret_cast<CellFormatExtra **>(&first)))
					(*reinterpret_cast<CellFormatExtra **>(&first))->colors[index] = value;
				continue;
			}
			(*reinterpret_cast<CellFormatExtra **>(&first))->colors[index] = value;
		}
		return true;
	}
	return false;
}

#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5

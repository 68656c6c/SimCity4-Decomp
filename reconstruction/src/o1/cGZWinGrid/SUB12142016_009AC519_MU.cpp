// flags: o1
// cGZWinGrid::SetCellFormat (vtable slot 85): sets the format of the whole
// grid (row and column -1), of a column (row -1), of a row (column -1) or of
// one cell, holding a reference to the format's font.
#include "cGZWinGrid.h"
#include "cIGZFont.h"

#pragma code_seg(".text$009AC519")
bool cGZWinGrid::SetCellFormat(int32_t column, int32_t row, const CellFormat &format)
{
	bool changed = false;
	void *cell = 0;
	if (column == -1)
	{
		if (row == -1)
		{
			if (format.font)
				format.font->AddRef();
			if (defaultFormat.font)
				defaultFormat.font->Release();
			defaultFormat = format;
			return true;
		}
		CellFormatExtra *entry = 0;
		if (!rowFormats.GetCellPtr(0, row, &entry))
		{
			CellFormatExtra empty;
			rowFormats.InsertCell(0, row, &empty, 0);
			rowFormats.GetCellPtr(0, row, &entry);
		}
		CellFormatExtra *target = entry;
		if (target)
		{
			if (format.font)
				format.font->AddRef();
			if (target->font)
				target->font->Release();
			CellFormatExtra copy(format);
			*target = copy;
		}
		return true;
	}
	if (row == -1)
	{
		CellFormatExtra *entry = 0;
		if (!columnFormats.GetCellPtr(column, 0, &entry))
		{
			CellFormatExtra empty;
			columnFormats.InsertCell(column, 0, &empty, 0);
			columnFormats.GetCellPtr(column, 0, &entry);
		}
		CellFormatExtra *target = entry;
		if (target)
		{
			if (format.font)
				format.font->AddRef();
			if (target->font)
				target->font->Release();
			CellFormatExtra copy(format);
			*target = copy;
		}
		return true;
	}
	if (IsCellWithinBounds(column, row))
	{
		if (cells.GetCellPtr(column, row, reinterpret_cast<CellData ***>(&cell)) && cell)
		{
			CellData **slot = static_cast<CellData **>(cell);
			if (format.font)
				format.font->AddRef();
			CellFormat *cellFormat = (*slot)->format;
			if (cellFormat)
			{
				cIGZFont *font = cellFormat->font;
				if (font)
				{
					font->Release();
					changed = true;
				}
			}
			else
			{
				(*slot)->format = new CellFormat;
				changed = true;
			}
			*(*slot)->format = format;
		}
		else
		{
			cell = new CellData;
			CellFormat *cellFormat = new CellFormat;
			static_cast<CellData *>(cell)->format = cellFormat;
			*cellFormat = format;
			cells.InsertCell(column, row, reinterpret_cast<CellData **>(&cell), 0);
			changed = true;
		}
		if (format.font)
			changed = true;
		if (changed)
			layoutDirty = true;
		RequestRedraw();
		return true;
	}
	return false;
}
#pragma code_seg()

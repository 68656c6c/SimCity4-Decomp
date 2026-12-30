// flags: o1
#include "cGZWinGrid.h"

#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$009A5BF2")
cIGZWinGrid::CellFormat::CellFormat()
{
	font = 0;
	alignment = 0;
	verticalAlignment = 0;
	border = 0;
	wrap = 0xFF;
	borderWidth = 0x40000000;
	colors[0] = 0x40000000;
	colors[1] = 0x40000000;
	colors[2] = 0x40000000;
	colors[3] = 0x40000000;
	colors[4] = 0x40000000;
	colors[5] = 0x40000000;
}

#pragma code_seg(".text$009A5C36")
cIGZWinGrid::CellFormatExtra::CellFormatExtra()
{
	size = -1;
	sizeCachedActual = -1;
}

#pragma code_seg(".text$009AC43B")
bool cGZWinGrid::SetColumnWidth(int32_t first, int32_t count, int32_t value)
{
	if (value < 0)
		value = 0;
	for (int32_t i = first; i < first + count; ++i)
	{
		CellFormatExtra *entry;
		if (columnFormats.GetCellPtr(i, 0, &entry))
			entry->size = (uint16_t)value;
		else
		{
			CellFormatExtra format;
			format.size = (uint16_t)value;
			columnFormats.InsertCell(i, 0, &format, 0);
		}
	}
	return true;
}

#pragma code_seg(".text$009AC4AA")
bool cGZWinGrid::SetRowHeight(int32_t first, int32_t count, int32_t value)
{
	if (value < 0)
		value = 0;
	for (int32_t i = first; i < first + count; ++i)
	{
		CellFormatExtra *entry;
		if (rowFormats.GetCellPtr(0, i, &entry))
			entry->size = (uint16_t)value;
		else
		{
			CellFormatExtra format;
			format.size = (uint16_t)value;
			rowFormats.InsertCell(0, i, &format, 0);
		}
	}
	return true;
}

#pragma code_seg(".text$009A5C4A")
cIGZWinGrid::CellFormatExtra::CellFormatExtra(const CellFormat &format)
{
	size = -1;
	sizeCachedActual = -1;
	*static_cast<CellFormat *>(this) = format;
}

#pragma code_seg(".text$009AB198")
bool cGZWinGrid::SetColumnExtraData(int32_t key, void *value)
{
	extraDataKind = 1;
	if (IsColumnWithinBounds(key))
	{
		uint32_t copy = key;
		columnExtraData[copy] = value;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AB1FA")
bool cGZWinGrid::SetRowExtraData(int32_t key, void *value)
{
	extraDataKind = 1;
	if (IsRowWithinBounds(key))
	{
		uint32_t copy = key;
		rowExtraData[copy] = value;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AAAD1")
void *cGZWinGrid::GetCellExtraData(int32_t column, int32_t row)
{
	CellData **entry;
	if (cells.GetCellPtr(column, row, &entry) && *entry)
		return (*entry)->extraData;
	return 0;
}

#pragma code_seg(".text$009AA59C")
bool cGZWinGrid::GetCellType(int32_t a, int32_t b, int32_t &out)
{
	CellData **entry;
	if (cells.GetCellPtr(a, b, &entry))
	{
		out = (*entry)->type;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009AB897")
bool cGZWinGrid::ClearCell(int32_t a, int32_t b)
{
	bool changed = false;
	if (AddCellToSelection(a, b, 0))
		changed = true;
	CellData *p;
	if (cells.RemoveCell(a, b, &p))
	{
		DisposeOfCellData(a, b, p, 1);
		layoutDirty = 1;
		changed = true;
	}
	if (changed)
		RequestRedraw();
	return true;
}

#pragma code_seg()

#pragma code_seg(".text$009A8809")
bool cGZWinGrid::GetCellIsSelected(int32_t a, int32_t b)
{
	int32_t mode = selectionRule;
	if (mode == 0)
	{
		for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); ++it)
			if (a == it->column)
				return true;
		return false;
	}
	if (mode == 1)
	{
		for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); ++it)
			if (b == it->row)
				return true;
		return false;
	}
	for (std::list<CellCoordinates>::iterator it = selection.begin(); it != selection.end(); ++it)
		if (a == it->column && b == it->row)
			return true;
	return false;
}

#pragma code_seg(".text$009A9711")
bool cGZWinGrid::GetSelections(CellCoordinates *cells, int32_t &count)
{
	int32_t selected = selection.size();
	if (count > selected)
		count = selected;
	if (cells)
	{
		std::list<CellCoordinates>::iterator it = selection.begin();
		for (uint32_t i = 0; i < (uint32_t)count; ++i, ++it)
			cells[i] = *it;
	}
	return true;
}

#pragma code_seg(".text$009A9765")
bool cGZWinGrid::SetSelection(int32_t a, int32_t b)
{
	if (maxSelection > 0)
	{
		if (GetCellIsSelected(a, b))
		{
			if (selection.size() == 1)
				return false;
		}
		ClearSelection();
		AddCellToSelection(a, b, 1);
		RequestRedraw();
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A97CE")
bool cGZWinGrid::GetCellUsedRange(cRZRect &out)
{
	int32_t scratch;
	cRZSparseMatrix<CellData *> *map = &cells;
	int32_t first = map->GetMinUsedCol(scratch);
	if (first != 0x80000000)
	{
		out.left = first;
		out.top = map->GetMinUsedRow(scratch);
		out.right = map->GetMaxUsedCol(scratch);
		out.bottom = map->GetMaxUsedRow(scratch);
		return true;
	}
	out.Set(0, 0, 0, 0);
	return false;
}

#pragma code_seg()

#pragma code_seg(".text$009AA3E1")
bool cGZWinGrid::ActLikeAListbox(int32_t columns, int32_t maxCount, bool flag)
{
	rowLimit = -1;
	flags = (flags & 0xFFFC2BA6) | 0x2BA6;
	columnLimit = columns;
	selectionRule = 1;
	maxSelection = maxCount;
	if (flag)
		flags |= 0x1000;
	else if (maxCount > 0)
	{
		CellCoordinates cell;
		if (!GetSelection(cell.column, cell.row))
		{
			cell.column = 0;
			cell.row = 0;
			selection.push_back(cell);
		}
	}
	else
		ClearSelection();
	return true;
}

#pragma code_seg()

// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"
#include "cIGZMessageTarget.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cGridCellMap.h"
#include "cIGZWinGrid.h"
#include "cGZWinGrid.h"
#pragma warning(disable: 4716)

// ---- cGZWinGrid (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid): a scrollable table of cells. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

#pragma code_seg(".text$009A5F23")
void cGZWinGrid::ScrollPageVertically(bool backward)
{
	ScrollCellsVertically((int32_t)(backward ? -visibleRows : visibleRows));
}

#pragma code_seg(".text$009A5F48")
void cGZWinGrid::ScrollPageHorizontally(bool backward)
{
	ScrollCellsHorizontally((int32_t)(backward ? -visibleColumns : visibleColumns));
}

#pragma code_seg(".text$009A5F7D")
bool cGZWinGrid::GZOnMouseWheel(int32_t x, int32_t z, uint32_t flags, int32_t delta)
{
	ScrollCellsVertically(delta / -100);
	return true;
}

#pragma code_seg(".text$009A5F70")
bool cGZWinGrid::MakeDropDown()
{
	SetFlag(0x40000);
	return true;
}

#pragma code_seg(".text$009A5F99")
bool cGZWinGrid::GetMatrixData(cRZSparseMatrix<CellData *> *&matrix)
{
	matrix = &cells;
	return true;
}

#pragma code_seg(".text$009A5FAA")
void cGZWinGrid::RequestRedraw()
{
	if (!redrawPending)
	{
		redrawPending = true;
		InvalidateSelfAndParents();
	}
}

#pragma code_seg(".text$009A5CB5")
bool cGZWinGrid::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid != 0xDAA6B9BE)
		return cGZWin::QueryInterface(iid, outPtr);
	*outPtr = static_cast<cIGZWinGrid *>(this);
	AddRef();
	return true;
}

#pragma code_seg(".text$009A6224")
uint32_t cGZWinGrid::SetFlag(uint32_t flag, bool value)
{
	if (flag == 2)
	{
		if (scrollBarV)
			scrollBarV->AsIGZWin()->SetFlag(2, value);
		if (scrollBarH)
			scrollBarH->AsIGZWin()->SetFlag(2, value);
	}
	return cGZWin::SetFlag(flag, value);
}

#pragma code_seg(".text$009A6284")
void cGZWinGrid::SetFlag(int32_t flag)
{
	if (!(flag & flags))
		SetFlags(flag | flags);
}

#pragma code_seg(".text$009A629F")
void cGZWinGrid::ClearFlag(int32_t flag)
{
	if (flag & flags)
		SetFlags(flags & ~flag);
}

#pragma code_seg(".text$009A62CF")
void cGZWinGrid::SetFillColor(uint32_t color)
{
	cGZWin::SetFillColor(color);
	if (flags & 0x100)
		RequestRedraw();
}

#pragma code_seg(".text$009A62F0")
void cGZWinGrid::SetDefaultFont(cIGZFont *font)
{
	if (font != defaultFormat.font)
	{
		if (font)
			font->AddRef();
		if (defaultFormat.font)
			defaultFormat.font->Release();
		defaultFormat.font = font;
		layoutDirty = true;
		RequestRedraw();
	}
}

#pragma code_seg(".text$009A6333")
cIGZFont *cGZWinGrid::GetDefaultFont()
{
	return defaultFormat.font;
}

#pragma code_seg(".text$009A633A")
bool cGZWinGrid::SetDefaultFontColor(uint32_t color, int32_t index)
{
	if (static_cast<uint32_t>(index) < 6)
	{
		defaultFormat.colors[index] = color;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A6357")
bool cGZWinGrid::GetDefaultFontColor(uint32_t &color, int32_t index)
{
	if (static_cast<uint32_t>(index) < 6)
	{
		color = defaultFormat.colors[index];
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A6376")
bool cGZWinGrid::SetDefaultTextWrapping(bool wrap)
{
	if (wrap != IsFlagSet(0x800))
	{
		if (wrap)
			SetFlag(0x800);
		else
			ClearFlag(0x800);
		layoutDirty = true;
		RequestRedraw();
	}
	return true;
}

#pragma code_seg(".text$009A63B4")
bool cGZWinGrid::GetDefaultTextWrapping()
{
	return IsFlagSet(0x800);
}

#pragma code_seg(".text$009A63BF")
bool cGZWinGrid::GetGutters(int32_t &a, int32_t &b, int32_t &c, int32_t &d)
{
	a = gutters[0];
	b = gutters[1];
	c = gutters[2];
	d = gutters[3];
	return true;
}

#pragma code_seg(".text$009A63F4")
bool cGZWinGrid::SetGutters(int32_t a, int32_t b, int32_t c, int32_t d)
{
	gutters[0] = a;
	gutters[1] = b;
	gutters[2] = c;
	gutters[3] = d;
	layoutDirty = true;
	RequestRedraw();
	return true;
}

#pragma code_seg(".text$009A642D")
bool cGZWinGrid::GetCellGutters(int32_t &a, int32_t &b, int32_t &c, int32_t &d)
{
	a = cellGutters[0];
	b = cellGutters[1];
	c = cellGutters[2];
	d = cellGutters[3];
	return true;
}

#pragma code_seg(".text$009A6462")
bool cGZWinGrid::SetCellGutters(int32_t a, int32_t b, int32_t c, int32_t d)
{
	cellGutters[0] = a;
	cellGutters[1] = b;
	cellGutters[2] = c;
	cellGutters[3] = d;
	return true;
}

#pragma code_seg(".text$009A648F")
void cGZWinGrid::SetOutlineUse(bool use, uint32_t color)
{
	if (use)
		*(reinterpret_cast<uint8_t *>(&flags) + 1) |= 2;
	else
		*(reinterpret_cast<uint8_t *>(&flags) + 1) &= 0xFD;
	outlineColor = color;
}

#pragma code_seg(".text$009A64B3")
int32_t cGZWinGrid::PauseRecalculations(bool pause)
{
	if (pause)
		++pauseCount;
	else
		--pauseCount;
	return pauseCount;
}

#pragma code_seg(".text$009A64CB")
bool cGZWinGrid::ScrollPagesVertically(int32_t pages)
{
	return ScrollCellsVertically(pages << 2);
}

#pragma code_seg(".text$009A64DB")
bool cGZWinGrid::ScrollPagesHorizontally(int32_t pages)
{
	return ScrollCellsHorizontally(pages << 2);
}

#pragma code_seg(".text$009A65D8")
bool cGZWinGrid::ScrollToCell(int32_t column, int32_t row)
{
	ScrollToColumn(column);
	ScrollToRow(row);
	return true;
}

#pragma code_seg(".text$009A65FB")
bool cGZWinGrid::GetSelectionRules(int32_t &a, int32_t &b)
{
	a = selectionRule;
	b = maxSelection;
	return true;
}

#pragma code_seg(".text$009A6618")
bool cGZWinGrid::SetSelectionRules(int32_t a, int32_t b)
{
	selectionRule = a;
	maxSelection = b;
	ClearSelection();
	return true;
}

#pragma code_seg(".text$009A6639")
bool cGZWinGrid::EnableFixedRanges(bool columns, bool rows)
{
	if (columns)
		SetFlag(0x2000);
	else
	{
		ClearFlag(0x2000);
		columnLimit = -1;
	}
	if (rows)
		SetFlag(0x4000);
	else
	{
		ClearFlag(0x4000);
		rowLimit = -1;
	}
	return true;
}

#pragma code_seg(".text$009A667E")
bool cGZWinGrid::SetCellLimits(int32_t columns, int32_t rows)
{
	columnLimit = columns;
	rowLimit = rows;
	return true;
}

#pragma code_seg(".text$009A6697")
bool cGZWinGrid::GetCellLimits(int32_t &columns, int32_t &rows)
{
	columns = columnLimit;
	rows = rowLimit;
	return true;
}

#pragma code_seg(".text$009A66B4")
bool cGZWinGrid::GetCellVisibleRange(cRZRect &range)
{
	range.left = scrollX;
	range.top = scrollY;
	range.right = (int32_t)visibleColumns + scrollX;
	range.bottom = (int32_t)visibleRows + scrollY;
	return true;
}

#pragma code_seg(".text$009A66FC")
bool cGZWinGrid::IsColumnWithinBounds(int32_t column)
{
	int32_t limit = columnLimit;
	return limit == 0 || limit == -1 || (column >= 0 && column < limit);
}

#pragma code_seg(".text$009A6722")
bool cGZWinGrid::IsRowWithinBounds(int32_t row)
{
	int32_t limit = rowLimit;
	return limit == 0 || limit == -1 || (row >= 0 && row < limit);
}

#pragma code_seg(".text$009A6748")
bool cGZWinGrid::IsCellWithinBounds(int32_t column, int32_t row)
{
	return IsColumnWithinBounds(column) && IsRowWithinBounds(row);
}

#pragma code_seg(".text$009A6778")
bool cGZWinGrid::GetMostRecentlyAddedCell(int32_t &column, int32_t &row)
{
	column = recentColumn;
	row = recentRow;
	return *&column != -1;
}

#pragma code_seg(".text$009A679D")
bool cGZWinGrid::SetBackgroundColor(uint32_t color)
{
	SetFillColor(color);
	return true;
}

#pragma code_seg(".text$009A67B1")
bool cGZWinGrid::SetBackgroundBitmap(cIGZBuffer *bitmap)
{
	if (bitmap)
		bitmap->AddRef();
	if (backgroundBitmap)
		backgroundBitmap->Release();
	backgroundBitmap = bitmap;
	return true;
}

#pragma code_seg(".text$009A67DE")
bool cGZWinGrid::SetGridColors(int32_t a, int32_t b)
{
	gridColorA = ConvertNativeToPackedRGB(a);
	gridColorB = ConvertNativeToPackedRGB(b);
	return true;
}

#pragma code_seg(".text$009A6814")
bool cGZWinGrid::SetDefaultTextAlignment(int32_t alignment)
{
	defaultTextAlignment = alignment;
	return true;
}

#pragma code_seg(".text$009A6823")
void cGZWinGrid::SetDefaultColumnWidth(int32_t width)
{
	defaultColumnWidth = width;
}

#pragma code_seg(".text$009A6830")
void cGZWinGrid::SetDefaultRowHeight(int32_t height)
{
	defaultRowHeight = height;
}

#pragma code_seg(".text$009A6986")
bool cGZWinGrid::EnableHeaders(bool columns, bool rows)
{
	if (columns)
		SetFlag(8);
	else
		ClearFlag(8);
	if (rows)
		SetFlag(0x10);
	else
		ClearFlag(0x10);
	return false;
}

#pragma code_seg(".text$009A69B7")
bool cGZWinGrid::GetHeaderSizes(int32_t &a, int32_t &b)
{
	a = headerSizes[0];
	b = headerSizes[1];
	return true;
}

#pragma code_seg(".text$009A69D4")
bool cGZWinGrid::SetHeaderSizes(int32_t a, int32_t b)
{
	headerSizes[0] = a;
	headerSizes[1] = b;
	layoutDirty = true;
	RequestRedraw();
	return true;
}

#pragma code_seg(".text$009A69F9")
bool cGZWinGrid::SetHeadingFormat(const CellFormat &format)
{
	if (format.font)
		format.font->AddRef();
	if (headingFormat.font)
		headingFormat.font->Release();
	headingFormat = format;
	layoutDirty = true;
	RequestRedraw();
	return true;
}

#pragma code_seg(".text$009A6B50")
bool cGZWinGrid::IsCellVisible(int32_t column, int32_t row)
{
	int32_t x, y;
	return column >= (x = scrollX) && column < x + visibleColumns && row >= (y = scrollY) && row < y + visibleRows;
}

#pragma code_seg(".text$009A6BA5")
bool cGZWinGrid::GetFirstVisibleCell(int32_t &column, int32_t &row)
{
	column = scrollX;
	row = scrollY;
	return true;
}

#pragma code_seg(".text$009A6BC2")
bool cGZWinGrid::SetFirstVisibleCell(int32_t column, int32_t row)
{
	if (scrollX != column || scrollY != row)
	{
		scrollX = column;
		scrollY = row;
		layoutDirty = true;
		RequestRedraw();
	}
	return true;
}

#pragma code_seg(".text$009A6BF7")
bool cGZWinGrid::GetVisibleColumnAndRowCount(float &columns, float &rows)
{
	columns = visibleColumns;
	rows = visibleRows;
	return true;
}

#pragma code_seg(".text$009A6D2D")
bool cGZWinGrid::SetExtraData(void *data)
{
	extraDataKind = 1;
	extraData = static_cast<cIGZUnknown *>(data);
	return true;
}

#pragma code_seg(".text$009A6D43")
void *cGZWinGrid::GetExtraData()
{
	return extraData;
}

#pragma code_seg(".text$009A6D4A")
bool cGZWinGrid::GetCellExtraDataObject(int32_t column, int32_t row, uint32_t iid, void **out)
{
	extraDataKind = 1;
	cIGZUnknown *object = static_cast<cIGZUnknown *>(GetCellExtraData(column, row));
	extraDataKind = 2;
	if (object)
		return object->QueryInterface(iid, out);
	return false;
}

#pragma code_seg(".text$009A6E0F")
bool cGZWinGrid::GetExtraDataObject(uint32_t iid, void **out)
{
	cIGZUnknown *object = extraData;
	if (object)
		return object->QueryInterface(iid, out);
	return false;
}

#pragma code_seg(".text$009A6E22")
bool cGZWinGrid::SetExtraDataObject(cIGZUnknown *object)
{
	extraDataKind = 2;
	if (object)
		object->AddRef();
	if (extraData)
		extraData->Release();
	extraData = object;
	return true;
}

#pragma code_seg(".text$009A6E90")
bool cGZWinGrid::SetOwnerDrawNotification(cIGZMessageTarget *buffer)
{
	if (buffer)
		buffer->AddRef();
	if (ownerDrawTarget)
		ownerDrawTarget->Release();
	ownerDrawTarget = buffer;
	return true;
}

#pragma code_seg(".text$009A6EBD")
bool cGZWinGrid::GetBufferToDrawTo(cIGZBuffer **buffer, cRZRect &rect)
{
	*buffer = static_cast<cIGZBuffer *>(member68);
	rect = rect24;
	return true;
}

#pragma code_seg(".text$009A6EDA")
bool cGZWinGrid::SetSoundID(int32_t index, int32_t soundID)
{
	if (index < 3)
	{
		soundIDs[index] = soundID;
		return true;
	}
	return false;
}

#pragma code_seg(".text$009A77ED")
bool cGZWinGrid::GZOnKeyUp(uint32_t key, uint32_t modifiers)
{
	if (key == 0x1B)
	{
		cGZMessage msg;
		msg.type = 6;
		msg.data1 = key;
		msg.data2 = modifiers;
		msg.data3 = 0;
		return SendMsg(notificationTarget, msg);
	}
	return true;
}

#pragma code_seg(".text$009A7650")
uint32_t cGZWinGrid::Release()
{
	if (refCount > 1)
		return --refCount;
	Finalize();
	return 0;
}

#pragma code_seg()

#pragma code_seg(".text$009A96FD")
uint32_t cGZWinGrid::GetSelectionCount()
{
	return selection.size();
}

#pragma code_seg(".text$009AFCCB")
bool cGZWinGrid::Refresh()
{
	RecalculateAll();
	layoutDirty = true;
	return true;
}

#pragma code_seg(".text$009AE35C")
int32_t cGZWinGrid::GetColumnWidth(int32_t first, int32_t count)
{
	int32_t total = 0;
	for (; count > 0; --count, ++first)
		total += GetColumnWidthInternal(first);
	return total;
}

#pragma code_seg(".text$009AF0F6")
int32_t cGZWinGrid::GetRowHeight(int32_t first, int32_t count)
{
	int32_t total = 0;
	for (; count > 0; --count, ++first)
		total += GetRowHeightInternal(first);
	return total;
}

#pragma code_seg(".text$009AD986")
bool cGZWinGrid::GetColumnHeading(int32_t index, cIGZString &out)
{
	out = columnHeadings[index];
	return true;
}

#pragma code_seg(".text$009AD9B3")
bool cGZWinGrid::SetColumnHeading(int32_t index, const cIGZString &text)
{
	columnHeadings[index] = text;
	return true;
}

#pragma code_seg(".text$009AD931")
bool cGZWinGrid::GetRowHeading(int32_t index, cIGZString &out)
{
	out = rowHeadings[index];
	return true;
}

#pragma code_seg(".text$009AD95E")
bool cGZWinGrid::SetRowHeading(int32_t index, const cIGZString &text)
{
	rowHeadings[index] = text;
	return true;
}

#pragma code_seg(".text$009AB87B")
bool cGZWinGrid::ClearAllRowHeadings()
{
	rowHeadings.clear();
	return true;
}

#pragma code_seg(".text$009AB889")
bool cGZWinGrid::ClearAllColumnHeadings()
{
	columnHeadings.clear();
	return true;
}

#pragma code_seg(".text$009AA7E3")
bool cGZWinGrid::GetColCellFormatExtra(int32_t a, CellFormatExtra **b)
{
	return columnFormats.GetCellPtr(a, 0, b);
}

#pragma code_seg(".text$009AA7FB")
bool cGZWinGrid::GetRowCellFormatExtra(int32_t a, CellFormatExtra **b)
{
	return rowFormats.GetCellPtr(0, a, b);
}

#pragma code_seg(".text$009A6C14")
bool cGZWinGrid::GetColRowCellFormatExtra(int32_t a, int32_t b, CellFormatExtra **c)
{
	if (GetColCellFormatExtra(a, c))
		return true;
	return GetRowCellFormatExtra(b, c);
}

#pragma code_seg(".text$009AB1DC")
void *cGZWinGrid::GetColumnExtraData(int32_t key)
{
	return columnExtraData[key];
}

#pragma code_seg(".text$009AB23E")
void *cGZWinGrid::GetRowExtraData(int32_t key)
{
	return rowExtraData[key];
}

#pragma code_seg(".text$009AA8AA")
bool cGZWinGrid::GetCellBitmap(int32_t a, int32_t b, cIGZBuffer **out)
{
	if (cells.GetCellPtr(a, b, reinterpret_cast<CellData ***>(&b)))
	{
		CellData *entry = **reinterpret_cast<CellData ***>(&b);
		if (entry->type == 4)
		{
			*out = static_cast<cIGZBuffer *>(entry->value);
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009AA8E2")
bool cGZWinGrid::GetCellWindow(int32_t a, int32_t b, cIGZWin **out)
{
	if (cells.GetCellPtr(a, b, reinterpret_cast<CellData ***>(&b)))
	{
		CellData *entry = **reinterpret_cast<CellData ***>(&b);
		if (entry->type == 1)
		{
			*out = static_cast<cIGZWin *>(entry->value);
			return true;
		}
	}
	return false;
}

#pragma code_seg()

class cIGZService913D7A : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0;
	virtual int32_t GetValue() = 0;   // slot 7
};
cIGZService913D7A *GetService913D7A();   // 0x00913D7A

#pragma code_seg(".text$009AF121")
bool cGZWinGrid::Init()
{
	if (!IsInitialized())
	{
		cGZWin::Init();
		cIGZService913D7A *service = GetService913D7A();
		unknown_0xE0 = service ? service->GetValue() : 1;
		SetDefaultFormatting();
		RecalculateAll();
	}
	return true;
}

#pragma code_seg(".text$009A619F")
void cGZWinGrid::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	cGZWin::SetArea(left, top, right, bottom);
	if (IsInitialized())
	{
		cRZRect grid, cell;
		GetGridArea(grid);
		GetCellArea(cell);
		gridWidth = grid.right - grid.left;
		gridHeight = grid.bottom - grid.top;
		layoutDirty = true;
		cellWidth = cell.right - cell.left;
		cellHeight = cell.bottom - cell.top;
		RequestRedraw();
	}
}

#pragma code_seg(".text$009A76DA")
bool cGZWinGrid::GetGridArea(cRZRect &out)
{
	int32_t height = GetH();
	int32_t width = GetW();
	out.Set(0, 0, width, height);
	out.left = gutters[0];
	out.top = gutters[1];
	out.right = width - gutters[2];
	out.bottom = height - gutters[3];
	return true;
}

#pragma code_seg(".text$009A7734")
bool cGZWinGrid::GetCellArea(cRZRect &out)
{
	int32_t height = GetH();
	int32_t width = GetW();
	out.Set(0, 0, width, height);
	out.left = gutters[0];
	out.top = gutters[1];
	out.right = width - gutters[2];
	out.bottom = height - gutters[3];
	if (flags & 8)
		out.top += headerSizes[0];
	if (flags & 0x10)
		out.left += headerSizes[1];
	if (scrollBarV)
		out.right -= scrollBarV->AsIGZWin()->GetW();
	if (scrollBarH)
		out.bottom -= scrollBarH->AsIGZWin()->GetH();
	return true;
}

#pragma code_seg(".text$009AFC65")
bool cGZWinGrid::MakeCellVisible(int32_t column, int32_t row)
{
	if (layoutDirty)
		RecalculateAll();
	if (!IsCellVisible(column, row))
	{
		ScrollCellsVertically(row - scrollY);
		if (!IsCellVisible(column, row))
			ScrollCellsHorizontally(column - scrollX);
	}
	return true;
}

#pragma code_seg()

#pragma code_seg(".text$009A7665")
bool cGZWinGrid::DoMessage(cGZMessage &msg)
{
	if (msg.type == 3 && msg.data1 == 0x887113A3)
	{
		if (msg.data2 == 0x1A7C4511)
		{
			if (scrollBarV)
			{
				int32_t value = scrollBarV->GetValue();
				if (value != scrollY)
				{
					scrollY = value;
					layoutDirty = true;
					RequestRedraw();
				}
			}
		}
		else if (msg.data2 == 0x1A7C4510)
		{
			if (scrollBarH)
			{
				int32_t value = scrollBarH->GetValue();
				if (value != scrollX)
				{
					scrollX = value;
					layoutDirty = true;
					RequestRedraw();
				}
			}
		}
	}
	return cGZWin::DoMessage(msg);
}

#pragma code_seg()

#pragma code_seg(".text$009A7E0C")
bool cGZWinGrid::GZOnSetFocus(cIGZWin *lostFocus)
{
	if (flags & 1)
		RequestRedraw();
	return cGZWin::GZOnSetFocus(lostFocus);
}

#pragma code_seg(".text$009A7E2F")
bool cGZWinGrid::GZOnKillFocus(cIGZWin *gainedFocus)
{
	if (flags & 1)
		RequestRedraw();
	return cGZWin::GZOnKillFocus(gainedFocus);
}

#pragma code_seg()

// (a rectangle of cells; Normalize() puts its corners in order)
struct cRZRectOrder
{
	cRZRectOrder(const cIGZWinGrid::CellCoordinates &a, const cIGZWinGrid::CellCoordinates &b) : left(a.column), top(a.row), right(b.column), bottom(b.row) {}
	int32_t left, top, right, bottom;
	void Normalize();
};

#pragma code_seg()
#pragma code_seg(".text$009A5FC4")
void cRZRectOrder::Normalize()
{
	if (left > right)
	{
		int32_t temp = left;
		left = right;
		right = temp;
	}
	if (top > bottom)
	{
		int32_t temp = top;
		top = bottom;
		bottom = temp;
	}
}
#pragma code_seg(".text$009A9F6A")
bool cGZWinGrid::GZOnMouseDownL(int32_t x, int32_t z, uint32_t modifiers)
{
	bool shift = (modifiers & 1) != 0;
	bool control = (modifiers & 2) != 0;
	bool alt = (modifiers & 4) != 0;
	if (!GetFlag(2))
		return true;
	if (IsMouseCaptured() && IsFlagSet(0x40000))
	{
		if (!IsPointInWindowWindowCoordinates(x, z))
		{
			cGZMessage message = { 0x9A1552D7, reinterpret_cast<uint32_t>(static_cast<cIGZWinGrid *>(this)), 0, 0 };
			SendMsg(notificationTarget, message);
			return true;
		}
		if (scrollBarV)
		{
			int32_t barX = x;
			int32_t barZ = z;
			cIGZWin *bar = scrollBarV->AsIGZWin();
			WindowToWindowCoordinates(bar, barX, barZ);
			if (barX >= 0 && barZ >= 0 && barX < bar->GetW() && barZ < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				cGZMessage message = { 7, barX, barZ, modifiers };
				bool handled = bar->DoMessage(message);
				CaptureMouse();
				return handled;
			}
		}
		if (scrollBarH)
		{
			int32_t barX = x;
			int32_t barZ = z;
			cIGZWin *bar = scrollBarH->AsIGZWin();
			WindowToWindowCoordinates(bar, barX, barZ);
			if (barX >= 0 && barZ >= 0 && barX < bar->GetW() && barZ < bar->GetH())
			{
				winMgr->GZSetCapture(bar);
				cGZMessage message = { 7, barX, barZ, modifiers };
				bool handled = bar->DoMessage(message);
				CaptureMouse();
				return handled;
			}
		}
		return true;
	}

	bool doubleClick = false;
	if (clickTimer.IsTimerRunning())
	{
		if (clickTimer.GetElapsedTime() < 500)
		{
			doubleClick = true;
			clickTimer.Reset();
		}
		else
			clickTimer.Restart();
	}
	else
		clickTimer.Restart();

	CursorHitTestResult hit;
	CellCoordinates cell;
	DoCursorHitTest(x, z, hit, cell);
	if (hit.value != 1)
	{
		if (hit.value == 2)
		{
			selection.clear();
			cRZRect visible(0, 0, 0, 0);
			GetCellUsedRange(visible);
			uint32_t last = visible.right;
			for (uint32_t column = visible.left; column <= last; column++)
				AddCellToSelection(column, cell.row, true);
		}
		else if (hit.value == 3)
		{
			selection.clear();
			cRZRect visible(0, 0, 0, 0);
			GetCellUsedRange(visible);
			uint32_t last = visible.bottom;
			for (uint32_t row = visible.top; row <= last; row++)
				AddCellToSelection(cell.column, row, true);
		}
		else if (hit.value == 5)
		{
			if (shift && !alt && !control)
			{
				if (selection.empty())
					selection.push_back(cell);
				else
				{
					cRZRectOrder range(cell, selection.back());
					range.Normalize();
					for (int32_t column = range.left; column <= range.right; column++)
						for (int32_t row = range.top; row <= range.bottom; row++)
							AddCellToSelection(column, row, true);
				}
			}
			else if (control)
			{
				if (!shift && !alt)
				{
					bool selected = GetCellIsSelected(cell.column, cell.row);
					AddCellToSelection(cell.column, cell.row, !selected);
				}
			}
			else if (!shift && !alt)
			{
				ClearSelection();
				AddCellToSelection(cell.column, cell.row, true);
			}
		}
	}

	bool changed;
	if (lastHit.result == hit.value && lastHit.cell.column == cell.column && lastHit.cell.row == cell.row)
		changed = false;
	else
	{
		doubleClick = false;
		changed = true;
	}
	lastHit.result = hit.value;
	lastHit.cell = cell;
	if (doubleClick)
	{
		cGZMessage message = { 0x9A1552D4, reinterpret_cast<uint32_t>(static_cast<cIGZWinGrid *>(this)), reinterpret_cast<uint32_t>(&lastHit), 0 };
		SendMsg(notificationTarget, message);
	}
	else
	{
		SendMsg(notificationTarget, 0x9A1552D3, reinterpret_cast<uint32_t>(static_cast<cIGZWinGrid *>(this)), reinterpret_cast<uint32_t>(&lastHit), 0);
		if (changed)
		{
			cGZMessage message = { 0x9A1552D2, reinterpret_cast<uint32_t>(static_cast<cIGZWinGrid *>(this)), reinterpret_cast<uint32_t>(&cell), 0 };
			SendMsg(notificationTarget, message);
			RequestRedraw();
		}
	}
	return true;
}
#pragma code_seg()

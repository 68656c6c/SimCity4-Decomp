// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <math.h>
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include <math.h>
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
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include <math.h>
#include "cFieldFmt.h"
#include "cGridMap2A8.h"
#include "cGridMatrixA.h"
#include "cGridMatrixB.h"
#include "cGridSet22C.h"
#include "cGridSet25X.h"
#include "cMember194.h"
#include "cIGZWinGrid.h"
#include "cGZWinGrid.h"
#pragma warning(disable: 4716)

// ---- cGZWinGrid (name from the Mac build symbols; interface ID 0xDAA6B9BE =
// cIGZWinGrid): a scrollable table of cells_009AEE63. Like cGZWinBtn the interface is the
// FIRST base (cIGZWinGrid at +0, cGZWin at +4, own members from +0xDC). cGZWin
// overrides are compiled with `this` at +4. Interface slots are numbered; the
// ones the code makes clear carry the Mac symbol names (inferred).

struct cBitFlags_009AEE63
{
	uint32_t value;
	cBitFlags_009AEE63(uint32_t v) : value(v) {}
	operator uint32_t() const { return value; }
	cBitFlags_009AEE63 &operator=(uint32_t v) { value = v; return *this; }
	void Toggle_009AEE63(uint32_t bit) { value = (value & bit) ? (value & ~bit) : (value | bit); }
};

// (members with destructors, as the grid's destructor shows them; each
// destructor is a function of its own)
struct cMember170_009AEE63 { cMember170_009AEE63(uint32_t n); /* 0x0088FEDF */ ~cMember170_009AEE63(); uint8_t d[0x18]; };   // 0x00A6D837
struct cAllocTemp_009AEE63 { cAllocTemp_009AEE63() {} };

struct cLastCell_009AEE63 { int32_t kind, a, b; cLastCell_009AEE63() : kind(0), a(-1), b(-1) {} };

extern int32_t gGridUpdateDepth_009AEE63;   // 0x00BAC064

#pragma code_seg(".text$009AEE63")
// how many columns and rows (the last one partly) fit in the cell area
bool cGZWinGrid::RecalculateAll()
{
	if (gGridUpdateDepth_009AEE63 >= 2)
		return true;
	++gGridUpdateDepth_009AEE63;
	if (pauseCount <= 0 && IsInitialized())
	{
		cRZRect grid, cellArea;
		GetGridArea(grid);
		GetCellArea(cellArea);
		gridWidth = grid.Width();
		gridHeight = grid.Height();
		cellWidth = cellArea.Width();
		cellHeight = cellArea.Height();
		{
			visibleColumns = 0;
			int32_t total = 0;
			int32_t index = scrollX;
			int32_t limit = (columnLimit == -1 || columnLimit == 0) ? 0x7FFFFFFF : columnLimit;
			if (!(flags & 0x8000))
			{
				cRZRect cells_009AEE63(0, 0, 0, 0);
				GetCellUsedRange(cells_009AEE63);
				if (cells_009AEE63.right <= limit)
					limit = cells_009AEE63.right + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += GetColumnWidthInternal(index);
				if (total > cellWidth)
				{
					float part = ((float)cellWidth - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleColumns += part;
					break;
				}
				visibleColumns += 1.0f;
			}
		}
		{
			visibleRows = 0;
			int32_t total = 0;
			int32_t index = scrollY;
			int32_t limit = (rowLimit == -1 || rowLimit == 0) ? 0x7FFFFFFF : rowLimit;
			if (!(flags & 0x10000))
			{
				cRZRect cells_009AEE63(0, 0, 0, 0);
				GetCellUsedRange(cells_009AEE63);
				if (cells_009AEE63.bottom <= limit)
					limit = cells_009AEE63.bottom + 1;
			}
			for (; index < limit; ++index)
			{
				int32_t previous = total;
				total += GetRowHeightInternal(index);
				if (total > cellHeight)
				{
					float part = ((float)cellHeight - previous) / ((float)total - previous);
					if (fabs(part) > 0.05f)
						visibleRows += part;
					break;
				}
				visibleRows += 1.0f;
			}
		}
		int32_t before = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		TestForPossibleScrollBarAdditionOrRemoval();
		int32_t after = (scrollBarV ? 2 : 0) | (scrollBarH ? 1 : 0);
		if (before != after)
			RecalculateAll();
		if (gGridUpdateDepth_009AEE63 == 1)
			PlaceAllCellWindows();
	}
	--gGridUpdateDepth_009AEE63;
	layoutDirty = false;
	return true;
}
#pragma code_seg()

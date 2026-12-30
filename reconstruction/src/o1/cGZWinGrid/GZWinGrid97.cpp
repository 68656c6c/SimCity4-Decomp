// flags: o1
#include "cGZWinGrid.h"

class cIGZCtlA : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3
};

#pragma code_seg()
#pragma code_seg(".text$009A64EE")
bool cGZWinGrid::ScrollToColumn(int32_t x)
{
	if (x != scrollX)
	{
		int32_t limit = columnLimit;
		if (limit <= 0 || limit == -1)
		{
			if (flags & 0x8000)
				goto set;
		}
		if (!(flags & 0x8000))
		{
			cRZRect r(0, 0, 0, 0);
			GetCellUsedRange(r);
			limit = r.right + 1;
		}
		if (x >= limit)
			x = limit - 1;
set:
		scrollX = x;
		RequestRedraw();
	}
	return true;
}
#pragma code_seg(".text$009A6563")
bool cGZWinGrid::ScrollToRow(int32_t y)
{
	if (y != scrollY)
	{
		int32_t limit = rowLimit;
		if (limit <= 0 || limit == -1)
		{
			if (flags & 0x10000)
				goto set;
		}
		if (!(flags & 0x10000))
		{
			cRZRect r(0, 0, 0, 0);
			GetCellUsedRange(r);
			limit = r.bottom + 1;
		}
		if (y >= limit)
			y = limit - 1;
set:
		scrollY = y;
		RequestRedraw();
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A683D")
bool cGZWinGrid::GetColumnHeaderArea(int32_t index, cRZRect &out)
{
	if (flags & 8)
	{
		if (index == -1)
		{
			int32_t h = GetH();
			int32_t w = GetW();
			out.Set(0, 0, w, h);
			out.left = gutters[0];
			out.top = gutters[1];
			out.right = w - gutters[2];
			out.bottom = headerSizes[0] + out.top;
			return true;
		}
		if (GetCellRect(index, 0, out))
		{
			out.top = gutters[1];
			out.bottom = headerSizes[0] + out.top;
			return true;
		}
	}
	return false;
}
#pragma code_seg(".text$009A68E2")
bool cGZWinGrid::GetRowHeaderArea(int32_t index, cRZRect &out)
{
	if (flags & 0x10)
	{
		if (index == -1)
		{
			int32_t h = GetH();
			int32_t w = GetW();
			out.Set(0, 0, w, h);
			out.left = gutters[0];
			out.top = gutters[1];
			out.right = headerSizes[0] + out.left;
			out.bottom = h - gutters[3];
			return true;
		}
		if (GetCellRect(0, index, out))
		{
			out.left = gutters[0];
			out.right = headerSizes[1] + out.left;
			return true;
		}
	}
	return false;
}
#pragma code_seg(".text$009A6AF1")
bool cGZWinGrid::ClearAllCells()
{
	cRZRect r(0, 0, 0, 0);
	if (GetCellUsedRange(r))
	{
		ClearCellRect(r.left, r.top, r.right - r.left + 1, r.bottom - r.top + 1);
		ClearSelection();
		RequestRedraw();
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A6A39")
bool cGZWinGrid::ClearCellRect(int32_t column, int32_t row, int32_t columnCount, int32_t rowCount)
{
	if (columnCount > 0 && rowCount > 0)
	{
		cRZRect r;
		GetCellUsedRange(r);
		if (column < r.left)
			column = r.left;
		if (column + columnCount > r.right + 1)
			columnCount = r.right - column + 1;
		if (row < r.top)
			row = r.top;
		if (row + rowCount > r.bottom + 1)
			rowCount = r.bottom - row + 1;
		if (columnCount > 0 && rowCount > 0)
		{
			int32_t cx = column;
			int32_t xe = column + columnCount;
			for (; cx < xe; ++cx)
			{
				int32_t ye = row + rowCount;
				for (int32_t cy = row; cy < ye; ++cy)
					ClearCell(cx, cy);
			}
			RequestRedraw();
		}
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A6D87")
bool cGZWinGrid::SetCellExtraDataObject(int32_t a, int32_t b, cIGZUnknown *object)
{
	extraDataKind = 2;
	if (IsCellWithinBounds(a, b))
	{
		if (object)
			object->AddRef();
		extraDataKind = 1;
		cIGZUnknown *old = static_cast<cIGZUnknown *>(GetCellExtraData(a, b));
		extraDataKind = 2;
		if (old)
			old->Release();
		extraDataKind = 1;
		SetCellExtraData(a, b, extraData);   // sic: the member at +0x268, not object
		extraDataKind = 2;
		return true;
	}
	return false;
}
#pragma code_seg(".text$009A7178")
bool cGZWinGrid::RemoveScrollBar(bool vertical, bool horizontal)
{
	bool changed = false;
	if (vertical && scrollBarV)
	{
		changed = true;
		static_cast<cGZWin *>(this)->ChildDelete(reinterpret_cast<cIGZCtlA *>(scrollBarV)->AsIGZWin());
		scrollBarV->Release();
		scrollBarV = 0;
	}
	if (horizontal && scrollBarH)
	{
		changed = true;
		static_cast<cGZWin *>(this)->ChildDelete(reinterpret_cast<cIGZCtlA *>(scrollBarH)->AsIGZWin());
		scrollBarH->Release();
		scrollBarH = 0;
	}
	if (changed)
		layoutDirty = 1;
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A81BE")
void cGZWinGrid::SetFlags(uint32_t f)
{
	if (f != flags)
	{
		uint32_t changed = flags ^ f;
		flags = f;
		if (changed & 6)
		{
			RemoveScrollBar(!(f & 4), !(f & 2));
			layoutDirty = 1;
			RequestRedraw();
		}
		if (changed & 0x40000)
		{
			if (flags & 0x40000)
			{
				if (!IsMouseCaptured())
					CaptureMouse();
			}
			else
			{
				if (IsMouseCaptured())
					ReleaseMouse();
			}
		}
	}
}
#pragma code_seg(".text$009A8869")
bool cGZWinGrid::ClearSelection()
{
	if (!selection.empty())
	{
		selection.clear();
		RequestRedraw();
	}
	return true;
}
#pragma code_seg()

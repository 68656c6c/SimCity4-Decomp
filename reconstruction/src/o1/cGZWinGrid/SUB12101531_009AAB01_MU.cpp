// flags: o1
#include "cGZWinGrid.h"
#include "cIGZBuffer.h"

// (the worker for a cell that holds a window, and two free helpers; each is a function of its own)
struct cH8Grid
{
	void Unknown9A9837(int32_t a, int32_t b, cIGZUnknown *obj);   // 0x009A9837
};
void Unknown9A5C20(void *p);   // 0x009A5C20
void Unknown9A5C9F(void *p);   // 0x009A5C9F
#pragma code_seg()
#pragma code_seg(".text$009AAB01")
bool cGZWinGrid::DisposeOfCellData(int32_t column, int32_t row, CellData *data, bool freeData)
{
	CellData *cell = data;
	if (!cell)
	{
		// the parameter also takes the result of the lookup
		if (cells.GetCellPtr(column, row, reinterpret_cast<CellData ***>(&data)))
			cell = *reinterpret_cast<CellData **>(data);
	}
	if (cell)
	{
		switch (cell->type)
		{
		case 1:
			reinterpret_cast<cH8Grid *>(this)->Unknown9A9837(column, row, static_cast<cIGZWin *>(cell->value));
			cell->value = 0;
			break;
		case 2:
			delete static_cast<cRZString *>(cell->value);
			cell->value = 0;
			break;
		case 4:
			static_cast<cIGZBuffer *>(cell->value)->Release();
			cell->value = 0;
			break;
		}
		if (cell->format)
		{
			if (cell->format->font)
				reinterpret_cast<cIGZUnknown *>(cell->format->font)->Release();
			Unknown9A5C20(cell->format);
			cell->format = 0;
		}
		if (cell->extraData)
		{
			if (extraDataKind == 2)
				cell->extraData->Release();
			cell->extraData = 0;
		}
		if (freeData)
			Unknown9A5C9F(cell);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: e3-b; model claude-fable-5-2

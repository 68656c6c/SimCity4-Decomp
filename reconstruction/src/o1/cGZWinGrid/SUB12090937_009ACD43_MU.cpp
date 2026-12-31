// flags: o1
#include "cGZWinGrid.h"

// (walks the used cells of one row; cRZSparseMatrix has functions for it that cGZWinGrid.h does not declare)
struct cF172Node_009ACD43;
cF172Node_009ACD43 *__cdecl F172Increment_009ACD43(cF172Node_009ACD43 *n);   // 0x0040D4C0
struct cF172Node_009ACD43
{
	uint8_t pad_0x00[0x10];
	int32_t key;
	cRZSparseMatrix<cIGZWinGrid::CellFormatExtra>::Cell cell;   // +0x14
};
struct cF172RowIter_009ACD43
{
	void *m;
	void *row;
	cF172Node_009ACD43 *col;
	bool Equals(const cF172RowIter_009ACD43 &o) const;   // 0x009A75A3
};
struct cF172Mat_009ACD43
{
	cF172RowIter_009ACD43 RowBegin(int32_t row);   // 0x009A9A09
	cF172RowIter_009ACD43 RowEnd(int32_t row);   // 0x009A9A4C
};
#pragma code_seg()
#pragma code_seg()

#pragma code_seg(".text$009ACD43")
void cGZWinGrid::SetSizeCachedActualForColumn(int32_t first, int32_t count, int32_t size)
{
	int32_t last = 0x7FFFFFFF;
	if (columnLimit != -1 && columnLimit != 0)
		last = columnLimit - 1;
	if (count == 0x7FFFFFFF)
	{
		count = 0x7FFFFFFF - first;
		if (first + count > last)
			count = last - first + 1;
		if (size == -1)
		{
			cF172Mat_009ACD43 *formats = reinterpret_cast<cF172Mat_009ACD43 *>(&columnFormats);
			cF172RowIter_009ACD43 it = formats->RowBegin(0);
			cF172RowIter_009ACD43 end = formats->RowEnd(0);
			while (!it.Equals(end))
			{
				cF172Node_009ACD43 *node = it.col;
				node->cell.value.sizeCachedActual = -1;
				it.col = F172Increment_009ACD43(node);
			}
			return;
		}
	}
	if (count)
	{
		cRZSparseMatrix<CellFormatExtra> *formats = &columnFormats;
		CellFormatExtra *format;
		for (; count; ++first, --count)
		{
			if (!formats->GetCellPtr(first, 0, &format))
			{
				if (size == -1)
					continue;
				CellFormatExtra newFormat;
				formats->InsertCell(first, 0, &newFormat, 0);
				if (formats->GetCellPtr(first, 0, &format))
					format->sizeCachedActual = static_cast<int16_t>(size);
				continue;
			}
			format->sizeCachedActual = static_cast<int16_t>(size);
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5

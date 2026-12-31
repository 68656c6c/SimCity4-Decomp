// flags: o1
// Layout of a table (in-game browser): the rows are measured, the column widths
// are shared out between minimum and maximum width until they no longer grow,
// then the rows are placed. Class names are inferred.
#include <algorithm>
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

// (the game's vector takes the resize value by reference and keeps the function out of line)
template <class T> class cGameVector_0090A448 : public std::vector<T>
{
public:
	void resize(size_type n, const T &fill)
	{
		if (n < size())
			erase(begin() + n, end());
		else
			insert(end(), n - size(), fill);
	}
	void resize(size_type n) { resize(n, T()); }
};

// a column: minimum and maximum width, widths and positions
struct sHtmlCol_0090A448
{
	int minW;      // +0x00
	int maxW;      // +0x04
	int lo;        // +0x08
	int hi;        // +0x0C
	int width;     // +0x10
	int pos;       // +0x14
	int slack;     // +0x18
};

class cHtmlRow_0090A448;

// the table (the item class with id 0x0E)
class cHtmlTable_0090A448 : public cHTMLContainerElement
{
public:
	virtual void Slot3(cHTMLDrawContext *ctx);   // 0x0090A448
	int MaxCols_0090A448();                       // 0x009097F8
	void MaxHeight_0090A448(int row, int h);      // 0x009097D9
	void MinWidth_0090A448(int col, int w);       // 0x00909A47
	void MaxWidth_0090A448(int col, int w);       // 0x00909A6D
	void FixedWidth_0090A448(int col, int w);     // 0x00909A93
public:
	uint8_t pad_0x28[0x4C - 0x28];
	std::vector<cHtmlRow_0090A448 *> rows;    // +0x4C
	uint8_t pad_0x58[0x70 - 0x58];
	cGameVector_0090A448<sHtmlCol_0090A448> cols;      // +0x70
	cGameVector_0090A448<int> heights;        // +0x7C
	cGameVector_0090A448<int> tops;           // +0x88
};

class cHtmlRow_0090A448 : public cHTMLContainerElement
{
public:
	void Layout(cHTMLDrawContext *ctx, cHtmlTable_0090A448 *table, int row, bool place, bool fixed);   // 0x00909FF2
};

#pragma code_seg(".text$0090A448")
void cHtmlTable_0090A448::Slot3(cHTMLDrawContext *ctx)
{
	ctx->RenderLineElements(true);
	std::vector<cHtmlRow_0090A448 *>::iterator it = rows.begin();
	std::vector<cHtmlRow_0090A448 *>::iterator end = rows.end();
	int rowCount = rows.size();
	int colCount = MaxCols_0090A448();
	int x0 = ctx->f34 - ctx->r0.left + ctx->r1.left;
	int y0 = ctx->r1.top - ctx->r0.top + ctx->cursorY;
	heights.resize(rowCount);
	tops.resize(rowCount + 1);
	cols.resize(colCount + 1);
	std::fill(heights.begin(), heights.end(), 0);
	std::fill(tops.begin(), tops.end(), 0);
	int i;
	for (i = 0; i < colCount; ++i)
	{
		sHtmlCol_0090A448 &col = cols[i];
		col.minW = 0;
		col.maxW = 0;
		col.lo = 0;
		col.hi = ctx->f48 - ctx->f40;
		col.pos = 0;
	}
	int row = 0;
	int pos;   // running position: column x, then row y
	for (; it != end; ++it, ++row)
		(*it)->Layout(ctx, this, row, false, false);
	for (;;)
	{
		int sumMin = 0;
		int sumMax = 0;
		int sumSlack = 0;
		for (i = 0; i < colCount; ++i)
		{
			sHtmlCol_0090A448 &col = cols[i];
			int minW = col.minW;
			int maxW = col.maxW;
			int slack = maxW - minW;
			sumSlack += slack;
			sumMin += minW;
			sumMax += maxW;
			col.slack = slack;
			col.width = minW;
		}
		sumMax = ctx->f48 - ctx->f40;
		int avail = ctx->f48 - ctx->f40;
		sumMax = std::max(sumMax, avail);
		int extra = std::max(0, sumMax - sumMin);
		int slackLeft = sumSlack;
		pos = x0;
		for (i = 0; i < colCount; ++i)
		{
			sHtmlCol_0090A448 &col = cols[i];
			int add = 0;
			if (col.slack != 0)
			{
				add = (col.slack * extra + slackLeft - 1) / slackLeft;
				slackLeft -= col.slack;
				extra -= add;
			}
			col.pos = pos;
			pos += col.minW + add;
		}
		cols[colCount].pos = pos;
		pos = y0;
		for (row = 0; row < rowCount; ++row)
		{
			tops[row] = pos;
			pos += heights[row];
		}
		tops[row] = pos;
		if (sumMin > avail || sumSlack == 0)
			break;
		row = 0;
		for (it = rows.begin(); it != end; ++it, ++row)
			(*it)->Layout(ctx, this, row, true, false);
		for (i = 0; i < colCount; ++i)
		{
			if (cols[i].minW > cols[i].width)
				break;
		}
		if (i >= colCount)
			break;
	}
	std::fill(heights.begin(), heights.end(), 0);
	row = 0;
	for (it = rows.begin(); it != end; ++it, ++row)
		(*it)->Layout(ctx, this, row, true, false);
	tops.clear();
	pos = y0;
	for (row = 0; row < rowCount; ++row)
	{
		tops.push_back(pos);
		pos += heights[row];
	}
	tops.push_back(pos);
	row = 0;
	for (it = rows.begin(); it != end; ++it, ++row)
	{
		cHtmlRow_0090A448 *item = *it;
		ctx->cursorY = tops[row] - ctx->r1.top + ctx->r0.top;
		item->Layout(ctx, this, row, true, true);
	}
	ctx->cursorY = tops[row] - ctx->r1.top + ctx->r0.top;
	flag8 = true;
	area.Set(cols[0].pos, tops[0], cols[colCount].pos, tops[rowCount]);
	flag9 = true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

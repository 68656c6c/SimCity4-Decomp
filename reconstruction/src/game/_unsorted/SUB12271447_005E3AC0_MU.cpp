// Source: scanline seed fill, a published algorithm (P. Heckbert, "A Seed Fill Algorithm", Graphics Gems, 1990); an
// older draft in dec/ names it. Written from the listing with own names; the published code was not opened.
// Licence: the Graphics Gems terms (graphicsgems.org and LICENSE.md of github.com/erich666/GraphicsGems) allow use of
// the book's code in any program, credit not required; the code text itself may not be sold.
typedef int (*tGetValueFunction)(int x, int y, void *context);
typedef void (*tSetValueFunction)(int x, int y, int value, void *context);
typedef bool (*tCompareFunction)(int x, int y, int value, void *context);

struct cFillSpan_005E3AC0                                        // a span to look at next to one that is filled
{
	int y;                                              // the filled row
	int left, right;
	int step;                                           // from the filled row to the row to look at
};
// 0x27104 bytes. Push is visible to the caller in the binary: the fill loop has its body expanded twice.
class cFillSpanStack_005E3AC0
{
public:
	cFillSpanStack_005E3AC0() : mTop_005E3AC0(mSpans) {}
	bool IsEmpty() const { return mTop_005E3AC0 <= mSpans; }
	void Push(int y, int left, int right, int step)     // 0x5E3A00 (not byte-verified)
	{
		if (mTop_005E3AC0 < mSpans + 10000)
		{
			mTop_005E3AC0->y = y;
			mTop_005E3AC0->left = left;
			mTop_005E3AC0->right = right;
			mTop_005E3AC0->step = step;
			++mTop_005E3AC0;
		}
	}
	void Pop(int &y, int &left, int &right, int &step)  // 0x5E3A40 (not byte-verified)
	{
		if (mTop_005E3AC0 > mSpans)
		{
			--mTop_005E3AC0;
			y = mTop_005E3AC0->y + (step = mTop_005E3AC0->step);
			left = mTop_005E3AC0->left;
			right = mTop_005E3AC0->right;
		}
	}
private:
	cFillSpan_005E3AC0 mSpans[10000];
	cFillSpan_005E3AC0 *mTop_005E3AC0;                                    // +0x27100, one past the last used
};
struct cDefaultCompareContext_005E3AC0
{
	tGetValueFunction getValue;
	void *getContext;
};
bool CompareWithGetValue_005E3AC0(int x, int y, int value, void *context);            // 0x5E3A90: getValue(x, y) == value

// Fills the connected cells around (x, y) that compare equal to its value, inside [left, right) x [top, bottom).
#pragma code_seg(".text$005E3AC0")
void SeedFill_005E3AC0(int x, int y, int newValue, int left, int top, int right, int bottom, tGetValueFunction getValue, void *getContext,
	tSetValueFunction setValue_005E3AC0, void *setContext, tCompareFunction compare, void *compareContext)
{
	int spanStart, spanLeft, spanRight, step;
	int oldValue = getValue(x, y, getContext);
	cFillSpanStack_005E3AC0 *spans = new cFillSpanStack_005E3AC0;
	cDefaultCompareContext_005E3AC0 defaultContext;
	if (compare == 0)
	{
		compare = CompareWithGetValue_005E3AC0;
		defaultContext.getValue = getValue;
		defaultContext.getContext = getContext;
		compareContext = &defaultContext;
	}
	if (compare == CompareWithGetValue_005E3AC0 && oldValue == newValue)
		return;                                         // the stack is not freed here
	if (x >= left && x < right && y >= top && y < bottom)
	{
		if (y >= bottom - 1)
		{
			spans->Push(y - 1, x, x, 1);
			spans->Push(y, x, x, -1);
		}
		else
		{
			spans->Push(y, x, x, 1);
			spans->Push(y + 1, x, x, -1);
		}
		while (!spans->IsEmpty())
		{
			spans->Pop(y, spanLeft, spanRight, step);
			for (x = spanLeft; x >= left && compare(x, y, oldValue, compareContext); --x)
				setValue_005E3AC0(x, y, newValue, setContext);
			if (x >= spanLeft)
				goto skipDifferentCells;
			spanStart = x + 1;
			if (spanStart < spanLeft && y - step >= top && y - step < bottom)
				spans->Push(y, spanStart, spanLeft - 1, -step);
			x = spanLeft + 1;
			do
			{
				for (; x < right && compare(x, y, oldValue, compareContext); ++x)
					setValue_005E3AC0(x, y, newValue, setContext);
				if (y + step >= top && y + step < bottom)
					spans->Push(y, spanStart, x - 1, step);
				if (x > spanRight + 1 && y - step >= top && y - step < bottom)
					spans->Push(y, spanRight + 1, x - 1, -step);
skipDifferentCells:
				for (++x; x <= spanRight && !compare(x, y, oldValue, compareContext); ++x)
					;
				spanStart = x;
			}
			while (x <= spanRight);
		}
	}
	delete spans;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

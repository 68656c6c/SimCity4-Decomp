// cSC4WinIMECandidateList_0079CA90::SetupWindow: fills the grid with the candidates of the input method (number and text), sizes it
// and keeps the window inside its parent. Twin of the matched cGZWinIMECandidateList::SetupWindow (0x0099556F).
// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <algorithm>
#include <string>
#include "gzcom.h"

// codegen-only: a copy of cIGZString.h with novtable added, because the original constructors store only
// the cRZString vtable (no interface vtable store before it).
class __declspec(novtable) cIGZString : public cIGZUnknown
{
public:
	virtual void FromChar(const char *otherStr) = 0;
	virtual void FromChar(const char *otherStr, uint32_t length) = 0;
	virtual const char *ToChar() const = 0;
	virtual const char *Data() const = 0;
	virtual uint32_t Strlen() const = 0;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const = 0;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const = 0;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const = 0;
	virtual cIGZString &operator=(const cIGZString &other) = 0;
	virtual void Copy(const cIGZString &src) = 0;
	virtual void Resize(uint32_t newLength) = 0;
	virtual cIGZString &Append(const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Append(const cIGZString &src) = 0;
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen) = 0;
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src) = 0;
	virtual cIGZString &Erase(uint32_t position, uint32_t length) = 0;
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const = 0;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const = 0;
	virtual void Sprintf(const char *format, ...) = 0;
};


// codegen-only: as cRZString.h, with the default constructor inline, because it is expanded in this function.
class cRZString : public cIGZString, public std::string
{
public:
	cRZString() : refCount(0) {}
	// (with its default arguments, also the copy constructor)
	cRZString(const cRZString &src, uint32_t position = 0, uint32_t count = (uint32_t)-1)
		: std::string(src, position, count), refCount(0) {}   // inline (ix1, 26 Nov): out-of-line COMDAT copy at 0x408BE0
	// (inline, with an inline operator=: the original's temporaries built
	// from const char * drop the destructor's vptr store, which only an
	// inline body lets cl do; the game-code copies at 0x408480 and
	// 0x4D7ED0 are out-of-line copies of these)
	cRZString(const char *src) : std::string(src), refCount(0) {}
	cRZString(char c, uint32_t count) : std::string(count, c), refCount(0) {}
	cRZString(const std::string &src);   // out-of-line copy at 0x00408B90
	cRZString &operator=(const cRZString &src) { std::string::operator=(src); return *this; }
	cRZString(const char *src, uint32_t length);
	cRZString(const cIGZString &src);
	virtual ~cRZString() {}

	void MakeLower();

	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void FromChar(const char *otherStr);
	virtual void FromChar(const char *otherStr, uint32_t length);
	virtual const char *ToChar() const;
	virtual const char *Data() const;
	virtual uint32_t Strlen() const;
	virtual bool IsEqual(const cIGZString *other, bool caseSensitive) const;
	virtual bool IsEqual(const cIGZString &other, bool caseSensitive) const;
	virtual bool IsEqual(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual int CompareTo(const cIGZString &other, bool caseSensitive) const;
	virtual int CompareTo(const char *other, uint32_t otherLen, bool caseSensitive) const;
	virtual cIGZString &operator=(const cIGZString &other);
	virtual void Copy(const cIGZString &src);
	virtual void Resize(uint32_t newLength);
	virtual cIGZString &Append(const char *src, uint32_t srcLen);
	virtual cIGZString &Append(const cIGZString &src);
	virtual cIGZString &Insert(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Insert(uint32_t position, const cIGZString &src);
	virtual cIGZString &Replace(uint32_t position, const char *src, uint32_t srcLen);
	virtual cIGZString &Replace(uint32_t position, const cIGZString &src);
	virtual cIGZString &Erase(uint32_t position, uint32_t length);
	virtual uint32_t Find(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t Find(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const char *needle, uint32_t position, bool caseSensitive) const;
	virtual uint32_t RFind(const cIGZString &needle, uint32_t position, bool caseSensitive) const;
	virtual void Sprintf(const char *format, ...);

protected:
	uint32_t refCount;
};



uint32_t RZTextToString_0079CA90(const void *text, uint32_t length, int encoding, cIGZString *dest);

// As in the matched twin 0x0099556F: the binary computes width + 26 before height + 24 and before this + 4.
struct cSize_0079CA90
{
	int width, height;
	cSize_0079CA90(int width_, int height_) : width(width_), height(height_) {}
};

struct cRZRect
{
	int left;
	int top;
	int right;
	int bottom;

	int Height() const { return bottom - top; }
};

class cIGZWin
{
public:
	virtual void vfn_0x00_0079CA90(); virtual void vfn_0x04_0079CA90(); virtual void vfn_0x08_0079CA90(); virtual void vfn_0x0C_0079CA90();
	virtual void vfn_0x10_0079CA90(); virtual void vfn_0x14_0079CA90(); virtual void vfn_0x18_0079CA90(); virtual void vfn_0x1C_0079CA90();
	virtual void vfn_0x20_0079CA90(); virtual void vfn_0x24_0079CA90(); virtual void vfn_0x28_0079CA90(); virtual void vfn_0x2C_0079CA90();
	virtual void vfn_0x30_0079CA90(); virtual void vfn_0x34_0079CA90(); virtual void vfn_0x38_0079CA90(); virtual void vfn_0x3C_0079CA90();
	virtual void vfn_0x40_0079CA90(); virtual void vfn_0x44_0079CA90(); virtual void vfn_0x48_0079CA90(); virtual void vfn_0x4C_0079CA90();
	virtual void vfn_0x50_0079CA90(); virtual void vfn_0x54_0079CA90(); virtual void vfn_0x58_0079CA90(); virtual void vfn_0x5C_0079CA90();
	virtual void vfn_0x60_0079CA90(); virtual void vfn_0x64_0079CA90(); virtual void vfn_0x68_0079CA90(); virtual void vfn_0x6C_0079CA90();
	virtual void vfn_0x70_0079CA90(); virtual void vfn_0x74_0079CA90(); virtual void vfn_0x78_0079CA90(); virtual void vfn_0x7C_0079CA90();
	virtual void vfn_0x80_0079CA90(); virtual void vfn_0x84_0079CA90(); virtual void vfn_0x88_0079CA90(); virtual void vfn_0x8C_0079CA90();
	virtual void vfn_0x90_0079CA90(); virtual void vfn_0x94_0079CA90(); virtual void vfn_0x98_0079CA90(); virtual void vfn_0x9C_0079CA90();
	virtual void vfn_0xA0_0079CA90();
	virtual int GetW();   // +0xA4
	virtual int GetH();   // +0xA8
	virtual void vfn_0xAC_0079CA90(); virtual void vfn_0xB0_0079CA90(); virtual void vfn_0xB4_0079CA90(); virtual void vfn_0xB8_0079CA90();
	virtual void vfn_0xBC_0079CA90();
	virtual const cRZRect &GetArea();   // +0xC0
	virtual void vfn_0xC4_0079CA90(); virtual void vfn_0xC8_0079CA90(); virtual void vfn_0xCC_0079CA90(); virtual void vfn_0xD0_0079CA90();
	virtual bool SetSize(int width, int height);   // +0xD4
	virtual void vfn_0xD8_0079CA90();
	virtual bool SetArea(int left, int top, int right, int bottom);   // +0xDC
	virtual bool GZWinMoveTo(int x, int y);   // +0xE0
	virtual void vfn_0xE4_0079CA90(); virtual void vfn_0xE8_0079CA90(); virtual void vfn_0xEC_0079CA90(); virtual void vfn_0xF0_0079CA90();
	virtual void vfn_0xF4_0079CA90(); virtual void vfn_0xF8_0079CA90(); virtual void vfn_0xFC_0079CA90(); virtual void vfn_0x100_0079CA90();
	virtual void vfn_0x104_0079CA90(); virtual void vfn_0x108_0079CA90(); virtual void vfn_0x10C_0079CA90(); virtual void vfn_0x110_0079CA90();
	virtual void vfn_0x114_0079CA90(); virtual void vfn_0x118_0079CA90(); virtual void vfn_0x11C_0079CA90(); virtual void vfn_0x120_0079CA90();
	virtual void vfn_0x124_0079CA90(); virtual void vfn_0x128_0079CA90(); virtual void vfn_0x12C_0079CA90(); virtual void vfn_0x130_0079CA90();
	virtual void vfn_0x134_0079CA90(); virtual void vfn_0x138_0079CA90(); virtual void vfn_0x13C_0079CA90(); virtual void vfn_0x140_0079CA90();
	virtual void vfn_0x144_0079CA90(); virtual void vfn_0x148_0079CA90(); virtual void vfn_0x14C_0079CA90(); virtual void vfn_0x150_0079CA90();
	virtual void vfn_0x154_0079CA90(); virtual void vfn_0x158_0079CA90(); virtual void vfn_0x15C_0079CA90(); virtual void vfn_0x160_0079CA90();
	virtual void vfn_0x164_0079CA90(); virtual void vfn_0x168_0079CA90(); virtual void vfn_0x16C_0079CA90();
	virtual void InvalidateSelfAndParents();   // +0x170
};

class cIGZWinGrid_0079CA90
{
public:
	virtual void vfn_0x00_0079CA90(); virtual void vfn_0x04_0079CA90(); virtual void vfn_0x08_0079CA90(); virtual void vfn_0x0C_0079CA90();
	virtual void vfn_0x10_0079CA90();
	virtual cIGZWin *AsIGZWin();   // +0x14
	virtual void vfn_0x18_0079CA90(); virtual void vfn_0x1C_0079CA90(); virtual void vfn_0x20_0079CA90(); virtual void vfn_0x24_0079CA90();
	virtual void vfn_0x28_0079CA90(); virtual void vfn_0x2C_0079CA90(); virtual void vfn_0x30_0079CA90(); virtual void vfn_0x34_0079CA90();
	virtual void vfn_0x38_0079CA90(); virtual void vfn_0x3C_0079CA90(); virtual void vfn_0x40_0079CA90(); virtual void vfn_0x44_0079CA90();
	virtual void vfn_0x48_0079CA90(); virtual void vfn_0x4C_0079CA90(); virtual void vfn_0x50_0079CA90(); virtual void vfn_0x54_0079CA90();
	virtual void vfn_0x58_0079CA90(); virtual void vfn_0x5C_0079CA90(); virtual void vfn_0x60_0079CA90(); virtual void vfn_0x64_0079CA90();
	virtual bool SetCellGutters(int left, int top, int right, int bottom);   // +0x68
	virtual void vfn_0x6C_0079CA90(); virtual void vfn_0x70_0079CA90(); virtual void vfn_0x74_0079CA90(); virtual void vfn_0x78_0079CA90();
	virtual void vfn_0x7C_0079CA90(); virtual void vfn_0x80_0079CA90(); virtual void vfn_0x84_0079CA90(); virtual void vfn_0x88_0079CA90();
	virtual void vfn_0x8C_0079CA90(); virtual void vfn_0x90_0079CA90(); virtual void vfn_0x94_0079CA90(); virtual void vfn_0x98_0079CA90();
	virtual void vfn_0x9C_0079CA90(); virtual void vfn_0xA0_0079CA90(); virtual void vfn_0xA4_0079CA90(); virtual void vfn_0xA8_0079CA90();
	virtual void SetSelection(int column, int row);   // +0xAC
	virtual void vfn_0xB0_0079CA90(); virtual void vfn_0xB4_0079CA90(); virtual void vfn_0xB8_0079CA90(); virtual void vfn_0xBC_0079CA90();
	virtual void vfn_0xC0_0079CA90(); virtual void vfn_0xC4_0079CA90();
	virtual bool GetCellUsedRange(cRZRect &range);   // +0xC8
	virtual void vfn_0xCC_0079CA90(); virtual void vfn_0xD0_0079CA90(); virtual void vfn_0xD4_0079CA90(); virtual void vfn_0xD8_0079CA90();
	virtual void vfn_0xDC_0079CA90(); virtual void vfn_0xE0_0079CA90(); virtual void vfn_0xE4_0079CA90(); virtual void vfn_0xE8_0079CA90();
	virtual void vfn_0xEC_0079CA90(); virtual void vfn_0xF0_0079CA90(); virtual void vfn_0xF4_0079CA90(); virtual void vfn_0xF8_0079CA90();
	virtual void vfn_0xFC_0079CA90(); virtual void vfn_0x100_0079CA90();
	virtual void SetColumnWidth(int firstColumn, int count, int width);   // +0x104
	virtual bool SetDefaultRowHeight(int height);   // +0x108
	virtual void vfn_0x10C_0079CA90(); virtual void vfn_0x110_0079CA90(); virtual void vfn_0x114_0079CA90(); virtual void vfn_0x118_0079CA90();
	virtual void vfn_0x11C_0079CA90(); virtual void vfn_0x120_0079CA90(); virtual void vfn_0x124_0079CA90(); virtual void vfn_0x128_0079CA90();
	virtual void vfn_0x12C_0079CA90(); virtual void vfn_0x130_0079CA90(); virtual void vfn_0x134_0079CA90(); virtual void vfn_0x138_0079CA90();
	virtual void vfn_0x13C_0079CA90(); virtual void vfn_0x140_0079CA90(); virtual void vfn_0x144_0079CA90(); virtual void vfn_0x148_0079CA90();
	virtual void vfn_0x14C_0079CA90(); virtual void vfn_0x150_0079CA90(); virtual void vfn_0x154_0079CA90(); virtual void vfn_0x158_0079CA90();
	virtual void vfn_0x15C_0079CA90(); virtual void vfn_0x160_0079CA90(); virtual void vfn_0x164_0079CA90(); virtual void vfn_0x168_0079CA90();
	virtual bool SetCellColors(int column, int row, int which, uint32_t color);   // +0x16C
	virtual void vfn_0x170_0079CA90(); virtual void vfn_0x174_0079CA90(); virtual void vfn_0x178_0079CA90(); virtual void vfn_0x17C_0079CA90();
	virtual void vfn_0x180_0079CA90(); virtual void vfn_0x184_0079CA90(); virtual void vfn_0x188_0079CA90(); virtual void vfn_0x18C_0079CA90();
	virtual void vfn_0x190_0079CA90();
	virtual void DeleteRows(int firstRow, int count, int flags);   // +0x194
	virtual void vfn_0x198_0079CA90(); virtual void vfn_0x19C_0079CA90(); virtual void vfn_0x1A0_0079CA90();
	virtual void MakeCellVisible(int column, int row);   // +0x1A4
	virtual void vfn_0x1A8_0079CA90(); virtual void vfn_0x1AC_0079CA90(); virtual void vfn_0x1B0_0079CA90(); virtual void vfn_0x1B4_0079CA90();
	virtual void vfn_0x1B8_0079CA90(); virtual void vfn_0x1BC_0079CA90();
	virtual bool SetCellTextValue(int column, int row, const char *text, uint32_t length, int flags, bool redraw);   // +0x1C0
};

class cIGZFont_0079CA90
{
public:
	virtual void vfn_0x00_0079CA90(); virtual void vfn_0x04_0079CA90(); virtual void vfn_0x08_0079CA90(); virtual void vfn_0x0C_0079CA90();
	virtual void vfn_0x10_0079CA90(); virtual void vfn_0x14_0079CA90(); virtual void vfn_0x18_0079CA90(); virtual void vfn_0x1C_0079CA90();
	virtual void vfn_0x20_0079CA90(); virtual void vfn_0x24_0079CA90(); virtual void vfn_0x28_0079CA90(); virtual void vfn_0x2C_0079CA90();
	virtual void vfn_0x30_0079CA90(); virtual void vfn_0x34_0079CA90(); virtual void vfn_0x38_0079CA90(); virtual void vfn_0x3C_0079CA90();
	virtual void vfn_0x40_0079CA90(); virtual void vfn_0x44_0079CA90(); virtual void vfn_0x48_0079CA90(); virtual void vfn_0x4C_0079CA90();
	virtual void vfn_0x50_0079CA90(); virtual void vfn_0x54_0079CA90(); virtual void vfn_0x58_0079CA90(); virtual void vfn_0x5C_0079CA90();
	virtual void vfn_0x60_0079CA90(); virtual void vfn_0x64_0079CA90(); virtual void vfn_0x68_0079CA90(); virtual void vfn_0x6C_0079CA90();
	virtual void vfn_0x70_0079CA90(); virtual void vfn_0x74_0079CA90(); virtual void vfn_0x78_0079CA90(); virtual void vfn_0x7C_0079CA90();
	virtual void vfn_0x80_0079CA90(); virtual void vfn_0x84_0079CA90(); virtual void vfn_0x88_0079CA90(); virtual void vfn_0x8C_0079CA90();
	virtual void vfn_0x90_0079CA90();
	virtual int CharHeight(const void *text, uint32_t length);   // +0x94
	virtual void vfn_0x98_0079CA90(); virtual void vfn_0x9C_0079CA90(); virtual void vfn_0xA0_0079CA90(); virtual void vfn_0xA4_0079CA90();
	virtual void vfn_0xA8_0079CA90(); virtual void vfn_0xAC_0079CA90(); virtual void vfn_0xB0_0079CA90(); virtual void vfn_0xB4_0079CA90();
	virtual void vfn_0xB8_0079CA90(); virtual void vfn_0xBC_0079CA90();
	virtual int GetStringWidth(const void *text, uint32_t length);   // +0xC0
};

struct cGZIMECandidateListData_0079CA90
{
	const unsigned short **mCandidates;
	uint32_t mCount;
	int mSelection;
};

class cIGZWinIMECandidateList_0079CA90
{
public:
	virtual void vfn_0x00_0079CA90(); virtual void vfn_0x04_0079CA90(); virtual void vfn_0x08_0079CA90(); virtual void vfn_0x0C_0079CA90();
	virtual void vfn_0x10_0079CA90(); virtual void vfn_0x14_0079CA90(); virtual void vfn_0x18_0079CA90(); virtual void vfn_0x1C_0079CA90();
	virtual void vfn_0x20_0079CA90(); virtual void vfn_0x24_0079CA90(); virtual void vfn_0x28_0079CA90(); virtual void vfn_0x2C_0079CA90();
	virtual void vfn_0x30_0079CA90(); virtual void vfn_0x34_0079CA90(); virtual void vfn_0x38_0079CA90(); virtual void vfn_0x3C_0079CA90();
	virtual void vfn_0x40_0079CA90();
	virtual void SetupWindow(cGZIMECandidateListData_0079CA90 *data);   // +0x44
};

class cGZWin : public cIGZWin
{
public:
	uint8_t pad_0x04[0x44];
	cIGZWin *mParentWin;   // +0x4C of the list
	uint8_t pad_0x4C[0xFC];
};

class cSC4WinIMECandidateList_0079CA90 : public cIGZWinIMECandidateList_0079CA90, public cGZWin
{
public:
	virtual void SetupWindow(cGZIMECandidateListData_0079CA90 *data);

	// +0x14C and +0x150 are members of the base cGZWinIMECandidateList (its GetFont 0x009949E4 reads +0x150), flattened here
	cIGZWinGrid_0079CA90 *mGrid;   // +0x14C
	cIGZFont_0079CA90 *mFont;      // +0x150
	uint32_t mDefaultFontColor;  // +0x154, MakeFillColor(0x30, 0x3e, 0x59) in Init
	uint32_t mCellColor;  // +0x158, MakeFillColor(0xff, 0xff, 0xff) in Init (0x0079C800)
};

#pragma code_seg(".text$0079CA90")
void cSC4WinIMECandidateList_0079CA90::SetupWindow(cGZIMECandidateListData_0079CA90 *data)
{
	int rowHeight = mFont->CharHeight(0, 0);
	cRZRect usedRange;
	mGrid->GetCellUsedRange(usedRange);
	if (usedRange.Height())
		mGrid->DeleteRows(0, usedRange.Height(), 3);
	mGrid->SetDefaultRowHeight(rowHeight);
	mGrid->SetColumnWidth(1, 1, 0);
	mGrid->SetColumnWidth(3, 1, 2);

	int numberWidth = 17;
	int textWidth = 18;
	for (int i = 0; i < data->mCount; i++)
	{
		cRZString text;
		text.Sprintf("%d", i % 9 + 1);
		mGrid->SetCellTextValue(0, i, text.data(), text.size(), 1, false);
		int width = mFont->GetStringWidth(text.data(), text.size()) + 2;
		if (numberWidth < width)
			numberWidth = width;

		std::basic_string<unsigned short> candidate_0079CA90(data->mCandidates[i]);
		RZTextToString_0079CA90(candidate_0079CA90.data(), candidate_0079CA90.size(), 0x10, &text);
		mGrid->SetCellTextValue(2, i, text.data(), text.size(), 1, false);
		width = mFont->GetStringWidth(text.data(), text.size()) + 2;
		if (textWidth < width)
			textWidth = width;

		mGrid->SetCellColors(0, i, 4, mCellColor);
		mGrid->SetCellColors(2, i, 5, mCellColor);
	}
	numberWidth += 4;
	textWidth += 4;

	int gutter = rowHeight / 8;
	uint32_t rows = std::min(data->mCount, 9u);
	int textColumn = textWidth + gutter * 2;
	int gridWidth = textColumn + numberWidth + 2;
	int gridHeight = (rowHeight + gutter * 2) * rows;
	mGrid->SetCellGutters(gutter, gutter, gutter, gutter);
	mGrid->SetColumnWidth(0, 1, numberWidth + gutter * 2);
	mGrid->SetColumnWidth(2, 1, textColumn);
	mGrid->AsIGZWin()->SetSize(gridWidth, gridHeight);
	mGrid->AsIGZWin()->GZWinMoveTo(12, 12);
	mGrid->SetSelection(0, data->mSelection);
	mGrid->MakeCellVisible(0, data->mSelection);

	cSize_0079CA90 windowSize_0079CA90(gridWidth + 26, gridHeight + 24);
	SetSize(windowSize_0079CA90.width, windowSize_0079CA90.height);
	cSize_0079CA90 parentSize_0079CA90(mParentWin->GetW(), mParentWin->GetH());
	cRZRect area = GetArea();
	bool moved = false;
	if (area.left <= 0)
	{
		area.left = 1;
		moved = true;
	}
	if (area.top <= 0)
	{
		area.top = 1;
		moved = true;
	}
	if (area.right >= parentSize_0079CA90.width)
	{
		int offset = parentSize_0079CA90.width - area.right - 1;
		area.left += offset;
		area.right += offset;
		moved = true;
	}
	if (area.bottom >= parentSize_0079CA90.height)
	{
		int offset = parentSize_0079CA90.height - area.bottom - 1;
		area.top += offset;
		area.bottom += offset;
		moved = true;
	}
	if (moved)
		SetArea(area.left, area.top, area.right, area.bottom);
	InvalidateSelfAndParents();
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6

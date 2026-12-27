// flags: o1
#include <string>
#include <algorithm>
#include "models/GZWinCore.h"

template <int N> struct Slot_009C61D1 {};
template <class B, int N> struct FillTo_009C61D1 : FillTo_009C61D1<B, N - 1> { virtual void vfn_009C61D1(Slot_009C61D1<N>) = 0; };
template <class B> struct FillTo_009C61D1<B, 2> : B {};

struct cIGZLineFont : public FillTo_009C61D1<cIGZUnknown, 47>
{
	virtual int32_t Width(const char *text, uint32_t length) = 0;   // 0xC0
};

class cIGZWinLineInput_009C61D1 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;
};

// (a framework string: vtable, std::string, reference count)
class cLIText : public std::string
{
public:
	cLIText();            // 0x00578390
	virtual ~cLIText();   // 0x00414250
private:
	uint32_t refCount;
};

uint32_t __cdecl RZNextCharLength_009C61D1(const char *text, uint32_t length, int32_t encoding);   // 0x009106A9

class cGZWinLineInput_009C61D1 : public cGZWin, public cIGZWinLineInput_009C61D1
{
public:
	bool UpdateViewLocation();   // 0x009C61D1

protected:
	int32_t encoding;                          // +0xDC
	uint32_t caret;                            // +0xE0
	int32_t selStart;                          // +0xE4
	int32_t selEnd;                            // +0xE8
	uint32_t scroll;                           // +0xEC, first character shown
	cLIText text;                              // +0xF0
	uint8_t flag104;                           // +0x104
	uint8_t pad_0x105[3];
	cIGZLineFont *font;                        // +0x108
	uint8_t pad_0x10c[0x140 - 0x10c];
	int8_t gutters[4];                         // +0x140: left, top, right, bottom
};

#pragma code_seg(".text$009C61D1")
// scrolls the text so that the caret is visible
bool cGZWinLineInput_009C61D1::UpdateViewLocation()
{
	if (text.empty())
	{
		caret = 0;
		scroll = 0;
	}
	else if (caret <= scroll)
	{
		scroll = std::min<int32_t>(caret, text.size() - 1);
	}
	else
	{
		// the edges of the text area as GZPaint (0x009C6B03) computes them
		int32_t left = gutters[0] + rect24.left;
		int32_t right = rect24.right - gutters[2];
		int32_t width = right - left;
		while (font->Width(&text[scroll], caret - scroll) > width)
			scroll += RZNextCharLength_009C61D1(text.begin() + scroll, text.size() - scroll, encoding);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

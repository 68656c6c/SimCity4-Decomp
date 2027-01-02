// flags: o1
#include <string>
#include <algorithm>
#include "cIGZWinLineInput.h"
#include "cGZWinLineInput.h"

uint32_t __cdecl RZNextCharLength_009C61D1(const char *text, uint32_t length, int32_t encoding);   // 0x009106A9

#pragma code_seg(".text$009C61D1")
// scrolls the text so that the caret is visible
bool cGZWinLineInput::UpdateViewLocation()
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
		while (static_cast<int32_t>(font->GetStringWidth(&text[scroll], caret - scroll)) > width)
			scroll += RZNextCharLength_009C61D1(text.begin() + scroll, text.size() - scroll, encoding);
	}
	return true;
}
#pragma code_seg()

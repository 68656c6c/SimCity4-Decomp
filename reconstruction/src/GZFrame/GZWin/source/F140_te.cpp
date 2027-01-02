// flags: o1
#include "cGZWinTextEdit.h"

#pragma code_seg(".text$009BD399")
bool cGZWinTextEdit::GetCaretColor(uint32_t &color) const
{
	uint32_t packed = colors[kColorCaret];
	color = const_cast<cGZWinTextEdit *>(this)->ConvertPackedRGBToNative(packed);
	return true;
}

#pragma code_seg(".text$009BD47F")
uint32_t cGZWinTextEdit::GetHighlightFillColor()
{
	uint32_t packed = colors[kColorHighlightFill];
	return ConvertPackedRGBToNative(packed);
}

#pragma code_seg(".text$009BD4E4")
void cGZWinTextEdit::GetOutlineUse(bool &use, uint32_t &color) const
{
	use = (editFlags & kFlagOutline) != 0;
	uint32_t packed = colors[kColorOutline];
	color = const_cast<cGZWinTextEdit *>(this)->ConvertPackedRGBToNative(packed);
}
#pragma code_seg()

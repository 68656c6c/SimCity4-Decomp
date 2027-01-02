#include "cSC4MySim.h"

#pragma code_seg(".text$00424CD0")
bool cSC4MySim::GetEQAsText(cIGZString &text)
{
	text.Sprintf("%d", (int32_t)mEQ);
	return true;
}
#pragma code_seg()

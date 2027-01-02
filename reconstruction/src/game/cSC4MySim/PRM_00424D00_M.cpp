#include "cSC4MySim.h"

class cISCStringDetokenizer;
void SC4LoadString(cIGZString &text, uint32_t group, uint32_t instance, cISCStringDetokenizer *detokenizer);   // 0x00603040

#pragma code_seg(".text$00424D00")
bool cSC4MySim::GetHQAsText(cIGZString &text)
{
	if (!mState)
		return false;
	if (mHQ < 50.0f)
	{
		SC4LoadString(text, 0xea5524eb, 0xa5fe2df, 0);
		return true;
	}
	if (mHQ < 100.0f)
	{
		SC4LoadString(text, 0x6a231eaa, 0xaa317340, 0);
		return true;
	}
	SC4LoadString(text, 0xea5524eb, 0x6a5fe294, 0);
	return true;
}
#pragma code_seg()

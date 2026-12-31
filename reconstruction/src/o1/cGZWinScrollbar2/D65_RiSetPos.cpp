// flags: o1
// cGZWinScrollbar2::SetValue: the override of cIGZWinScrollbar2 slot 6; it runs with `this` adjusted to that base at +0xD8.
#include "cGZWinScrollbar2.h"

__forceinline void LimitTo(int32_t &v, int32_t most) { if (v > most) v = most; }
__forceinline void RaiseTo(int32_t &v, int32_t least) { if (v < least) v = least; }

#pragma code_seg(".text$009D7DE1")
bool cGZWinScrollbar2::SetValue(int32_t v, bool notify)
{
	LimitTo(v, maximum - pageSize);
	RaiseTo(v, minimum);
	int32_t newValue = v;
	if (newValue != value)
	{
		layoutFlags |= kPositionsChanged;
		InvalidateSelfAndParents();
		value = newValue;
		if (notify && IsInitialized())
			SendMsg(notificationTarget, kMessageValueChanged, reinterpret_cast<uint32_t>(static_cast<cIGZWin *>(this)), GetID(), v);
	}
	return true;
}
#pragma code_seg()

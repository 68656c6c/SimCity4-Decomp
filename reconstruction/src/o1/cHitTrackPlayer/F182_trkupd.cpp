// flags: o1
// (f182) Update 0x0093DF4C (EH function: contiguous with its catch funclet 0x0093E0DF and the loop tail 0x0093E0FC). Falls off the end like the original (al = whatever the last call left); signed min of the remaining wait and elapsed.
// Near miss: cHitTrackPlayer::HandleTimerCallback (0x0093DF4C). Everything matches except register
// allocation in the "if (f44) f44 -= min(elapsed, f44)" block (the original
// keeps the value in ecx and the pointer in eax and loads elapsed into edx
// first; here they are the other way round), which shifts later jump targets.
#include "cHitTrackPlayer.h"
#include <algorithm>

template <class T> inline const T &MinOf(const T &a, const T &b)
{
	return (b < a) ? b : a;
}

#pragma code_seg(".text$0093DF4C")
bool cHitTrackPlayer::HandleTimerCallback(uint32_t elapsed)
{
	if (f5c == 0)
	{
		std::list<cRZAutoRefCount<cI206077D2> >::iterator it = list98.begin();
		std::list<cRZAutoRefCount<cI206077D2> >::iterator end = list98.end();
		while (it != end)
		{
			if ((*it)->IsPlaying())
				++it;
			else
				it = list98.erase(it);
		}
		if (b58 || !list98.empty())
		{
			cIPropertyStore *store = static_cast<cIPropertyStore *>(this);
			if (store->GetRegisterVal(0xFF0AD592))
			{
				uint32_t id = store->GetRegisterVal(0xFF47F685);
				int value = store->GetRegisterVal(id);
				int target = store->GetRegisterVal(0xFF2D16F2);
				int rate = store->GetRegisterVal(0xFFD1C82F);
				if (rate == 0)
					store->SetRegisterVal(0xFF0AD592, 0, false);
				if ((value < target) ^ (rate > 0))
					rate = -rate;
				value += rate * (int)elapsed / 1000;
				bool quiet = false;
				if ((rate > 0 && value > target) || (rate < 0 && value < target))
				{
					value = target;
					store->SetRegisterVal(0xFF0AD592, 0, false);
				}
				store->SetRegisterVal(id, value, quiet);
			}
			if (b100)
			{
				if (!store->GetRegisterVal(0xFF0AD592))
				{
					b100 = false;
					return static_cast<cI206077D2 *>(this)->Kill();
				}
			}
			if (f44)
				f44 -= std::min((int &)f44, (int &)elapsed);
			int count = 0;
			while (f5c == 0 && b58 && f44 == 0)
			{
				try
				{
					DoCommand();
				}
				catch (...)
				{
					RZGetServiceBB1BD9A8()->Log(this, "Unknown exception while executing instruction");
				}
				if (count++ > 100)
					RZGetServiceBB1BD9A8()->Log(this, "Too many instructions executed without wait (infinite loop?)");
			}
			if (f48)
			{
				if (--f48 == 0)
					Restart();
			}
		}
		else
			return static_cast<cI206077D2 *>(this)->Kill();
	}
}

#pragma code_seg()

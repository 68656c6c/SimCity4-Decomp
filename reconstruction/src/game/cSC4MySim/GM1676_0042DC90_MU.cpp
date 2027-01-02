#include "cIGZFramework.h"
#include "cIGZWinMgr.h"
#include "cSC4MySim.h"
#include "models/RZSysServPtr.h"

cIGZFramework *RZGetFramework();   // 0x008793EC

// expanded here, unlike its destructor (0x004177F0)
typedef cRZSysServPtrGame<cIGZWinMgr, 0x000005A4, 0xA417445E> cIGZWinMgrPtr;
template <> inline cIGZWinMgrPtr::cRZSysServPtrGame() : srv(0)
{
	cIGZFramework *framework = RZGetFramework();
	if (framework)
		framework->GetSystemService(0xA417445E, 0x000005A4, (void **)&srv);
}

#pragma code_seg(".text$0042DC90")
void cSC4MySim::simulate_day()
{
	bool skip = !mState || cIGZWinMgrPtr()->IsModal();
	if (skip)
		return;
	if (!mJob && !mJobCity && !mRetired && mState == 2 && !FindNewJob())
		mDaysWithoutJob++;
	if (mCheckCommute)
	{
		CheckCommute();
		mCheckCommute = false;
	}
	ActivateLuaContext();
	simulate_balloons(false);
	cSC4Advisor::simulate_day();
	if (mDay - mLastTripUpdateDay > 0)
	{
		mLastTripUpdateDay = mDay;
		UpdateTripVariables(-1, -1, -1, -1, false);
	}
	if (mPylon && mPylonTimer.IsTimerRunning())
	{
		if (mPylon->GetDragState())
			mPylonTimer.Stop();
		else if (mPylonTimer.GetElapsedTime() > 5)
		{
			ReleasePylon();
			mPylonTimer.Stop();
		}
	}
}
#pragma code_seg()

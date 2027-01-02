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

#pragma code_seg(".text$0042DDF0")
void cSC4MySim::simulate_month()
{
	bool skip = !mState || cIGZWinMgrPtr()->IsModal();
	if (!skip)
	{
		if (mMonth % 12 == mBirthMonth)
			mAge++;
		if (mJob || mJobCity)
			CheckCommute();
		UpdateVariables();
		mEQChange = mEQ - mEQHistory[mEQHistoryIndex];
		mEQHistory[mEQHistoryIndex] = mEQ;
		if (++mEQHistoryIndex == 6)
			mEQHistoryIndex = 0;
		mHQChange = mHQ - mHQHistory[mHQHistoryIndex];
		mHQHistory[mHQHistoryIndex] = mHQ;
		if (++mHQHistoryIndex == 6)
			mHQHistoryIndex = 0;
		ActivateLuaContext();
		cSC4Advisor::simulate_month();
	}
}
#pragma code_seg()

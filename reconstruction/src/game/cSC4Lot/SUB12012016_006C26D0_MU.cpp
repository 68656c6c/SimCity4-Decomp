#include "cSC4Lot.h"
#include "cIGZDate.h"
#include "cIGZMessageServer2.h"
#include "cISC4Simulator.h"
#include "cRZMessage2Standard.h"
#include "RZNodePool.h"

extern cIGZMessageServer2 *DAT_00b43ccc;
extern cISC4Simulator *DAT_00b43d5c;
extern cNodePool DAT_00b0d3ac;

// the same function as 0x006BF430, expanded here
inline void *cSC4Lot::operator new(size_t size)
{
	return TakePoolBlock(DAT_00b0d3ac);
}

#pragma code_seg(".text$006C26D0")
void cSC4Lot::SetCondition(uint32_t dwBuildingCondition)
{
	// the same bytes need this order of the operands and the read of the old value inside the branch
	if (dwBuildingCondition != mCondition)
	{
		uint8_t oldCondition = mCondition;
		mCondition = (uint8_t)dwBuildingCondition;
		if (mState == kStateAbandoned)
			mStateChangeDay = DAT_00b43d5c->GetSimDate()->DayNumber();
		// the message carries a copy of the lot as it is now
		cSC4Lot *snapshot = new cSC4Lot(*this);
		if (snapshot)
			snapshot->AddRef();
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xe99b3d4d);
		message->SetIGZUnknown(static_cast<cISC4Lot *>(snapshot));
		message->SetData1(oldCondition);
		message->SetData2(mCondition);
		message->SetData3(mBuildingType);
		DAT_00b43ccc->MessagePost(message, 0);
		message->Release();
		if (snapshot)
			snapshot->Release();
	}
}
#pragma code_seg()

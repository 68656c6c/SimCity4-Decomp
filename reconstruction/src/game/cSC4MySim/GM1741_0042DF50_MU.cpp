#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4MySim.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

// 0x00426480. The program has it expanded in DeleteFromGame.
inline bool cSC4MySim::ReleasePylon()
{
	if (mPylon)
	{
		mPylon->Shutdown();
		mPylon = 0;
		mPylonLocked = false;
	}
	return true;
}

#pragma code_seg(".text$0042DF50")
bool cSC4MySim::DeleteFromGame()
{
	mDispatch->Shutdown();
	ReleasePylon();
	mCarKey = cGZPersistResourceKey();
	mPedestrianKey = cGZPersistResourceKey();
	MoveOut();
	mState = 0;
	HideLocation();
	ResetAdvisorState();
	cRZMessage2Standard *msg = new cRZMessage2Standard;
	if (msg)
		msg->AddRef();
	msg->SetType(kSC4MessageMySims_MySimsChanged);
	gMessageServer->MessageSend(msg);
	msg->Release();
	return true;
}
#pragma code_seg()

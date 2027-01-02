#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4MySim.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer;   // 0x00B43CCC

#pragma code_seg(".text$0042BF70")
void cSC4MySim::AnnounceMoveIn()
{
	if (RequestToPlaySound())
	{
		cRZMessage2Standard *msg = new cRZMessage2Standard;
		if (msg)
			msg->AddRef();
		msg->SetType(kSC4MessageMySims_MySimMovedIn);
		msg->SetIGZUnknown(mResidence->AsOccupant());
		msg->SetData1(mIsMale);
		msg->SetData2(mWealth);
		gMessageServer->MessageSend(msg);
		msg->Release();
	}
	UpdateVariables();
	PushEvent(0xca3e87a8, 0);
}
#pragma code_seg()

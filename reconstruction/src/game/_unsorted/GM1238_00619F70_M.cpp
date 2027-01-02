#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4NetworkOccupant.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$00619F70")
void cSC4NetworkOccupant::ClearNetworkFlag(uint32_t flag)
{
	if ((flag & kUsable) && (networkFlags & kUsable)) {
		cIGZMessageServer2 *server = DAT_00b43ccc;
		cRZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(kSC4MessageNetworkOccupantUsableChange);
		message->SetIGZUnknown(static_cast<cISC4NetworkOccupant *>(this));
		message->SetData1(0);
		server->MessagePost(message, false);
		message->Release();
	}
	if (flag & kTranslucent)
		SetTranslucency(false, 0xff);
	networkFlags &= ~flag;
}
#pragma code_seg()

#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4NetworkOccupant.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$0061B880")
void cSC4NetworkOccupant::SetUnderTexture(uint32_t textureID)
{
	if (textureID != underTexture) {
		underTexture = textureID;
		cIGZMessageServer2 *server = DAT_00b43ccc;
		cRZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(kSC4MessageChangeOccupant);
		message->SetIGZUnknown(static_cast<cISC4Occupant *>(this));
		message->SetData1(reinterpret_cast<uint32_t>(static_cast<cISC4Occupant *>(this)));
		message->SetData2(1);
		message->SetData3(0xc772bf98);
		server->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()

#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4BuildingDevelopmentSimulator.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *DAT_00b43ccc;
extern int DAT_00b48558;   // number of entries of mBuildingExemplarKeyMap (0x00B48548)

#pragma code_seg(".text$00695FD0")
void cSC4BuildingDevelopmentSimulator::PostBuildingTypesUpdatedMessage()
{
	cIGZMessageServer2 *server = DAT_00b43ccc;
	if (server) {
		cIGZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(kSC4MessageBuildingTypesUpdated);
		message->SetVoid1(0);
		message->SetData2(DAT_00b48558);
		server->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()

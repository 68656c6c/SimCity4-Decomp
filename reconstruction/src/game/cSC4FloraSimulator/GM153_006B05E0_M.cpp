#include "cIGZMessageServer2.h"
#include "cRZMessage2Standard.h"
#include "cSC4FloraSimulator.h"
#include "SC4MessageIDs.h"

extern cIGZMessageServer2 *gMessageServer_00B43CCC;
extern int gFloraTypeCount_00B49054;   // the number of elements of mFloraDataMap

#pragma code_seg(".text$006B05E0")
void cSC4FloraSimulator::PostFloraTypesUpdatedMessage()
{
	cIGZMessageServer2 *messageServer = gMessageServer_00B43CCC;
	if (messageServer)
	{
		cIGZMessage2Standard *message = new cRZMessage2Standard;
		message->AddRef();
		message->SetType(kSC4MessageFloraTypesUpdated);
		message->SetVoid1(this);
		message->SetIGZUnknown(static_cast<cISC4FloraSimulator *>(this));
		message->SetData2(gFloraTypeCount_00B49054);
		messageServer->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()

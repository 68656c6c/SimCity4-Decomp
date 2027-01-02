#include "cSC4EffectsManager.h"
#include "cIGZMessageServer2.h"
#include "cISC4View3DWin.h"
#include "cRZMessage2Standard.h"

extern cISC4View3DWin *DAT_00b43dc4;
extern cIGZMessageServer2 *DAT_00b43ccc;

#pragma code_seg(".text$0058E4E0")
// Reads the effect files. An error is shown in the view window.
void cSC4EffectsManager::ParseEffectsFiles()
{
	if (!fileParser->ParseFiles())
	{
		const char *error = fileParser->ErrorString();
		if (DAT_00b43dc4)
			DAT_00b43dc4->SetErrorReportString(error);
		return;
	}
	if (DAT_00b43dc4)
		DAT_00b43dc4->SetErrorReportString(0);
	cIGZMessageServer2 *server = DAT_00b43ccc;
	if (server)
	{
		cRZMessage2Standard *message = new cRZMessage2Standard;
		if (message)
			message->AddRef();
		message->SetType(0xc9f775bb);
		server->MessagePost(message, false);
		message->Release();
	}
}
#pragma code_seg()

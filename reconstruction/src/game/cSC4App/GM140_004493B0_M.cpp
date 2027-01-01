#include "cIGZCOM.h"
#include "cRZCOMDllDirector.h"
#include "cSC4App.h"
#include "SC4Preferences.h"

cRZCOMDllDirector *RZGetCOMDllDirector();   // 0x0087B212
cIGZCOM *GZCOM();                           // 0x0090DDF1
cRZCOMDllDirector *G140Y_Dir1_00460F80();
cRZCOMDllDirector *G140Y_Dir2_004ECD60();
cRZCOMDllDirector *G140Y_Dir3_008F677C();

#pragma code_seg(".text$004493B0")
void cSC4App::AddCOMDirectors()
{
	cRZCOMDllDirector *mainDirector = RZGetCOMDllDirector();
	cIGZCOM *com = GZCOM();
	cRZCOMDllDirector *director = G140Y_Dir1_00460F80();
	mainDirector->AddDirector(director);
	director->OnStart(com);
	if (mPreferences->audio.field_0x65)
	{
		director = G140Y_Dir2_004ECD60();
		mainDirector->AddDirector(director);
		director->OnStart(com);
	}
	director = G140Y_Dir3_008F677C();
	mainDirector->AddDirector(director);
	director->OnStart(com);
}
#pragma code_seg()

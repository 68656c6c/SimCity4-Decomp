#include "cIGZSndSys.h"
#include "cSC4Automaton.h"

cIGZSndSys *SSP_00913c9e();

#pragma code_seg(".text$0050BA50")
bool cSC4Automaton::Shutdown()
{
	UnregisterInGameDataRegistry();
	effects.vfn_0x1c(1);
	effects.SetModel(0);
	if (IsInitialized())
	{
		HandleExitState(GetState());
		ClearStateStack();
		leader = 0;
		if (occupantFlags & 1)
			PlaceInOccupantManager(false);
		if (occupantFlags & 2)
			PlaceInRenderer(false);
		ShutdownGhostModel();
		UnloadModels();
		for (std::list<cRZAutoRefCount<cIGZMessageTarget2> >::iterator it = callbacks.begin(); it != callbacks.end(); ++it)
			*it = 0;
		callbacks.clear();
		attractionController = 0;
		automataFlags = 0;
		radius = 0.0f;
		dispatchInfoID = 0;
		if (activeSoundHandle)
			SSP_00913c9e()->PostEvent(0x6a451908, activeSoundHandle, 0, 0, 0);
		activeSoundHandle = 0;
		cSC4Occupant::Shutdown();
	}
	return true;
}
#pragma code_seg()

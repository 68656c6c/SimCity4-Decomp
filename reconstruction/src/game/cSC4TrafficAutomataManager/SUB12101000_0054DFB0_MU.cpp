#include "cSC4TrafficAutomataManager.h"
#include "cISC4Automaton.h"

#pragma code_seg(".text$0054DFB0")
bool cSC4TrafficAutomataManager::IsAutomatonOnscreen(cISC4Automaton *automaton)
{
	bool onscreen = false;
	if (automaton)
	{
		cS3DVector3 position;
		SC4Rect<float> area(visibleArea.left - 48.0f, visibleArea.top - 48.0f, visibleArea.right + 48.0f, visibleArea.bottom + 48.0f);
		automaton->GetPosition(position);
		if (area.Contains(position.x, position.z))
			onscreen = true;
	}
	return onscreen;
}
#pragma code_seg()

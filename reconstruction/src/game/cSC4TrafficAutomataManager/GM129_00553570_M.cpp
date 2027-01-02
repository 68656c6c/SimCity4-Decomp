#include "cSC4TrafficAutomataManager.h"
#include "cIGZOStream.h"

#pragma code_seg(".text$00553570")
bool cSC4TrafficAutomataManager::Write(cIGZOStream &stream)
{
	stream.SetUint16(3);   // the version
	bool result = cSC4AutomataManager::Write(stream);
	if (result)
	{
		stream.SetUint32(defaultPathType);
		int32_t layer = 0;
		if (currentLayer != layers.end())
			layer = currentLayer->layer;
		stream.SetUint32(layer);
		result = effectManager.Write(stream);
	}
	return result;
}
#pragma code_seg()

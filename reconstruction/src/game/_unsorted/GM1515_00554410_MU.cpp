#include "cSC4TrafficAutomataManager.h"
#include "cIGZIStream.h"

#pragma code_seg(".text$00554410")
bool cSC4TrafficAutomataManager::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 2 && version != 3)
		return false;
	bool result = cSC4AutomataManager::Read(stream);
	if (result)
	{
		uint32_t pathType;
		stream.GetUint32(pathType);   // read and not used
		currentLayer = layers.begin();
		uint32_t layer;
		stream.GetUint32(layer);
		if (layer)
		{
			while (currentLayer != layers.end())
			{
				if (currentLayer->layer == layer)
					break;
				++currentLayer;
			}
		}
		if (version > 2)
			result = effectManager.Read(stream);
	}
	return result;
}
#pragma code_seg()

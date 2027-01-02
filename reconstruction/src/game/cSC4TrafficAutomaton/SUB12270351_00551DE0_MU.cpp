// cSC4TrafficAutomaton::Write: the automaton's own state, the current path tile and the queued route steps.
#include <deque>
#include "cIGZOStream.h"
#include "cSC4TrafficAutomaton.h"

bool WriteObject_00551DE0(cIGZOStream *stream, cIGZUnknown *object);   // 0x005d99a0

#pragma code_seg(".text$00551DE0")
bool cSC4TrafficAutomaton::Write(cIGZOStream &stream)
{
	stream.SetUint16(2);
	bool ok = cSC4Automaton::Write(stream);
	if (ok)
	{
		WriteObject_00551DE0(&stream, leader);
		stream.SetUint32(populateLayer);
		stream.SetUint8(cellLifespan);
		WriteObject_00551DE0(&stream, networkOccupant);
		stream.SetUint32(pathKey);
		stream.SetUint32(pathPointIndex);
		stream.SetUint32(route.size());
		for (std::deque<cISC4PathFinder::RouteData>::iterator it = route.begin(); it != route.end(); ++it)
		{
			stream.SetUint8(it->x);
			stream.SetUint8(it->z);
			stream.SetUint8(it->travelType);
		}
	}
	return ok;
}
#pragma code_seg()

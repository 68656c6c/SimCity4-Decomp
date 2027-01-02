#include "cIGZIStream.h"
#include "cSC4TrafficAutomaton.h"

void ReadObjectRef(cIGZIStream *stream, uint32_t riid, void *ppvObj, int param_4);   // 0x005D9730

#pragma code_seg(".text$00554D20")
bool cSC4TrafficAutomaton::Read(cIGZIStream &stream)
{
    uint16_t version;
    stream.GetUint16(version);
    if (version != 2)
        return false;
    bool ok = cSC4Automaton::Read(stream);
    if (ok)
    {
        ReadObjectRef(&stream, 0xa9b40f05, leader.AsPPVoid(), 0);
        uint32_t value;
        stream.GetUint32(value);
        populateLayer = value;
        stream.GetUint8(cellLifespan);
        ReadObjectRef(&stream, 0xa821ef94, networkOccupant.AsPPVoid(), 0);
        stream.GetUint32(pathKey);
        stream.GetUint32(value);
        pathPointIndex = value;
        uint32_t count = 0;
        route.clear();
        stream.GetUint32(count);
        for (uint32_t i = 0; i < count; i++)
        {
            cISC4PathFinder::RouteData step;
            stream.GetUint8(step.x);
            stream.GetUint8(step.z);
            stream.GetUint8(step.travelType);
            route.push_back(step);
        }
    }
    return ok;
}
#pragma code_seg()

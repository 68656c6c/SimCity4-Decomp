#include "cIGZOStream.h"
#include "cSC4AutomataManager.h"

cIGZOStream *FUN_005d9fd0(cIGZOStream *stream, bool value);
void FUN_005d99a0(cIGZOStream *stream, cISC4Automaton *automaton);

#pragma code_seg(".text$0050CB80")
bool cSC4AutomataManager::Write(cIGZOStream &stream)
{
    stream.SetUint16(6);
    stream.SetSint32(maxAutomata);
    FUN_005d9fd0(&stream, isActive);
    FUN_005d9fd0(&stream, field_0xa3d);
    stream.SetUint32(automataCount);
    for (std::list<cISC4Automaton *>::iterator it = automata.begin(); it != automata.end(); ++it)
        FUN_005d99a0(&stream, *it);
    stream.SetUint32(sourceBuildingCounts.size());
    std::hash_map<uint32_t, int32_t> &counts = sourceBuildingCounts;
    for (std::hash_map<uint32_t, int32_t>::const_iterator it = counts.begin(); it != counts.end(); ++it)
    {
        uint32_t group = (*it).first;
        int32_t count = (*it).second;
        stream.SetUint32(group);
        stream.SetUint32(count);
    }
    return true;
}

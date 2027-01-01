#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$0054D7F0")
bool cSC4TrafficAutomaton::QueryInterface(uint32_t riid, void **ppvObj)
{
    *ppvObj = 0;
    if (riid == 0x8b99ee7c) {
        *ppvObj = this;
        AddRef();
        return true;
    }
    return cSC4Automaton::QueryInterface(riid, ppvObj);
}
#pragma code_seg()

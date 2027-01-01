#include <deque>
#include "cSC4TrafficAutomaton.h"

#pragma code_seg(".text$00554640")
void cSC4TrafficAutomaton::ClearLookaheadDeque()
{
    for (std::deque<tLookaheadNode>::iterator it = lookahead.begin(); it != lookahead.end(); ++it)
        it->occupant = 0;
    lookahead.clear();
}
#pragma code_seg()

#include "cISC4Automaton.h"
#include "cSC4AutomataManager.h"

#pragma code_seg(".text$00505370")
cISC4Automaton *cSC4AutomataManager::CreateAutomaton(uint32_t group, const cS3DVector3 &position, uint32_t flags, const cGZPersistResourceKey &modelKey, cIGZMessageTarget2 *callback, uint8_t priority, const cS3DVector3 *direction)
{
    cISC4Automaton *automaton = CreateAutomatonInternal(group, flags, modelKey, 0, priority);
    if (automaton) {
        automaton->AddCallback(callback);
        automaton->SetPosition(position);
        if (direction) automaton->SetOrientation(*direction);
        AddAutomaton(automaton);
        automaton->Release();
    }
    return automaton;
}
#pragma code_seg()

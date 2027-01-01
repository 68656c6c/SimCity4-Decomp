#include "cSC4Automaton.h"
#pragma code_seg(".text$00510240")
bool cSC4Automaton::PlayAnim(uint32_t instanceOffset)
{
    cGZPersistResourceKey key(animationKey);
    if (animationKey.instance != 0 && !models.empty())
    {
        key.instance += instanceOffset;
        ReplaceModelInstance(models[0], key);
    }
    return true;
}
#pragma code_seg()

#include "cSC4Automaton.h"

bool FUN_005fd5b0(cISCPropertyHolder *properties, uint32_t id, cGZPersistResourceKey &key);
#pragma code_seg(".text$0050EB20")
bool cSC4Automaton::LoadAuxiliaryModel(AuxiliaryModelSpecifier which, cIS3DModelInstanceAnimated **model)
{
    cGZPersistResourceKey key;
    uint32_t id;
    switch (which)
    {
        case kAuxiliaryModel1:
        id = 0x9c80417;
        break;
        case kAuxiliaryModel2:
        id = 0xc9e69af6;
        break;
        case kAuxiliaryModel3:
        id = 0xec214180;
        break;
        default:
        break;
        id = which;
    }
    bool result = false;
    if (FUN_005fd5b0(AsPropertyHolder(), id, key))
    {
        cIS3DModelInstanceAnimated *newModel = AddModelInstance(key);
        *model = newModel;
        if (newModel)
        {
            newModel->AddRef();
            result = true;
        }
    }
    return result;
}
#pragma code_seg()

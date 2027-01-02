// flags: o1
#include "cGZWinMgrBase.h"

#pragma code_seg(".text$009DC087")
bool cGZWinMgrBase::IsWindowValid(cIGZWin *win)
{
    if (win)
        return validSet.find(win) != validSet.end();
    return false;
}
#pragma code_seg()

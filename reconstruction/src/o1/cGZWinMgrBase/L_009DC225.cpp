// flags: o1
#include "gzcom.h"
#include "cWinListW.h"

class cIGZWin;

class cGZWinMgrBase
{
public:
    uint8_t pad0[0x184];
    cWinListW list;
    uint8_t flag;

    bool AddWindowToValidList(cIGZWin *win);
};

#pragma code_seg(".text$009DC225")
bool cGZWinMgrBase::AddWindowToValidList(cIGZWin *win)
{
    if (win && flag)
    {
        list.PushBack(win);
        return true;
    }
    return false;
}
#pragma code_seg()

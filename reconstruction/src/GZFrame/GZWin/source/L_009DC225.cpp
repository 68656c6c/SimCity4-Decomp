// flags: o1
#include "gzcom.h"
#include "cWinListW.h"
#include "cGZWinMgrBase.h"

class cIGZWin;

#pragma code_seg(".text$009DC225")
bool cGZWinMgrBase::AppendToPlotStrategy(cIGZWin *win)
{
    if (win && plotting)
    {
        plotList.PushBack(win);
        return true;
    }
    return false;
}
#pragma code_seg()

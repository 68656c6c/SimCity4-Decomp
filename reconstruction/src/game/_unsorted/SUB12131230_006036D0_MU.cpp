#include "cIGZWin.h"
struct cSLWinLocationSaver_006036D0 {
    virtual int QueryInterface();
    virtual int AddRef();
    virtual int Release();
    virtual bool Init();
    virtual bool Shutdown();
    virtual bool SaveWindowLocation_006036D0(cIGZWin* win, bool b);
    virtual bool SaveWindowLocation_006036D0(unsigned long id, long x, long y, bool b);
    virtual bool GetWindowRestoreLocation(cIGZWin* win, long& x, long& y, bool b);
    virtual bool GetWindowRestoreLocation(unsigned long id, long& x, long& y, bool b);
};
#pragma code_seg(".text$006036D0")
bool cSLWinLocationSaver_006036D0::GetWindowRestoreLocation(cIGZWin* win, long& x, long& y, bool b)
{
    if (win)
        return GetWindowRestoreLocation(win->GetID(), x, y, b);
    return false;
}
#pragma code_seg()

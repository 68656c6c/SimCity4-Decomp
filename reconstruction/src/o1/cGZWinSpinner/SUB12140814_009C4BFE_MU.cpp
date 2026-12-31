// flags: o1
// cGZWinSpinner: setup, with the image and the font of the window control manager where none is set.
#include "cGZWinSpinner.h"
#include "cIGZWinCtrlMgr.h"

#pragma code_seg(".text$009C4BFE")
bool cGZWinSpinner::Init()
{
    if (spinnerType < 0 || spinnerType > 2)
    {
        return false;
    }
    cIGZWinCtrlMgr *ctrlMgr = RZGetWinCtrlMgr();
    if (!buttonImage)
    {
        if (ctrlMgr)
        {
            static_cast<cIGZWinSpinner *>(this)->SetImage(ctrlMgr->SystemBMP(0x68963ED6), 0);
        }
    }
    if (ctrlMgr && !font && spinnerType != 0)
    {
        cIGZFont *newFont = ctrlMgr->SystemFont(fontStyle);
        if (!newFont)
        {
            newFont = ctrlMgr->SystemFont(0x68963C4C);
        }
        SetFont(newFont);
    }
    if (GetW() < 1)
    {
        SetW(1);
    }
    if (GetH() < 1)
    {
        SetH(1);
    }
    set_caption_from_value();
    return cGZWin::Init();
}
#pragma code_seg()

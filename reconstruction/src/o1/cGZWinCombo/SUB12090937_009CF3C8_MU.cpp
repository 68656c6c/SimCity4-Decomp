// flags: o1
// The combo box; class and members in cGZWinCombo.h.
#include <list>
#include "gzcom.h"
#include "cGZWinCombo.h"
#include "cGZWinListBox.h"
#include "cIGZWinMgr.h"

#pragma code_seg(".text$009CF3C8")
bool cGZWinCombo::do_drop_down()
{
    cGZWinListBox *lb = 0;
    cGZWinListBox **keep = &lb;
    (void)keep;
    if (!locked)
    {
        lb = new cGZWinListBox(true);
    }
    if (!(lb))
    {
        return false;
    }
    lb->AddRef();
    frameX = imgLeft + frameW * 2;
    locked = true;
    InvalidateSelfAndParents();
    int32_t width = areaAbsolute.right - areaAbsolute.left;
    if (flags & 1)
    {
        if (dirty)
        {
            textWidth = 0;
            for (std::list<cRZString>::iterator it = strings.begin(); it != strings.end(); ++it)
            {
                const cRZString *s = &*it;
                int32_t w = font->GetStringWidth(s->data(), s->size());
                if (textWidth < w)
                {
                    textWidth = w;
                }
            }
            dirty = false;
        }
        if (width < textWidth + 8)
        {
            width = textWidth + 8;
        }
        int32_t limit;
        if (GetMainWindow())
        {
            limit = GetMainWindow()->GetW() - 0x10;
        }
        else
        {
            limit = 0x400;
        }
        if (width > limit)
        {
            width = limit;
        }
    }
    cIGZWinListBox *li = lb;
    li->AsIGZWin()->SetID(0x53430D99);
    cIGZWin *lw = li->AsIGZWin();
    int32_t top = areaAbsolute.bottom;
    int32_t left = areaAbsolute.left;
    lw->SetArea(left, top, width + left, GetH() + top);
    li->AsIGZWin()->SetFillColor(GetFillColor());
    li->SetObj10(font);
    if (fontColors[0] != 0xDEADBEEF)
    {
        li->SetColorIdx(0, fontColors[0]);
    }
    if (fontColors[1] != 0xDEADBEEF)
    {
        li->SetColorIdx(1, fontColors[1]);
    }
    if (fontColors[2] != 0xDEADBEEF)
    {
        li->SetColorIdx(2, fontColors[2]);
    }
    li->SetFlag35(true);
    li->SetColors2(outlineColor, outlineColor);
    li->SetColorC(highlightColor);
    li->SetAlpha(highlightAlpha);
    li->SetBytes54(0, 0);
    li->SetBytes56(textGutterX, textGutterY);
    li->AsIGZWin()->SetFlag(0x10000, false);
    for (std::list<cRZString>::iterator it = strings.begin(); it != strings.end(); ++it)
    {
        li->Slot07(&*it, -2, 0);
    }
    li->AsIGZWin()->SetFlag(0x10000, true);
    li->SelectItem(selection, false);
    cIGZWinMgr *mgr = GetWindowManager();
    int32_t chosen = mgr->DoModalWin(li->AsIGZWin());
    SetSelection(chosen, true);
    lb->Shutdown();
    lb->Release();
    frameX = frameW + imgLeft;
    locked = false;
    InvalidateSelfAndParents();
    return true;
}
#pragma code_seg()

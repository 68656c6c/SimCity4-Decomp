#include "cSC4View3DWin.h"

#pragma code_seg(".text$007F5CF0")
void cSC4View3DWin::SetCursorText(uint32_t id, uint32_t priority, const cIGZString *title, const cIGZString *body, int32_t icon)
{
    if ((title && title->Strlen()) || (body && body->Strlen()))
    {
        std::list<CursorText>::iterator it;
        for (it = cursorTexts.begin(); it != cursorTexts.end(); ++it)
        {
            if ((*it).id == id)
                break;
        }
        if (it == cursorTexts.end())
        {
            for (it = cursorTexts.begin(); it != cursorTexts.end() && (*it).priority > priority; ++it)
            {
            }
            CursorText text;
            text.id = id;
            text.priority = priority;
            if (title)
                text.title = *title;
            if (body)
                text.body = *body;
            text.icon = icon;
            cursorTexts.insert(it, text);
        }
        else
        {
            if (title)
                (*it).title = *title;
            else
                (*it).title.Erase(0, -1);
            if (body)
                (*it).body = *body;
            else
                (*it).title.Erase(0, -1);
            (*it).icon = icon;
        }
    }
    else
    {
        ClearCursorText(id);
        CursorTextChanged();
        return;
    }
    CursorTextChanged();
}

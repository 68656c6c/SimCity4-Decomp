// flags: o1
// A window that draws its outline; class and members in cGZWinOutline.h.
#include "gzcom.h"
#include "cGZWinOutline.h"
#include "cIGZDrawContext.h"

#pragma code_seg(".text$009CB57C")
bool cGZWinOutline::GZPaint()
{
    cRZRect r = rect24;
    if (r.right - r.left == 0 || r.bottom - r.top == 0)
    {
        return true;
    }
    if (outlineFlags & 0x10)
    {
        if ((outlineFlags & 0x20) && pointCount >= 3 && scanlinesBuilt)
        {
            int32_t y = 0;
            if (r.bottom - r.top > 0)
            {
                do
                {
                    member6C->SetColor(GetFillColorRGB());
                    std::list<uint32_t>::iterator it = scanlines[y].begin();
                    std::list<uint32_t>::iterator last = scanlines[y].end();
                    while (it != last)
                    {
                        int32_t x1 = *it++;
                        if (it == last)
                        {
                            break;
                        }
                        int32_t x2 = *it++;
                        if (x1 != x2)
                        {
                            member6C->Line(x1 + r.left, r.top + y, x2 + r.left, r.top + y);
                        }
                    }
                    y++;
                }
                while (y < r.bottom - r.top);
            }
        }
        if (outlineFlags & 7)
        {
            for (int32_t i = 0; i < pointCount; i++)
            {
                cRZPoint *p = &points[i];
                cRZPoint cur = *p;
                cRZPoint *q = (i == pointCount - 1) ? points : p + 1;
                cRZPoint next = *q;
                bool flag = (next.y > cur.y) || (next.y == cur.y && next.x < cur.x);
                uint32_t light, dark;
                if (outlineFlags & 2)
                {
                    light = darkOutlineColor;
                    dark = lightOutlineColor;
                }
                else if (outlineFlags & 4)
                {
                    light = lightOutlineColor;
                    dark = darkOutlineColor;
                }
                else
                {
                    light = dark = darkOutlineColor;
                }
                member6C->SetColor(flag ? light : dark);
                member6C->Line(cur.x + r.left, cur.y + r.top, next.x + r.left, next.y + r.top);
            }
        }
    }
    else
    {
        if (outlineFlags & 0x20)
        {
            member6C->SetColor(GetFillColorRGB());
            member6C->Fill(r);
        }
        uint32_t light, dark;
        if (outlineFlags & 2)
        {
            light = darkOutlineColor;
            dark = lightOutlineColor;
        }
        else if (outlineFlags & 4)
        {
            light = lightOutlineColor;
            dark = darkOutlineColor;
        }
        else
        {
            light = dark = darkOutlineColor;
        }
        r.right--;
        r.bottom--;
        member6C->SetColor(light);
        member6C->Line(r.left, r.top, r.right, r.top);
        member6C->Line(r.left, r.top, r.left, r.bottom);
        if (dark != light)
        {
            member6C->SetColor(dark);
        }
        member6C->Line(r.right, r.top, r.right, r.bottom);
        member6C->Line(r.left, r.bottom, r.right, r.bottom);
    }
    return true;
}
#pragma code_seg()

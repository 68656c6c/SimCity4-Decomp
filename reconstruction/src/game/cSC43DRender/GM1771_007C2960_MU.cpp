#include "cIGZGBufferRegionExtension.h"
extern cIGZGBufferRegionExtension *DAT_00b4e1f0;
extern uint32_t DAT_00b4e1e4;   // color region
extern uint32_t DAT_00b4e1e8;   // depth region
struct R7C_007C2960 { char pad_u1[0x64]; unsigned char full; char pad_0x65[3]; int w, h; char pad_0x70[0x258 - 0x70]; int ox, oy; char FUN_007c2960_007C2960(int x, int y, int w, int h); };
#pragma code_seg(".text$007C2960")
char R7C_007C2960::FUN_007c2960_007C2960(int x, int y, int w, int h)
{
    char ok = 0;
    int dx = x;
    int dy = y;
    if (oy != 0 || ox != 0)
    {
        x -= ox;
        y -= oy;
        if (x < 0)
        {
            x = 0;
            dx += ox;
            w -= ox;
            if (w <= 0)
            {
                return 1;
            }
        }
        else
        {
            if (x + w > this->w)
            {
                w = this->w - x;
                if (w <= 0)
                {
                    return 1;
                }
            }
        }
        if (y < 0)
        {
            dy += oy;
            y = 0;
            h -= oy;
            if (h <= 0)
            {
                return 1;
            }
        }
        else
        {
            if (y + h > this->h)
            {
                h = this->h - y;
                if (h <= 0)
                {
                    return 1;
                }
            }
        }
    }
    if (w > 0 && h > 0 && DAT_00b4e1f0 && DAT_00b4e1e4 && DAT_00b4e1e8)
    {
        if (!full && (w != this->w || h != this->h))
            ok = 0;
        else
        {
            DAT_00b4e1f0->ReadBufferRegion(DAT_00b4e1e4, x, y, w, h, dx, dy);
            DAT_00b4e1f0->ReadBufferRegion(DAT_00b4e1e8, x, y, w, h, dx, dy);
            ok = 1;
        }
    }
    return ok;
}
#pragma code_seg()

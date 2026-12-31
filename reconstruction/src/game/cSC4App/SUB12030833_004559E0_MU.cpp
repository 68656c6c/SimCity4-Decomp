#include <string.h>
#include <string>
#include <list>
#include "cRZString.h"
typedef unsigned int uint32_t;

typedef unsigned int uint32_t;
#define FLD(t, o) (*(t *)((char *)this + (o)))
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Win4559_004559E0 { V16 V16 V16 V4 V4 V4 V1 V1 V1 virtual unsigned GetID(); };
struct Msg4559_004559E0 { int type; unsigned id; unsigned sub; };
struct Disp4559_004559E0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Post(int, Win4559_004559E0 *, int); };
struct App4559_004559E0 { V16 V16 V4 V1 V1 V1 virtual char *GetBuf(); };
extern App4559_004559E0 *DAT_00b43c94_004559E0;
Disp4559_004559E0 *FUN_00913c46_004559E0();
bool __cdecl FUN_00455060_004559E0(cRZString *);
struct H4559_004559E0 { bool DoMessage(Win4559_004559E0 *w, Msg4559_004559E0 *m); };
#pragma intrinsic(strcpy)
#pragma code_seg(".text$004559E0")
bool H4559_004559E0::DoMessage(Win4559_004559E0 *w, Msg4559_004559E0 *m)
{
    if (w->GetID() == 0x27df05be && m->type == 3 && m->id == 0x287259f6)
    {
        Disp4559_004559E0 *d = FUN_00913c46_004559E0();
        switch (m->sub)
        {
        case 0x20:
            d->Post(0xf, w, 0x20);
            break;
        case 0x30:
            {
                cRZString str;
                if (FUN_00455060_004559E0(&str))
                {
                    char *dst = DAT_00b43c94_004559E0->GetBuf();
                    if (str.size() > 0x1ff)
                        str.resize(0x1ff);
                    strcpy(dst, str.c_str());
                }
            }
            break;
        }
        return true;
    }
    return false;
}

#include "gzcom.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
void* RZAlloc_004D0EE0_004D0EE0(unsigned);
void RZStrFree882_004D0EE0_004D0EE0(void*);
struct StrBase_004D0EE0_004D0EE0 {
  char* b; char* e; char* c;
  __forceinline StrBase_004D0EE0_004D0EE0() { b = 0; e = 0; c = 0; b = (char*)RZAlloc_004D0EE0_004D0EE0(8); e = b; c = b + 8; *b = 0; }
  ~StrBase_004D0EE0_004D0EE0() { if (b) RZStrFree882_004D0EE0_004D0EE0(b); }
};
struct cSLString_004D0EE0_004D0EE0 { char d[0x20]; cSLString_004D0EE0_004D0EE0(unsigned, unsigned, int); ~cSLString_004D0EE0_004D0EE0(); };
struct cRZString : StrBase_004D0EE0_004D0EE0 { int x; cRZString() { x = 0; } virtual ~cRZString() {} void Assign(const cSLString_004D0EE0_004D0EE0&); };
struct Occ_004D0EE0_004D0EE0 { V16 V16 V1 virtual int GetKind(); V4 V4 V1 V1 V1 virtual int GetReason(); };
struct OccMgr_004D0EE0_004D0EE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual Occ_004D0EE0_004D0EE0* Get(int); };
struct TextWin_004D0EE0_004D0EE0 : cIGZUnknown { virtual void vfn_0x0c(); virtual void SetCaption(const cRZString&); };
struct Win { V16 V16 V4 V1 virtual bool GetChildAs(int, unsigned, void**); };
bool SetWindowVisible_004D0EE0_004D0EE0(Win*, int, bool, int);
extern OccMgr_004D0EE0_004D0EE0* g_occMgr_004D0EE0_004D0EE0;
#pragma code_seg(".text$004D0EE0")
bool SetOrGetWhyOccupantAbandoned_004D0EE0_004D0EE0(Win* w, int id, bool set, int occ)
{
    if (set)
    {
        cRZString s;
        Occ_004D0EE0_004D0EE0* o = g_occMgr_004D0EE0_004D0EE0->Get(occ);
        if (o && o->GetKind() == 4)
        {
            switch (o->GetReason())
            {
                case 1:
                s.Assign(cSLString_004D0EE0_004D0EE0(0xea5524eb, 0xcc06a5de, 1));
                break;
                case 2:
                s.Assign(cSLString_004D0EE0_004D0EE0(0xea5524eb, 0xcc06a5df, 1));
                break;
                case 3:
                s.Assign(cSLString_004D0EE0_004D0EE0(0xea5524eb, 0xcc06a5e0, 1));
                break;
                case 4:
                s.Assign(cSLString_004D0EE0_004D0EE0(0xea5524eb, 0xcc06a5e1, 1));
                break;
                case 6:
                s.Assign(cSLString_004D0EE0_004D0EE0(0xea5524eb, 0xcc06a5e2, 1));
                break;
            }
        }
        SetWindowVisible_004D0EE0_004D0EE0(w, id, s.b != s.e, 0);
        if (w)
        {
            TextWin_004D0EE0_004D0EE0* t;
            if (w->GetChildAs(id, 0x212cdc1f, (void**)&t))
            {
                t->SetCaption(s);
                t->Release();
            }
        }
        return true;
    }
    else
    {
        return false;
    }
}
#pragma code_seg()

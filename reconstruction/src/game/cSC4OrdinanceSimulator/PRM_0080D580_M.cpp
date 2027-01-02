#include "SC4MessageIDs.h"
struct Ord_80d {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual unsigned F6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual bool F17(); virtual bool F18();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c();
    virtual void F24(bool); virtual void F25(int); };
struct Msg_80d { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void SetType(unsigned);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void F12(void*);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void F16(unsigned);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void F21(int);
    virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void F33(void*); Msg_80d* Ctor(); };
struct MS_80d { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Post(Msg_80d*, int); };
struct OS_80d {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void F13(unsigned, bool);
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual Ord_80d* F20(unsigned); bool SetOrdinanceAvailable(unsigned, bool); };
extern MS_80d* g_80d_b43ccc;
void* __cdecl New_80d(unsigned);
#pragma code_seg(".text$0080D580")
bool OS_80d::SetOrdinanceAvailable(unsigned id, bool avail)
{
    Ord_80d* o = F20(id);
    if (o)
    {
        if (o->F17() != avail)
        {
            if (!avail && o->F18())
            {
                F13(id, false);
            }
            o->F24(avail);
            MS_80d* ms = g_80d_b43ccc;
            void* p = New_80d(0x2c);
            Msg_80d* m = p ? ((Msg_80d*)p)->Ctor() : 0;
            m->AddRef();
            m->SetType(kSC4MessageOrdinanceAvailable);
            m->F12(this);
            m->F33(this);
            m->F16(o->F6());
            m->F21(o->F17());
            ms->Post(m, 0);
            m->Release();
            if (avail && o->F18())
            {
                o->F25(0);
                F13(id, true);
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

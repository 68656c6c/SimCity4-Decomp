//@@block 005180E0
struct G228_St_005180E0_005180E0 {
 virtual void vfn_0x0();
 virtual void vfn_0x4();
 virtual void vfn_0x8();
 virtual void vfn_0xc();
 virtual void vfn_0x10();
 virtual void vfn_0x14();
 virtual void vfn_0x18();
 virtual void R16(unsigned short*);
 virtual void vfn_0x20();
 virtual void R32(unsigned*);
 virtual void vfn_0x28();
 virtual void vfn_0x2c();
 virtual void RF(float*);
 virtual void vfn_0x34();
 virtual void vfn_0x38();
 virtual void RS(void*);
 virtual void vfn_0x40();
 virtual void vfn_0x44();
 virtual bool End();
};
#include <list>
#include "cRZAutoRefCount.h"
struct G228_Rc_005180E0_005180E0 { virtual void vfn_0x0(); virtual unsigned long AddRef(); virtual unsigned long Release(); };
void __cdecl G228_RdI_005180E0_005180E0(G228_St_005180E0_005180E0*, unsigned id, void* out, int z);
void __cdecl G228_Rd2_005180E0_005180E0(G228_St_005180E0_005180E0*, void*);
struct G228_005180E0_005180E0 {
 char pad_0xad[8]; cRZAutoRefCount<G228_Rc_005180E0_005180E0> rc; char pad_0xad1[4]; char a10[0x14]; char a24[0x14]; unsigned u38, u3c; std::list<unsigned> l; unsigned cnt; char pad_0xad2[4]; float f4c, f50;
 bool Read(G228_St_005180E0_005180E0* s);
};
#pragma code_seg(".text$005180E0")
bool G228_005180E0_005180E0::Read(G228_St_005180E0_005180E0* s)
{
    unsigned short ver;
    s->R16(&ver);
    G228_RdI_005180E0_005180E0(s, 0x26bb767e, rc.AsPPVoid(), 0);
    s->RS(a24);
    G228_Rd2_005180E0_005180E0(s, a10);
    s->RF(&f4c);
    s->RF(&f50);
    s->R32(&u38);
    s->R32(&u3c);
    s->R32(&cnt);
    for (unsigned i = 0; i < cnt; i++)
    {
        unsigned v = 0;
        G228_RdI_005180E0_005180E0(s, 0xa9b40f05, &v, 0);
        l.push_back(v);
    }
    return !s->End();
}
#pragma code_seg()

#include "SC4MessageIDs.h"
struct S_00764B70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Un(void *o, unsigned id); };
extern S_00764B70 *DAT_00b43ccc;
S_00764B70 *__cdecl FUN_00602600();
struct T_00764B70 {
    char p[0xc]; char sub[0x190]; char reg;
    void Base_00764990();
    void F();
};
#pragma code_seg(".text$00764B70")
void T_00764B70::F()
{
    if (reg) {
        S_00764B70 *s = DAT_00b43ccc;
        S_00764B70 *p = FUN_00602600();
        if (reg) {
            reg = 0;
            s->Un(sub, 0x8dac3e8);
            s->Un(sub, 0x8dac3e7);
            s->Un(sub, kSC4MessageAnimationTick);
            p->Un(sub, 0xffffffff);
        }
    }
    Base_00764990();
}
#pragma code_seg()


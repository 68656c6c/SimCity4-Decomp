#include <vector>
struct W383k_00483A20 {
    virtual void vaaaaaa(); virtual void vaaaaab(); virtual void vaaaaba(); virtual void vaaaabb();
    virtual void vaaabaa(); virtual void vaaabab(); virtual void vaaabba(); virtual void vaaabbb();
    virtual void vaabaaa(); virtual void vaabaab(); virtual void vaababa(); virtual void vaababb();
    virtual void vaabbaa(); virtual void vaabbab(); virtual void vaabbba(); virtual void vaabbbb();
    virtual void vabaaaa(); virtual void vabaaab(); virtual void vabaaba(); virtual void vabaabb();
    virtual void vababaa(); virtual void vababab(); virtual void vababba(); virtual void vababbb();
    virtual void vabbaaa(); virtual void vabbaab(); virtual void vabbaba(); virtual void vabbabb();
    virtual void vabbbaa(); virtual void vabbbab(); virtual void vabbbba(); virtual void vabbbbb();
    virtual void vbaaaaa(); virtual void vbaaaab(); virtual void vbaaaba(); virtual void vbaaabb();
    virtual void vbaabaa(); virtual void vbaabab(); virtual void vbaabba(); virtual void vbaabbb();
    virtual void vbabaaa(); virtual void vbabaab(); virtual void vbababa(); virtual void vbababb();
    virtual void vbabbaa(); virtual void vbabbab(); virtual void vbabbba(); virtual void vbabbbb();
    virtual void vbbaaaa(); virtual void vbbaaab(); virtual void vbbaaba(); virtual void vbbaabb();
    virtual void vbbabaa(); virtual void vbbabab(); virtual void vbbabba(); virtual void vbbabbb();
    virtual void vbbbaaa(); virtual void vbbbaab(); virtual void vbbbaba(); virtual void vbbbabb();
    virtual void vbbbbaa(); virtual void vbbbbab(); virtual void vbbbbba(); virtual void vbbbbbb();
    virtual void vcaaaa(); virtual void vcaaab(); virtual void vcaaba(); virtual void vcaabb();
    virtual void vcabaa(); virtual void vcabab(); virtual void vcabba(); virtual void vcabbb();
    virtual void vcbaaa(); virtual void vcbaab(); virtual void vcbaba(); virtual void vcbabb();
    virtual void vcbbaa(); virtual void vcbbab(); virtual void vcbbba(); virtual void vcbbbb();
    virtual void vfn_0x140(); virtual void vfn_0x144(); virtual void vfn_0x148(); virtual void vfn_0x14c();
    virtual void vfn_0x150();
    virtual void Sel_00483A20(int a, int b);
    char pad_0x4[0x14c - 4]; int f14c; char pad_0x150[0x19c - 0x150]; int state; std::vector<unsigned long> vec;
    bool Chk_004832e0_00483A20(std::vector<unsigned long> *v, int z, int a, int b);
    void F(int a, int b);
};
#pragma code_seg(".text$00483A20")
void W383k_00483A20::F(int a, int b)
{
if (state != 3) { vec.clear(); if (Chk_004832e0_00483A20(&vec, 0, a, b) && !vec.empty()) { state = 3; Sel_00483A20(f14c, 1); } }
}
#pragma code_seg()

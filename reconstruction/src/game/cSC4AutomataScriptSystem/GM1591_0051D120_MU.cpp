unsigned long __cdecl FUN_009f038b_0051D120(const char *s, char **e, int base);
#include <string>
struct S383d_0051D120 : std::string {
    int x;
    const char *Cs_009d7e63();
    __forceinline S383d_0051D120() : x(0) {}
    virtual ~S383d_0051D120() {}
};
struct V383d_0051D120 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int G3();
    virtual void qaaaaa(); virtual void qaaaab(); virtual void qaaaba(); virtual void qaaabb();
    virtual void qaabaa(); virtual void qaabab(); virtual void qaabba(); virtual void qaabbb();
    virtual void qabaaa(); virtual void qabaab(); virtual void qababa(); virtual void qababb();
    virtual void qabbaa(); virtual void qabbab(); virtual void qabbba(); virtual void qabbbb();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60();
    virtual bool G25(unsigned *o);
    virtual void raaaaa(); virtual void raaaab(); virtual void raaaba(); virtual void raaabb();
    virtual void raabaa(); virtual void raabab(); virtual void raabba(); virtual void raabbb();
    virtual void rabaaa(); virtual void rabaab(); virtual void rababa(); virtual void rababb();
    virtual void rabbaa(); virtual void rabbab(); virtual void rabbba(); virtual void rabbbb();
    virtual void rbaaa(); virtual void rbaab(); virtual void rbaba(); virtual void rbabb();
    virtual void rbbaa(); virtual void rbbab(); virtual void rbbba(); virtual void rbbbb();
    virtual void vfn_0xc8(); virtual void vfn_0xcc(); virtual void vfn_0xd0(); virtual void vfn_0xd4();
    virtual void vfn_0xd8();
    virtual void G55(S383d_0051D120 *s);
};
#pragma code_seg(".text$0051D120")
unsigned FUN_0051d120_0051D120(V383d_0051D120 *v)
{
    {
        if (v->G3() == 0x800e)
        {
            S383d_0051D120 s;
            v->G55(&s);
            return FUN_009f038b_0051D120(s.Cs_009d7e63(), 0, 16);
        }
    }
    unsigned r;
    return v->G25(&r) ? r : 0u;
}
#pragma code_seg()














//@@block 0051D120
#define D1_0051D120(n) virtual void n();
#define D2_0051D120(n) D1_0051D120(n##a) D1_0051D120(n##b)
#define D4_0051D120(n) D2_0051D120(n##a) D2_0051D120(n##b)
#define D8_0051D120(n) D4_0051D120(n##a) D4_0051D120(n##b)
#define D16_0051D120(n) D8_0051D120(n##a) D8_0051D120(n##b)
#define D32(n) D16_0051D120(n##a) D16_0051D120(n##b)
unsigned long __cdecl FUN_009f038b_0051D120(const char *s, char **e, int base);
#include <string>
struct S383d_0051D120 : std::string {
    int x;
    const char *Cs_009d7e63();
    __forceinline S383d_0051D120() : x(0) {}
    virtual ~S383d_0051D120() {}
};
struct V383d_0051D120 {
    D2_0051D120(pa) D1_0051D120(pb) virtual int G3();
    D16_0051D120(qa) D4_0051D120(qb) D1_0051D120(qc) virtual bool G25(unsigned *o);
    D16_0051D120(ra) D8_0051D120(rb) D4_0051D120(rc) D1_0051D120(rd) virtual void G55(S383d_0051D120 *s);
};
#pragma code_seg(".text$0051D120")
unsigned FUN_0051d120_0051D120(V383d_0051D120 *v)
{
    {
        V383d_0051D120 * c_52 = v;
        V383d_0051D120 * c_3 = c_52;
        if (c_3->G3() == 0x800e)
        {
            S383d_0051D120 s;
            c_3->G55(&s);
            return FUN_009f038b_0051D120(s.Cs_009d7e63(), 0, 16);
        }
    }
    unsigned r;
    return v->G25(&r) ? r : 0u;
}
#pragma code_seg()














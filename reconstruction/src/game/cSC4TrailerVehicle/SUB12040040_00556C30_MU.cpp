#include <vector>
struct S {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void r16(unsigned short*); virtual void vfn_0x20(); virtual void r32(unsigned*); };
struct Rel_00556C30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
char FUN_005d9730_00556C30(S*, unsigned, void*, int);
void FUN_005da550_00556C30(S*, void*);
struct Veh_00556C30 { bool Read(S* s); };
struct Trl_00556C30 : Veh_00556C30 { char unknown_0x00[0x2b0 - sizeof(Veh_00556C30)]; std::vector<unsigned long> v2b0; std::vector<unsigned long> v2bc; char m2c8[0xc]; Rel_00556C30* m2d4; unsigned m2d8; bool Read_00556C30(S* s); };
#pragma code_seg(".text$00556C30")
bool Trl_00556C30::Read_00556C30(S* s)
{
    unsigned short ver;
    s->r16(&ver);
    if (2 != ver)
    {
        return false;
    }
    bool ok = Veh_00556C30::Read(s);
    if (ok)
    {
        unsigned n;
        unsigned i;
        s->r32(&n);
        for (i = 0; i < n; i++)
        {
            unsigned long v = 0;
            FUN_005d9730_00556C30(s, 0x896e714a, &v, 0);
            if (v)
            {
                v2bc.push_back(v);
            }
        }
        s->r32(&n);
        for (i = 0; i < n; i++)
        {
            unsigned long v;
            s->r32((unsigned*)&v);
            if (v)
            {
                v2b0.push_back(v);
            }
        }
        FUN_005da550_00556C30(s, m2c8);
        Rel_00556C30** pp = &m2d4;
        if (*pp)
        {
            Rel_00556C30* p = *pp;
            *pp = 0;
            p->Release();
        }
        FUN_005d9730_00556C30(s, 0xa821ef94, pp, 0);
        s->r32(&m2d8);
    }
    return ok;
}
#pragma code_seg()

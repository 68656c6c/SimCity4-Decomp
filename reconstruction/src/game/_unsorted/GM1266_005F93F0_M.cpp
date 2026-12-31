

struct G1266K_005F93F0 { unsigned type, group, inst; };
struct G1266S_005F93F0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual int Create(unsigned, unsigned, void *);  };
struct G1266T_005F93F0 { virtual void d0(); virtual void d1(); virtual void d2(); virtual bool V0c(G1266K_005F93F0 *, int, int, int, int);  };
G1266S_005F93F0 *__cdecl G1266G_005F93F0();
struct G1266H_005F93F0 { G1266T_005F93F0 *p; ~G1266H_005F93F0(); };
#pragma code_seg(".text$005F93F0")
bool __cdecl G1266M_005F93F0(unsigned a, int b, int c, int d, int e)
{
    G1266H_005F93F0 h;
    h.p = 0;
    G1266S_005F93F0 *s = G1266G_005F93F0();
    if (s) s->Create(0x5a356e15, 0xfa3562fa, &h.p);
    if (h.p)
    {
        G1266K_005F93F0 k;
        k.inst = a;
        k.type = 0;
        k.group = 0x96a006b0;
        return h.p->V0c(&k, b, c, d, e);
    }
    return false;
}
#pragma code_seg()








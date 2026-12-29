// d26 draft batch: game-date helpers 0x417600-0x417AD0
typedef unsigned int uint32_t;
struct d26Sx_004177C0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual int Create(uint32_t clsid, uint32_t iid, void *out); };
d26Sx_004177C0 *__cdecl d26GetSrv_8793EC();   // 0x8793EC
struct d26Hld_004177C0 { void *p; d26Hld_004177C0 *Ctor_4177C0(); };

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$004177C0")
d26Hld_004177C0 *d26Hld_004177C0::Ctor_4177C0()
{
    p = 0;
    d26Sx_004177C0 *s = d26GetSrv_8793EC();
    if (s != 0)
        s->Create(0xa417445e, 0x5a4, this);
    return this;
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

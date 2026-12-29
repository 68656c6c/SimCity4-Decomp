//@@block 0049C9B0
struct Rec_0049C9B0 { virtual void a0_0049C9B0(); virtual void a1_0049C9B0(); virtual void Release(); virtual void b0_0049C9B0(); virtual void b1_0049C9B0(); virtual void b2_0049C9B0(); virtual void b3_0049C9B0(); virtual void c0_0049C9B0(); virtual void c1_0049C9B0(); virtual int Q(unsigned k); };
struct Svc_0049C9B0 { virtual void s0_0049C9B0(); virtual void s1(); virtual void s2(); virtual bool Get(void *id, unsigned k, Rec_0049C9B0 **out, int x, int y); };
struct Gx_0049C9B0 { void FUN_005f4620(int v); void FUN_005f42e0(int *p); };
extern Svc_0049C9B0 *DAT_00b43ca8_0049C9B0;
extern Gx_0049C9B0 DAT_00b21740_0049C9B0;
extern int DAT_00b21734, DAT_00b09530, DAT_00b09534_0049C9B0;
void __cdecl FUN_005fd450_0049C9B0(Rec_0049C9B0 *p, unsigned k, int *out);
void __cdecl FUN_005fd4f0_0049C9B0(Rec_0049C9B0 *p, unsigned k, float *out);
#pragma code_seg(".text$0049C9B0")
void ReadTuningParameters_0049C9B0()
{
    unsigned id[3];
    Rec_0049C9B0 *p;
    float f;
    id[0] = 0x6534284a; id[1] = 0x7a4a8458; id[2] = 0xca5a576f;
    if (DAT_00b43ca8_0049C9B0->Get(id, 0x25216283, &p, 0, 0)) {
        FUN_005fd450_0049C9B0(p, 0x6a5a6700, &DAT_00b09530);
        int r = p->Q(0x6a5a6701);
        if (r) {
            DAT_00b21740_0049C9B0.FUN_005f4620(r);
            DAT_00b21740_0049C9B0.FUN_005f42e0(&DAT_00b21734);
        }
        FUN_005fd4f0_0049C9B0(p, 0x6a5a6702, &f);
        DAT_00b09534_0049C9B0 = (int)(1.0e+06f * f);
        p->Release();
    }
}
#pragma code_seg()







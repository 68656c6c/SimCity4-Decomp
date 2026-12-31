struct Fn388q_004C4930 { float Eval_005f4250(float x); };
struct Qq388q_004C4930 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned char Get(int a, int b); };
struct Sv388q_004C4930 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void b();
    virtual Qq388q_004C4930 *Q(); };
extern Sv388q_004C4930 *DAT_00b43da8_004C4930;
struct Ob388q_004C4930 {
    virtual void aaaaa(); virtual void aaaab(); virtual void aaaba(); virtual void aaabb();
    virtual void aabaa(); virtual void aabab(); virtual void aabba(); virtual void aabbb();
    virtual void abaaa(); virtual void abaab(); virtual void ababa(); virtual void ababb();
    virtual void abbaa(); virtual void abbab(); virtual void abbba(); virtual void abbbb();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void Range(int k, int *lo, int *hi);
    char unknown_0x04[0x80];
    Fn388q_004C4930 *fn;
};
#pragma code_seg(".text$004C4930")
int __cdecl F388q_004C4930_004C4930(Ob388q_004C4930 *o, int a, int b, int *out)
{
    int lo, hi;
    o->Range(5, &lo, &hi);
    if (o->fn)
    {
        unsigned char v = DAT_00b43da8_004C4930->Q()->Get(a, b);
        float f1 = o->fn->Eval_005f4250((float)v);
        float f2 = o->fn->Eval_005f4250((float)(v + 1));
        if (lo > f1)
        {
            *out = (int)(-f1);
            return f1 > f2 ? 2 : 0;
        }
        else if (hi <= f1)
        {
            *out = (int)(f1 * 0.5f);
            return f1 > f2 ? 0 : 2;
        }
    }
    return 1;
}
#pragma code_seg()

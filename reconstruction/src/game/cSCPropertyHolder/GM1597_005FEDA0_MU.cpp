//@@block 005FEDA0
struct PH_5FE_005FEDA0 { virtual void a0_005FEDA0() = 0; virtual void a1_005FEDA0() = 0; virtual void a2() = 0; virtual void a3_005FEDA0() = 0; virtual void a4_005FEDA0() = 0; virtual void a5_005FEDA0() = 0; virtual void a6_005FEDA0() = 0; virtual void a7_005FEDA0() = 0; virtual void a8() = 0; virtual int Get(int id) = 0; };
struct Par_5FE_005FEDA0 { virtual void a0_005FEDA0() = 0; virtual void a1_005FEDA0() = 0; virtual void a2() = 0; virtual void a3_005FEDA0() = 0; virtual void a4_005FEDA0() = 0; virtual void a5_005FEDA0() = 0; virtual void a6_005FEDA0() = 0; virtual PH_5FE_005FEDA0 *Holder() = 0; };
struct K1330_5FEDA0_005FEDA0 { unsigned k; int z; };
unsigned *__cdecl LB1330_5FE940_005FEDA0(unsigned *first, unsigned *last, K1330_5FEDA0_005FEDA0 *v, unsigned a, int c);
struct H1330_5FEDA0_005FEDA0 {
    char pad_0xad[8];
    unsigned *b, *e;
    char pad_0xad2[8];
    Par_5FE_005FEDA0 *par;
    int Get(unsigned a);
};
#pragma code_seg(".text$005FEDA0")
int H1330_5FEDA0_005FEDA0::Get(unsigned a)
{
    K1330_5FEDA0_005FEDA0 kk;
    unsigned *e2 = e;
    kk.z = 0;
    kk.k = a;
    unsigned *it = LB1330_5FE940_005FEDA0(b, e2, &kk, (unsigned)(*(unsigned * volatile*)&a), 0);
    int r;
    if (it != e2 && *it == a) r = (int)it[1]; else r = 0;
    if (r == 0) {
        Par_5FE_005FEDA0 *p = par;
        if (p != 0) return p->Holder()->Get(a);
        return r;
    }
    return r;
}
#pragma code_seg()


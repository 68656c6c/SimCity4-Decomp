typedef unsigned int uint;
struct Rect_005F12D0 { int x0, y0, x1, y1; void OffsetX(int d) { x0 += d; x1 += d; } };
struct ITex_005F12D0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void f18(int a); virtual void f1c(int a);
    virtual void vfn_0x20();
    virtual int f24(); virtual int f28(); virtual void vfn_0x2c(); virtual Rect_005F12D0 *f30();
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual int f44();
        virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
        virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
        virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
        virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84();
        virtual char *f88(); virtual int f8c(); };
struct IFac_005F12D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void f10(void *a, ITex_005F12D0 **o, int n); };
struct IGZ_005F12D0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void fc(uint a, uint b, IFac_005F12D0 **o); };
IGZ_005F12D0 * __stdcall FUN_0090ddf1_005F12D0();
char __cdecl Setup_006046d0_005F12D0(ITex_005F12D0 *t, void *g, void *s, int a, int b, int c, int d);
struct Buf_005F12D0 { int v; ITex_005F12D0 *tex; char pad[0x28]; void Ctor_602b70(uint g, uint t, int i, int n, int f); void Dtor_602be0(); char Load_6027c0(); };
extern int DAT_00aa4f58_005F12D0[];
extern void *DAT_00b43ca4_005F12D0;
struct Pyl_005F12D0 { char BuildMySimTexture(); 
    char unknown_0x00[0x70]; int field_0x70; char unknown_0x74[0xd4]; int field_0x148; char unknown_0x14c[0x5c]; int field_0x1a8;
    int field_0x1ac;
};
#pragma code_seg(".text$005F12D0")
char Pyl_005F12D0::BuildMySimTexture()
{
    int dp = 0;
    Buf_005F12D0 b1;
    b1.Ctor_602b70(0x856ddbac, 0xab7e5421, DAT_00aa4f58_005F12D0[field_0x70], 9, 1);
    if (b1.tex == 0)
    {
        b1.Dtor_602be0();
        return 0;
    }
    ITex_005F12D0 *tex;
    tex = b1.tex;
    tex->AddRef();
    ITex_005F12D0 *other = 0;
    if (field_0x1a8 != 0)
    {
        Buf_005F12D0 b2;
        b2.Ctor_602b70(0x856ddbac, 0x46a006b0, field_0x1a8, 9, 0);
        b2.Load_6027c0();
        ITex_005F12D0 *nt = b2.tex;
        if (nt != other)
        {
            ITex_005F12D0 *old = other;
            if (0 != nt)
            {
                nt->AddRef();
            }
            other = nt;
            if (old != 0)
            {
                old->Release();
            }
        }
        b2.Dtor_602be0();
    }
    else
    {
        IFac_005F12D0 *x = 0;
        IGZ_005F12D0 *g = FUN_0090ddf1_005F12D0();
        if (0 != x)
        {
            IFac_005F12D0 *t = x;
            x = 0;
            t->Release();
        }
        g->fc(0xa2ffb5d3, 0x2ffbb60, &x);
        IFac_005F12D0 *f = x;
        if (f == 0)
        {
            if (other != 0)
            {
                other->Release();
            }
            b1.Dtor_602be0();
            tex->Release();
            return 0;
        }
        if (other != 0)
        {
            ITex_005F12D0 *t = other;
            other = 0;
            t->Release();
        }
        f->f10(&field_0x1ac, &other, 8);
        if (x != 0)
        {
            x->Release();
        }
    }

    tex->f30();
    if (other != 0)
    {
        Rect_005F12D0 r = *other->f30();
        uint w0 = other->f24();
        uint d = (0x34 - w0) >> 1;
        r.OffsetX(d);
        r.y0 += (int)d / 2;
        int cnt = 0x34;
        do
        {
            tex->f18(0x8040);
            other->f18(0x8040);
            dp = tex->f8c();
            char *dst0 = tex->f88();
            int sp = other->f8c();
            char *src = other->f88();
            int h = other->f28();
            int w = other->f24();
            int bpp = tex->f44();
            other->f44();
            dst0 = dst0 + r.y0 * dp + (cnt + r.x0) * bpp;
            for (; h > 0; h--)
            {
                uint *dr = (uint *)dst0;
                uint *sr = (uint *)src;
                for (int j = 0; j < w; j++)
                {
                    uint s = sr[j];
                    if ((dr[j] & 0xc0000000) == 0 && (s & 0xffffff) != 0xff00ff)
                    {
                        dr[j] = s;
                    }
                }
                dst0 += dp;
                src += sp;
            }
            tex->f1c(0x8040);
            other->f1c(0x8040);
            r.OffsetX(0x34);
            cnt += 0x34;
        }
        while (cnt < 0xd0);
    }
    char r = Setup_006046d0_005F12D0(tex, DAT_00b43ca4_005F12D0, &field_0x148, 1, 0, 0, 0);
    if (other != 0)
    {
        other->Release();
    }
    b1.Dtor_602be0();
    tex->Release();
    return r;
}
#pragma code_seg()

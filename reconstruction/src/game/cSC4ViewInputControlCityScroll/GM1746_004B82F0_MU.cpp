//@@block 004B82F0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned long uint;
struct Rc_004B82F0 {
    void Offset(int dx, int dy) { l += dx; r += dx; t += dy; b += dy; } int l, t, r, b; };
struct IImg_004B82F0 { V1 virtual void AddRef(); V4 V4 V1 V1 virtual Rc_004B82F0* area(); V4 V4 V1 V1 virtual void s23(int); V4 V1 V1 virtual int color(int, int, int); };
struct IWin_004B82F0 {
    V1 V1 V1 virtual void* s3(); V16 V16 V16 V1 V1 V1 virtual void s55(int, int, int, int); V4 V4 V4 virtual void s68(int, int); virtual void s69();
};
struct IWinRef_004B82F0 { V1 V1 virtual void Release(); virtual IWin_004B82F0* s3(); };
struct IWCM_004B82F0 { V4 V4 V4 V1 V1 V1 virtual IWinRef_004B82F0* s15(uint, IImg_004B82F0*, int); };
struct IHolder6_004B82F0 { V4 V4 V4 V4 V4 V1 V1 V1 virtual void s23(IWin_004B82F0*); };
struct IHolder_004B82F0 { V4 V1 V1 virtual IHolder6_004B82F0* s6(); V4 V1 V1 V1 virtual char s14(IWin_004B82F0*); V4 V4 V1 V1 V1 virtual void s26(IWin_004B82F0*); };
struct IParent_004B82F0 { V1 V1 V1 virtual IHolder_004B82F0* s3(); };
struct Buf_004B82F0 {
    unsigned a;
    IImg_004B82F0* img;
    char pad_0xad[0x28];
    void FUN_00602b70(uint, uint, uint, int, int);
    char FUN_006027c0();
    void FUN_00602be0();
};
extern "C" IWCM_004B82F0* FUN_00913c72_004B82F0();
struct cScroll_004B82F0 {
    char pad_0x0[0x1c];
    IParent_004B82F0* m1c;
    char pad_0x20[8];
    int m28;
    unsigned m2c;
    char pad_0x30[0xc];
    IImg_004B82F0* m3c;
    void F(int x, int y);
};
#pragma code_seg(".text$004B82F0")
void cScroll_004B82F0::F(int x, int y)
{
    Buf_004B82F0 c_329;
    {
        Buf_004B82F0 c_178;
        {
            Rc_004B82F0 rc;
            {
                IWin_004B82F0 *win;
                {
                    IWinRef_004B82F0 *w;
                    {
                        Buf_004B82F0 c_97;
                        {
                            IWin_004B82F0 *c_12;
                            {
                                {
                                    m28 = x;
                                    m2c = y;
                                    if (m3c != 0 == 0)
                                    {
                                        Buf_004B82F0 buf;
                                        Buf_004B82F0 c_232 = c_97;
                                        c_329 = c_97;
                                        c_97 = buf;
                                        c_178 = buf;
                                        buf.FUN_00602b70(0x856ddbac, 0x46a006b0, 0x94ac89a, 1, 0);
                                        if (buf.FUN_006027c0())
                                        {
                                            {
                                                IImg_004B82F0* c_291 = buf.img;
                                                m3c = c_291;
                                            }
                                            if (0 != m3c)
                                            {
                                                m3c->AddRef();
                                                m3c->s23(m3c->color(0xff, 0, 0xff));
                                                {
                                                    rc = *m3c->area();
                                                    rc.Offset(-((rc.r - rc.l) / 2), -((rc.b - rc.t) / 2));
                                                    rc.Offset(m28, m2c);
                                                    {
                                                        w = FUN_00913c72_004B82F0()->s15(0x48e945b4, m3c, 1);
                                                        if (0 != w)
                                                        {
                                                            {
                                                                {
                                                                    IWin_004B82F0 * c_26;
                                                                    c_26 = win;
                                                                }
                                                                win = w->s3();
                                                                win->s55(rc.l, rc.t, rc.r, rc.b);
                                                                win->s68(2, 0);
                                                                IWin_004B82F0 * c_426 = win;
                                                                c_426->s68(4, 1);
                                                                {
                                                                    {
                                                                        c_12 = c_426;
                                                                    }
                                                                    c_12->s69();
                                                                    {
                                                                        IWin_004B82F0 * c_166 = c_12;
                                                                        if (!(m1c->s3()->s14(c_166)))
                                                                        {
                                                                            m1c->s3()->s6()->s23(c_166);
                                                                        }
                                                                        else
                                                                        {
                                                                            m1c->s3()->s26(c_166);
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            {
                                                                w->Release();
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        Buf_004B82F0 c_5 = buf;
                                        Buf_004B82F0 c_391;
                                        c_391 = buf;
                                        buf.FUN_00602be0();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()



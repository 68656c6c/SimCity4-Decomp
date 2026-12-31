template <class T> struct W_prmw_005DF640 { T v; W_prmw_005DF640() {} W_prmw_005DF640(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_005DF640 &operator=(T x) { v = x; return *this; } };
struct T785_005DF640 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void S3(int, int);
    virtual void S4(int, int, int, int);
};
struct Q785_005DF640 { virtual void QI(unsigned, T785_005DF640 **); };
struct X785_005DF640 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual unsigned S3();
    virtual void S4(Q785_005DF640 **, unsigned *);
};
struct Inner785_005DF640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void S6();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual X785_005DF640 *S19();
};
struct Buf785_005DF640 {
    int cap; void *heap; char inl[0x78];
    __forceinline Buf785_005DF640() { cap = -1; heap = 0; }
    Q785_005DF640 **Get(unsigned);
    __forceinline ~Buf785_005DF640() { if (cap != -1 && heap) operator delete(heap); } int _pad_prm[2]; };
struct Sv785_005DF640 { char unknown_0x00[0x14]; int m14; };
struct Mgr785_005DF640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual Sv785_005DF640 *S10();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void S29(Q785_005DF640 *);
    virtual void S30(Q785_005DF640 *);
    virtual void S31(Q785_005DF640 *, int);
};
struct RC2785_005DF640 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual char S3(void *); };
struct Sim785_005DF640 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void S18(RC2785_005DF640 **); };
extern Mgr785_005DF640 *DAT_00b43dd0_005DF640;
extern Sim785_005DF640 *DAT_00b43dc4_005DF640;
struct W785_005DF640 {
    W_prmw_005DF640<int> m0;
    Inner785_005DF640 s4;
    char pad_0x8[0x33 - 8];
    W_prmw_005DF640<unsigned char> m33;
    char pad_0x34[0x54 - 0x34];
    W_prmw_005DF640<unsigned> m54;
    void F(char flag);
};
#pragma code_seg(".text$005DF640")
void W785_005DF640::F(char flag)
{
    int off;
    RC2785_005DF640 **a_1329;
    int val;
    unsigned n;
    RC2785_005DF640 *rc;
    X785_005DF640 *x;
    s4.S6();
    {
        x = s4.S19();
        if (0 != x)
        {
            x->AddRef();
            n = x->S3();
            if (n != 0)
            {
                Buf785_005DF640 b;
                {
                    Q785_005DF640 **list = b.Get(n);
                    {
                        x->S4(list, &n);
                    }
                    Mgr785_005DF640 *m = DAT_00b43dd0_005DF640;
                    val = m->S10()->m14;
                    {
                        char f = (char)((m33 >> 1) & 1);
                        {
                            unsigned i = 0;
                            if (n > i)
                            {
                                do
                                {
                                    {
                                        Q785_005DF640 *o;
                                        o = list[i];
                                        {
                                            T785_005DF640 *q = 0;
                                            {
                                                o->QI(0xa9e2831d, (&q));
                                            }
                                            T785_005DF640 *t;
                                            t = q;
                                            if (t != 0)
                                            {
                                                q->AddRef();
                                                if (q)
                                                {
                                                    q->Release();
                                                }
                                                int a_40;
                                                a_40 = m54 + i * 0x10;
                                                t->S3(val, a_40);
                                                t->S4(1, 1, 0, 0);
                                                if (f)
                                                {
                                                    rc = 0;
                                                    {
                                                        a_1329 = (&rc);
                                                        DAT_00b43dc4_005DF640->S18(a_1329);
                                                    }
                                                    bool ok = !rc || rc->S3((char *)this + 4);
                                                    if (ok)
                                                    {
                                                        if (flag != 0)
                                                        {
                                                            m->S31(o, 2);
                                                        }
                                                        else
                                                        {
                                                            m->S30(o);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        m->S29(o);
                                                    }
                                                    if (rc != 0)
                                                    {
                                                        rc->Release();
                                                    }
                                                }
                                                t->Release();
                                            }
                                        }
                                    }
                                }
                                while (++i < n);
                            }
                        }
                    }
                }
            }
            x->Release();
        }
    }
}
#pragma code_seg()



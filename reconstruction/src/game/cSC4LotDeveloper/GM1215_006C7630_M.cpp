#include <list>
struct G363U { virtual void s0(); virtual void s1(); virtual void Release(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual unsigned Flags(); virtual void s13(); virtual void Get(float *o); virtual void s15(); virtual float Alt(); };
struct G363Ref { G363U *p; ~G363Ref() { if (p) p->Release(); } };
typedef std::list<G363Ref> G363List;
struct G363Svc {
    virtual void aaa0(); virtual void aaa1(); virtual void aab0(); virtual void aab1();
    virtual void aba0(); virtual void aba1(); virtual void abb0(); virtual void abb1();
    virtual void b0(); virtual int En(G363U *u, G363List *h, int fl); };
struct G363S {
	virtual void aaa0(); virtual void aaa1(); virtual void aab0(); virtual void aab1();
	virtual void aba0(); virtual void aba1(); virtual void abb0(); virtual void abb1();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void c0();
	virtual float Q(float *o, int x, int y);
	char pad_0x4[0x24 - 4];
	G363Svc *svc;
	float F(G363U *x);
};
#pragma code_seg(".text$006C7630")
float G363S::F(G363U *x)
{
    float vec[4];
    x->Get(vec);
    float mn = Q(vec, 1, 1);
    G363List lst;
    if (svc->En(x, &lst, 0xf))
    {
        for (G363List::iterator it = lst.begin(); it != lst.end(); ++it)
        {
            G363U *o = (*it).p;
            if (o->Flags() & 3)
            {
                float a = o->Alt();
                if (mn > a)
                {
                    mn = a;
                }
            }
        }
    }
    return mn;
}
#pragma code_seg()




#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Mdl_004A2A70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void rel(); };
struct Holder_004A2A70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void rel(); virtual void set(Mdl_004A2A70 *); };
struct Vals_004A2A70 { V64 V16 V16 V4 V4 V4 V1 V1 V1 virtual float *s111(); };
struct Prop_004A2A70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Vals_004A2A70 *s5(); };
struct Props_004A2A70 { virtual void s0(unsigned, Holder_004A2A70 **);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual Prop_004A2A70 *s9(unsigned); };
struct Bld_004A2A70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Props_004A2A70 *s6(); };
struct Occ_004A2A70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Bld_004A2A70 *s3(); virtual void s4(float *, float *);
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual unsigned s7(); };
struct Key { int a, b, c; };
struct HNode_004A2A70 { HNode_004A2A70 *next; unsigned key; Key val; };
extern HNode_004A2A70 **DAT_00b21764_004A2A70;
extern HNode_004A2A70 **DAT_00b21768_004A2A70;
struct RM_004A2A70 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char s3(Key *, unsigned, Mdl_004A2A70 **, int, int); };
struct PM_004A2A70 {
    char p[0x18]; RM_004A2A70 *m18;
    char F(Occ_004A2A70 *occ, unsigned arg2);
};
#pragma code_seg(".text$004A2A70")
char PM_004A2A70::F(Occ_004A2A70 *occ, unsigned arg2)
{
    Bld_004A2A70 *b = occ->s3();
    Props_004A2A70 *ps = b->s6();
    Holder_004A2A70 *p = 0;
    ps->s0(0xac2b5f7, &p);
    unsigned id = arg2;
    if (!id)
    {
        id = occ->s7();
    }
    HNode_004A2A70 *n = DAT_00b21764_004A2A70[id % (unsigned)(DAT_00b21768_004A2A70 - DAT_00b21764_004A2A70)];
    while (n && n->key != id)
    {
        n = n->next;
    }
    HNode_004A2A70 *f = n;
    if (f)
    {
        n = f;
        if (!p)
        {
            return 1;
        }
        Mdl_004A2A70 *m;
        if (m18->s3(&n->val, 0xa52160f5, &m, 0, 0))
        {
            p->set(m);
            Prop_004A2A70 *x = b->s6()->s9(0x27812810);
            {
                float v14[3];
                if (x)
                {
                    v14[0] = 0.0f;
                    v14[1] = 0.0f;
                    v14[2] = 0.0f;
                    float * a_28 = x->s5()->s111();
                    occ->s4(v14, a_28);
                }
                else
                {
                    float v20[3];
                    v20[0] = 0.0f;
                    v20[1] = 0.0f;
                    v20[2] = 0.0f;
                    v14[0] = 1.0f;
                    v14[1] = 1.0f;
                    v14[2] = 1.0f;
                    occ->s4(v20, v14);
                }
            }
            m->rel();
        }
    }
    if (p)
    {
        p->rel();
    }
    return 1;
}
#pragma code_seg()





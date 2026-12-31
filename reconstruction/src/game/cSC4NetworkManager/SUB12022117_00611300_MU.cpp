#ifndef VP_
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
struct Cell611_00611300 { int x, z; };
struct Q4_611_00611300 { float a, b, c, d; };
struct T2_611_00611300 { float a, b, c; };
struct Tool611_00611300 {
    V1 V1 V1 virtual void s3(); virtual void s4(); V1 V1 V1 virtual void s8(int, int, int, int, int);
    V64 V1 virtual float s74(float);
};
struct Node611_00611300 {
    virtual bool QI(unsigned iid, void **out); virtual void AddRef(); virtual void Release();
};
struct Flt611_00611300 {
    virtual void s0_00611300(); virtual void AddRef(); virtual void Release();
    Flt611_00611300 *FUN_0061f530(unsigned mask);
};
struct NI611_00611300 {
    virtual void s0_00611300(); virtual void s1(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void s10(unsigned); virtual void s11(unsigned);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void s14(int, int); virtual void vfn_0x3c(); virtual void s16(int);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void s20(int); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual int s23(int);
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual void s30(int);
        virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
        virtual void vfn_0x8c();
        virtual void s36(Q4_611_00611300 *);
};
struct NNM611_00611300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool s32(Node611_00611300 **out, int x, int z, Flt611_00611300 *f); };
extern NNM611_00611300 *DAT_00b43d0c_00611300;
struct O3_611_00611300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void s8(T2_611_00611300 *); };
struct O2_611_00611300 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual O3_611_00611300 *s3(); };
struct Occ611_00611300 { V16 V16 V16 virtual O2_611_00611300 *s48(); };
struct OM611_00611300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual Occ611_00611300 *s6(int, int, int); };
extern OM611_00611300 *DAT_00b43d08_00611300;
extern unsigned DAT_00aa79e4_00611300[];
struct NM611_00611300 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Tool611_00611300 *s5_00611300(int type, int);
    char CreateConnectionNode(Node611_00611300 **out, int type, Cell611_00611300 *c, int a4, int a5, int a6, int a7);
};
#pragma code_seg(".text$00611300")
char NM611_00611300::CreateConnectionNode(Node611_00611300 **out, int type, Cell611_00611300 *c, int a4, int a5, int a6, int a7)
{
    Tool611_00611300 *t = s5_00611300(type, 0);
    t->s3();
    t->s8(c->x, c->z, 0x100, 0, type);
    t->s4();
    Node611_00611300 *node = 0;
    void *mem = operator new(0x10);
    Flt611_00611300 *f = mem ? ((Flt611_00611300 *)mem)->FUN_0061f530(DAT_00aa79e4_00611300[type]) : 0;
    if (f) f->AddRef();
    NNM611_00611300 *nm = DAT_00b43d0c_00611300;
    char r = 0;
    if (node) { Node611_00611300 *tmp = node; node = 0; tmp->Release(); }
    if (nm->s32(&node, c->x, c->z, f)) {
        NI611_00611300 *ni = 0;
        if (node->QI(0xa821ef94, (void **)&ni)) {
            Occ611_00611300 *o = DAT_00b43d08_00611300->s6(c->x, c->z, 0);
            if (o) {
                O2_611_00611300 *o2 = o->s48();
                if (o2) {
                    T2_611_00611300 tmp;
                    o2->s3()->s8(&tmp);
                    float tb = tmp.b;
                    float h = s5_00611300(type, 0)->s74(tb);
                    Q4_611_00611300 q;
                    q.a = h; q.b = h; q.c = h; q.d = h;
                    ni->s36(&q);
                }
            }
            if (a6) {
                ni->s16(a6);
                NI611_00611300 *n2 = ni;
                n2->s30(n2->s23(a7));
            }
            ni->s10(0x200000);
            ni->s10(0x8000000);
            ni->s11(0x2000000);
            ni->s11(0x4000000);
            ni->s20(0);
            ni->s14(a4, a5);
            *out = node;
            node->AddRef();
            r = 1;
        }
        if (ni) ni->Release();
    }
    if (f) f->Release();
    if (node) node->Release();
    return r;
}
#pragma code_seg()

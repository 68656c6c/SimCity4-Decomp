#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct N70 { char pad_u1[0x58]; int a; unsigned c5c; };
struct M2_70 { N70* head; N70* Find(int*); };
struct N70a { char pad_u2[0x14]; M2_70 m; };
struct It70 { N70a* n; };
struct M70 { N70a* head; void Find(It70*, unsigned*); };
struct Y70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int Shift(); };
struct X70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual Y70* S13(); };
struct G70 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual X70* S32(unsigned); };
struct Q70 { V16 V16 V16 V4 V4 V1 virtual char S57(); };
extern G70* g_b43d68;
struct C70 { char pad_u3[0x1c]; Q70* q; char pad_0x20[0x17c - 0x20]; M70 m; int* Get(int x, int z, unsigned key); };
#pragma code_seg(".text$00705FA0")
int* C70::Get(int x, int z, unsigned key)
{
    if (q->S57()) {
        int pt[2];
        It70* it = (It70*)pt;
        m.Find(it, &key);
        N70a* nn = it->n;
        if (nn != m.head) {
            M2_70* m2 = &nn->m;
            int sh = g_b43d68->S32(key)->S13()->Shift();
            pt[0] = x >> sh;
            pt[1] = z >> sh;
            N70* r = m2->Find(pt);
            if (r != m2->head && r->c5c > 0) return &r->a;
        }
    }
    return 0;
}
#pragma code_seg()









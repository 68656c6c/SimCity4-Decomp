#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct HN50_0050D870 { HN50_0050D870* next; unsigned char key; char pad_u1[3]; int val; };
struct T50_0050D870;
struct It50_0050D870 { HN50_0050D870* n; T50_0050D870* t; HN50_0050D870* Bump(); };
struct HT50_0050D870 { int a, b, c, d; int cnt; void Begin(It50_0050D870*); };
struct M50_0050D870 { char pad_u2[0x70]; HT50_0050D870 h; };
struct K50_0050D870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Stop(void*, int); };
struct C50_0050D870 {
    V16 V16 V16 V4 V4 V1 virtual char* S57_0050D870(int); V4 V4 V1 virtual M50_0050D870* S67_0050D870();
    char pad_0x4[0x18c - 4]; K50_0050D870 k;
    void F();
};
#pragma code_seg(".text$0050D870")
void C50_0050D870::F()
{
    HN50_0050D870 *c_3;
    char* c = S57_0050D870(0x10);
    It50_0050D870 it0;
    {
        char* cf = 0;
        if (c)
        {
            cf = c;
        }
        M50_0050D870* m = S67_0050D870();
        if (!(!m))
        {
            HT50_0050D870* h = &m->h;
            if (h->cnt != 0)
            {
                {
                    h->Begin((&it0));
                }
                HN50_0050D870* n = it0.n;
                It50_0050D870 it;
                it = it0;
                while (n)
                {
                    void* a_49 = &n->val;
                    if (!cf || !cf[0x205 + n->key])
                    {

                        k.Stop(a_49, 1);
                    }
                    n = n->next;
                    if (!n)
                    {
                        n = it.Bump();
                    }
                    it.n = n;
                }
            }
        }
    }
}
#pragma code_seg()




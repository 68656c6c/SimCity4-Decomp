struct Item4BF0 { unsigned key; float a; float b; short c; };
struct Less4BF0 {};
struct IVec4BF0 { Item4BF0* b; Item4BF0* e; Item4BF0* c; void push_back(const Item4BF0&); };
struct VV4BF0 { IVec4BF0* b; IVec4BF0* e; IVec4BF0* c; void resize(unsigned, const IVec4BF0&); unsigned size() const { return e - b; } };
struct R4BF0 { void* vt; VV4BF0 v; };
Item4BF0* FUN_004ae460(Item4BF0*, Item4BF0*, const Item4BF0&, const Less4BF0&);
extern int DAT_00b217e8;
struct Obj4BF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual R4BF0* Get(int);
    int* GetAutosPerSecond(int, int, int, unsigned char, unsigned char); };
#pragma code_seg(".text$004B4BF0")
int* Obj4BF0::GetAutosPerSecond(int p1, int p2, int p3, unsigned char p4, unsigned char p5)
{
    R4BF0* r = Get(p1);
    if (r)
    {
        unsigned idx = p2 - 1;
        if (idx >= 12)
        {
            idx = 0;
        }
        VV4BF0& vv = r->v;
        if (vv.size() <= idx)
        {
            IVec4BF0 t;
            t.b = 0;
            t.e = 0;
            t.c = 0;
            vv.resize(idx + 1, t);
        }
        {
            IVec4BF0* s = &vv.b[idx];
            Item4BF0* e = s->e;
            {
                Item4BF0 k;
                k.key = (((unsigned)p3 << 16) | p4) << 8 | p5;
                k.a = 0.0f;
                k.b = 0.0f;
                k.c = 0;
                Less4BF0 cmp;
                {
                    Item4BF0* it = FUN_004ae460(s->b, e, k, cmp);
                    if (it == e)
                    {
                        s->push_back(k);
                        it = FUN_004ae460(s->b, s->e, k, cmp);
                    }
                    return (int*)&it->b;
                }
            }
        }
    }
    return &DAT_00b217e8;
}
#pragma code_seg()





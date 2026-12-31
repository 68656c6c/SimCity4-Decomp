template <class T> struct W_prmw { T v; W_prmw() {} W_prmw(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw &operator=(T x) { v = x; return *this; } };
struct Pt8 { virtual void vfn_0x00(); virtual void AddRef();
    virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void GetXZ(int*, int*); };
struct G8 { virtual void vfn_0x00(); virtual void Lock(); virtual void Unlock(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual Pt8* s6(int, int, int); };
extern G8* g8_b43d08;
struct Item8 { char pad_u1[0xc]; bool dirty; W_prmw<char> p1; short x; short z; char pad_0x12[0x20 - 0x12]; Pt8* obj; };
struct LN8 { LN8* next; LN8* prev; Item8* val; };
struct C8 { char pad_u2[0x44]; LN8* hdr; Item8* F(Pt8* src); };
struct __declspec(align(8)) XZ8 { int x; int z; };
#pragma code_seg(".text$006E9400")
Item8* C8::F(Pt8* src)
{
    Item8* it = 0;
    XZ8 a;
    src->GetXZ(&a.x, &a.z);
    {
        LN8* n = hdr->next;
        if (n != hdr)
        {
            for (;;)
            {
                it = n->val;
                if (it->dirty)
                {
                    G8* g = g8_b43d08;
                    g->Lock();
                    Pt8* o = g->s6(it->x, it->z, 1);
                    it->obj = o;
                    if (o)
                    {
                        o->AddRef();
                    }
                    g->Unlock();
                    it->dirty = 0;
                }
                XZ8 b;
                it->obj->GetXZ(&b.x, &b.z);
                if (b.x == a.x && b.z == a.z)
                {
                    break;
                }
                n = n->next;
                if (n == hdr)
                {
                    return 0;
                }
            }
        }
    }
    return it;
}
#pragma code_seg()

void RZSTLFree(void *block);
extern void* const vt_a80810_005D9050[];
struct Str2_005D9050 { char* b; char* e; char* c; void Ctor(const Str2_005D9050* src, unsigned pos, unsigned n, const struct Alloc2_005D9050& a); };
struct Key2_005D9050 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int Compare(const Key2_005D9050* o, int f); Str2_005D9050 s; int f10; unsigned f14; };
struct Alloc2_005D9050;
struct Pair2_005D9050 { const void* vt; Str2_005D9050 s; int f10; unsigned f14; int val;
  __forceinline Pair2_005D9050(Key2_005D9050* k);
  __forceinline ~Pair2_005D9050() { vt = vt_a80810_005D9050; if (s.b != 0) RZSTLFree(s.b); } };
struct Node2_005D9050 { char h[0x10]; Key2_005D9050 key; int val; };
struct It2_005D9050 { Node2_005D9050* n; It2_005D9050() {} It2_005D9050(Node2_005D9050* x) : n(x) {} It2_005D9050(const It2_005D9050& o) : n(o.n) {} };
struct Alloc2_005D9050 { Alloc2_005D9050() {} };
__forceinline bool Less2_005D9050(Key2_005D9050* a, Key2_005D9050* b)
{
	int c = a->Compare(b, 1);
	if (c < 0) return true;
	if (c > 0) return false;
	return a->f14 < b->f14;
}
struct Tree2_005D9050 { Node2_005D9050* head; Node2_005D9050* LowerBound_005D9050(Key2_005D9050* k); It2_005D9050 Insert(It2_005D9050 h, Pair2_005D9050* p); int* Get(Key2_005D9050* k); };
__forceinline Pair2_005D9050::Pair2_005D9050(Key2_005D9050* k)
{
    s.Ctor(k ? &k->s : 0, 0, (unsigned)-1, Alloc2_005D9050());
    f14 = k->f14;
    vt = vt_a80810_005D9050;
    f10 = 0;
    val = 0;
}
#pragma code_seg(".text$005D9050")
int* Tree2_005D9050::Get(Key2_005D9050* k)
{
    Node2_005D9050* n = LowerBound_005D9050(k);
    Node2_005D9050* e = head;
    if (n == e || Less2_005D9050(k, &n->key))
    {
        Pair2_005D9050 p(k);
        { It2_005D9050 r = Insert(It2_005D9050(n), &p); n = r.n; }
    }
    return &n->val;
}
#pragma code_seg()

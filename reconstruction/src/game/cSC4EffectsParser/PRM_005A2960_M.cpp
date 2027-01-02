struct Tag_5a2 { Tag_5a2() {} };
inline void* operator new(unsigned int, void* p) { return p; }
void RZSTLFree(void *block);
struct Rec_5a2 {
    char* b; char* e; char* c; int m0c; unsigned int flags; char unknown_0x14[0x50]; short m64; short pad66; int m68;
    Rec_5a2();
    Rec_5a2(const Rec_5a2&);
    __forceinline ~Rec_5a2() { if (b) RZSTLFree(b); }
};
struct Vec_5a2 {
    Rec_5a2* b; Rec_5a2* e; Rec_5a2* c;
    void insov(Rec_5a2*, const Rec_5a2&, const Tag_5a2&, unsigned int, bool);
    __forceinline void push_back(const Rec_5a2& x) {
        if (e != c) { new (e) Rec_5a2(x); ++e; }
        else insov(e, x, Tag_5a2(), 1, true);
    }
};
struct P2_5a2 { virtual int Get(); };
struct M90_5a2 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual int Make(int, P2_5a2*); };
struct Parser_5a2 {
    char unknown_0x00[0x90]; M90_5a2* m90; char pad_0x94[0x44c - 0x94]; Vec_5a2 descs; char pad_0x458[0x4a0 - 0x458]; short m4a0;
    void Parse(int, Rec_5a2*);
    void AddAnonDescription(int a, P2_5a2* p, bool f);
};
#pragma code_seg(".text$005A2960")
void Parser_5a2::AddAnonDescription(int a, P2_5a2* p, bool f)
{
    if (m90 != 0)
    {
        Rec_5a2 r;
        if (r.b != r.e)
        {
            char* c_61 = r.b;
            *r.b = 0;
            r.e = c_61;
        }
        r.m68 = m90->Make(0, p);
        r.m0c = p->Get();
        r.m64 = m4a0;
        if (f)
        {
            r.flags |= 1;
        }
        else
        {
            r.flags &= ~1u;
        }
        Parse(a, &r);
        Vec_5a2 c_188 = descs;
        descs.push_back(r);
    }
}
#pragma code_seg()

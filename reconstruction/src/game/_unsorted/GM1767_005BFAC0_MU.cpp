struct Xf876_005BFAC0 { bool a, b; char pad[2]; float m[9]; float t[3]; float s; };
struct Fnd876_005BFAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void Apply(Xf876_005BFAC0*); };
struct Key876_005BFAC0 { int a; void* p; char rest[0x80]; Key876_005BFAC0() : a(-1), p(0) {} ~Key876_005BFAC0() { if (a != -1 && p) operator delete(p); } Fnd876_005BFAC0** Init5be8a0(int id); };
struct Src876_005BFAC0 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual int GetId(); virtual void Lookup(Fnd876_005BFAC0** k, int* id); };
template <class T> struct AR876_005BFAC0 { T *p; AR876_005BFAC0(T *x) : p(x) { if (p) p->AddRef(); } ~AR876_005BFAC0() { if (p) p->Release(); } T *operator->() { return p; } operator T*() { return p; } };
struct Msg876_005BFAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual Src876_005BFAC0* GetSrc(); };
struct Ctl876_005BFAC0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetXf_005BFAC0(Xf876_005BFAC0*);
        virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
        virtual void Notify(int code, Fnd876_005BFAC0** p, int z);
    int pad[9]; unsigned f28;
    bool F(Msg876_005BFAC0* m);
};
template <class T> inline T *W_addr_005BFAC0(T &r) { return &r; }
#pragma code_seg(".text$005BFAC0")
bool Ctl876_005BFAC0::F(Msg876_005BFAC0* m)
{
    Fnd876_005BFAC0* found = 0;
    AR876_005BFAC0<Src876_005BFAC0> s(m->GetSrc());
    if (!s)
        return false;
    int id = s->GetId();
    if (id)
    {
        Key876_005BFAC0 k;
        Fnd876_005BFAC0** pr = k.Init5be8a0(id);
        s->Lookup(pr, &id);
        found = *pr;
    }
    if (found == 0)
        return false;
    f28 &= ~1u;
    Xf876_005BFAC0 xf;
    xf.m[0] = 1.0f;
    xf.m[3] = 0;
    xf.m[6] = 0;
    xf.m[1] = 0;
    xf.m[4] = 1.0f;
    xf.m[7] = 0;
    xf.m[2] = 0;
    xf.m[5] = 0;
    xf.m[8] = 1.0f;
    xf.s = 1.0f;
    xf.t[0] = 0;
    xf.t[1] = 0;
    xf.t[2] = 0;
    xf.b = 0;
    xf.a = 0;
    found->Apply(&xf);
    SetXf_005BFAC0(&xf);
    Notify(7, &found, 1);
    return true;
}
#pragma code_seg()

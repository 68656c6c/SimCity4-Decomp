struct NStr { void reserve(int); void append(char *, char *, char *); };
struct N {
    virtual void a0(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void __cdecl Sprintf(const char *, ...);
    NStr s;
    N *ctor();
    void Assign(void *);
};
struct RZS { void *vt; char *p; };
struct SLS { void *vt; char *b; char *e; int x[5]; void init(unsigned, unsigned, int); };
extern char DAT_00a80810[];
void RZSTLFree(void *block);
struct MySim {
    char pad_u1[0x30]; RZS name30; char pad_0x38[0x108 - 0x38];
    unsigned short w108; char pad_0x10a[0x170 - 0x10a];
    N *p170;
    void *GetPersonalName();
};
#pragma code_seg(".text$0042D000")
void *MySim::GetPersonalName()
{
    if (w108 <= 1)
    {
        return &name30;
    }
    if (p170 == 0)
    {
        void *m = operator new(0x14);
        N *n;
        if (m)
        {
            n = ((N *)m)->ctor();
        }
        else
        {
            n = 0;
        }
        N *old = p170;
        if (n != old)
        {
            if (n)
            {
                n->AddRef();
            }
            p170 = n;
            if (old)
            {
                old->Release();
            }
        }
        if (w108 <= 10)
        {
            SLS s;
            s.init(0xea231e96, w108 + 0x6a56248e, 1);
            if (s.e - s.b != 0)
            {
                char tmp;
                p170->Assign(&name30);
                p170->s.reserve(0x20);
                p170->s.append(s.b, s.e, &tmp);
                N *r = p170;
                s.vt = DAT_00a80810;
                if (s.b)
                {
                    RZSTLFree(s.b);
                }
                return r;
            }
            s.vt = DAT_00a80810;
            if (s.b)
            {
                RZSTLFree(s.b);
            }
        }
        p170->Sprintf("%s %d", name30.p, (unsigned)w108);
        return p170;
    }
    return p170;
}
#pragma code_seg()

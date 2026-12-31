typedef unsigned short ushort;
struct IStream {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool GetU16(ushort*); virtual void vfn_0x20(); virtual bool GetU32(unsigned*);
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual bool IsErr(); };
struct Ent {
    virtual void v0(); virtual void AddRef();
    int m4; int m8; int mC; int m10; char m14;
    void* operator new(unsigned n) { return ::operator new(n); }
    Ent() { m4 = 0; m8 = 0; m10 = 0; m14 = 0; }
};
bool FUN_005d9730(IStream*, unsigned, void*, int);
struct HMap { int x; void*& Get(const ushort&); };
struct Mgr { void* vt; HMap m4; char pad_u1[0x48]; HMap m50; bool Read(IStream* s); };
#pragma code_seg(".text$0060DAC0")
bool Mgr::Read(IStream* s)
{
    ushort ver;
    s->GetU16(&ver);
    if (ver != 2)
        return false;
    unsigned n;
    s->GetU32(&n);
    for (unsigned i = 0; i < n; i++) {
        Ent* e = new Ent;
        e->AddRef();
        ushort key;
        s->GetU16(&key);
        FUN_005d9730(s, 0xa821ef94, &e->m4, 0);
        s->GetU32((unsigned*)&e->mC);
        m4.Get(key) = e;
    }
    s->GetU32(&n);
    for (unsigned j = 0; j < n; j++) {
        ushort key;
        s->GetU16(&key);
        void* v;
        FUN_005d9730(s, 0x9820792, &v, 0);
        m50.Get(key) = v;
    }
    return s->IsErr() == 0;
}
#pragma code_seg()




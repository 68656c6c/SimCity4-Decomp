struct X20_00494A30 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void Set(int); };
struct Occ20_00494A30 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual int GetType();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual X20_00494A30* GetX();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual bool Check(int);
};
struct DOp20_00494A30 {
    Occ20_00494A30* p; char type;
    DOp20_00494A30(Occ20_00494A30* o, char t) { p = 0; if (o) { o->AddRef(); p = o; } type = t; }
    DOp20_00494A30() : p(0) {}
};
struct Q20_00494A30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Add(Occ20_00494A30*); };
struct F20_00494A30 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Filter(int); };
struct DV20_00494A30 { void push_back(const DOp20_00494A30&); };
struct MM20_00494A30 {
    char unknown_0x00[0x20]; int m20, m24; char pad_0x28[0x58 - 0x28]; Q20_00494A30* m58; F20_00494A30* m5c; char pad_0x60[0xe4 - 0x60];
    DV20_00494A30 ops; char pad_0xe5[0xf0 - 0xe5]; int m_f0;
    bool RemoveModels_00494A30(Occ20_00494A30*, int);
    bool AddModels_00494A30(Occ20_00494A30*, int, int, int, int);
    void DoOccupantChanged(Occ20_00494A30* o, bool added, int x);
};
#pragma code_seg(".text$00494A30")
void MM20_00494A30::DoOccupantChanged(Occ20_00494A30* o, bool added, int x)
{
    if (!m5c->Filter(x))
    {
        return;
    }
    if (m_f0)
    {
        DOp20_00494A30 op(o, 4);
        Occ20_00494A30* r = op.p;
        ops.push_back(op);
        if (r)
            r->Release();
        return;
    }
    if (!o->Check(1))
    {
        return;
    }
    if (added)
    {
        int t = o->GetType();
        RemoveModels_00494A30(o, t);
        if (m58->Add(o))
        {
            AddModels_00494A30(o, m20, m24, t, 1);
        }
    }
    else
    {
        X20_00494A30* p = o->GetX();
        if (p)
        {
            p->AddRef();
            p->Set(0);
            p->Release();
        }
    }
}
#pragma code_seg()

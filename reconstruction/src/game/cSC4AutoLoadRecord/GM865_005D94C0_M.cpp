struct K21 { unsigned a, b, c; };
struct Rec21 { virtual bool QI(unsigned, void*); virtual void vfn_0x04(); virtual void Release(); };
struct If21 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual bool s9(void*); };
struct DB21 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual bool s21(K21*, Rec21**, int);
    virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void s24(Rec21*); };
struct AL21 { int vt; DB21* db; If21* f8; int fc; bool F(DB21* d, unsigned a, unsigned b, unsigned c); };
#pragma code_seg(".text$005D94C0")
bool AL21::F(DB21* d, unsigned a, unsigned b, unsigned c)
{
    bool r = false;
    if (d)
    {
        db = d;
        d->AddRef();
        K21 k;
        k.a = a; k.b = b; k.c = c;
        Rec21* rec;
        if (db->s21(&k, &rec, 1))
        {
            if (rec->QI(0xc56b8f08, &f8))
            {
                r = f8->s9(&fc);
                if (!r)
                {
                    f8->Release();
                    f8 = 0;
                    db->s24(rec);
                    db->Release();
                    db = 0;
                }
            }
            rec->Release();
        }
    }
    return r;
}
#pragma code_seg()






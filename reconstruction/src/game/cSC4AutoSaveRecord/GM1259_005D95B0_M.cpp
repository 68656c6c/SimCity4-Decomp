struct K22 { unsigned a, b, c; };
struct Rec22 { virtual bool QI(unsigned, void*); virtual void vfn_0x04(); virtual void Release(); };
struct If22 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual bool s33(unsigned short); };
struct DB22 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual bool s21(K22*, Rec22**, int);
    virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void s24(Rec22*); };
struct AL22 { int vt; DB22* db; If22* f8; unsigned short s; bool F(DB22* d, unsigned a, unsigned b, unsigned c, unsigned short ss); };
#pragma code_seg(".text$005D95B0")
bool AL22::F(DB22* d, unsigned a, unsigned b, unsigned c, unsigned short ss)
{
    bool r = false;
    s = ss;
    if (d)
    {
        db = d;
        d->AddRef();
        K22 k;
        k.a = a; k.b = b; k.c = c;
        Rec22* rec;
        if (db->s21(&k, &rec, 3))
        {
            if (rec->QI(0xc56b8f08, &f8))
            {
                r = f8->s33(s);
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







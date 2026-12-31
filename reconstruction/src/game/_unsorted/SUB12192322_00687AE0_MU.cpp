#define V1_00687AE0(p) virtual void p();
#define V4_00687AE0(p) V1_00687AE0(p##0) V1_00687AE0(p##1) V1_00687AE0(p##2) V1_00687AE0(p##3)
#define V16_00687AE0(p) V4_00687AE0(p##a) V4_00687AE0(p##b) V4_00687AE0(p##c) V4_00687AE0(p##d)
#define V64_00687AE0(p) V16_00687AE0(p##a) V16_00687AE0(p##b) V16_00687AE0(p##c) V16_00687AE0(p##d)
struct Sub_00687AE0 { V1_00687AE0(a) V1_00687AE0(b) V1_00687AE0(c) virtual int Kind(); virtual unsigned Count(); V16_00687AE0(d) V4_00687AE0(e) V1_00687AE0(f) virtual void Set(int); V64_00687AE0(g) V4_00687AE0(h) V4_00687AE0(i) V1_00687AE0(j) V1_00687AE0(k) V1_00687AE0(l) virtual void SetArr(int *, unsigned); };
struct Ctx687_00687AE0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b(); virtual void c();
    virtual void Done(Sub_00687AE0 *); };
struct O { virtual void a(); virtual void b(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void f(); virtual void g(); virtual void h();
    virtual int Idx(); };
struct Base { virtual char Query(unsigned, O **); };
struct Lookup {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void c(); virtual void d();
    virtual Base *Find(unsigned); };
struct EntryView687_00687AE0 { void F(Ctx687_00687AE0 *c); };
#pragma code_seg(".text$00687AE0")
void EntryView687_00687AE0::F(Ctx687_00687AE0 *c)
{
    Sub_00687AE0 *s = (Sub_00687AE0 *)((char *)this + 4);
    O *o;
    int *arr;
    o = 0;
    if (s->Kind() == 6)
    {
        Base *b = ((Lookup *)((char *)this - 0xd8))->Find(0x46c60dbf);
        if (b && b->Query(0x412ce496, &o))
        {
            int idx = o->Idx();
            s->Set((*(int **)((char *)this + 0x28))[idx]);
            o->Release();
        }
    }
    else
    {
        unsigned bytes = s->Count() << 2;
        arr = (int *)operator new(bytes);
        for (unsigned i = 0; i < s->Count(); i++)
        {
            Base *b = ((Lookup *)((char *)this - 0xd8))->Find(0x46c60dbf + i);
            O **out = &o;
            if (b && b->Query(0x412ce496, out))
            {
                arr[i] = (*(int **)((char *)this + 0x28))[o->Idx()];
                o->Release();
            }
        }
        s->SetArr(arr, s->Count());
        operator delete(arr);
    }
    c->Done(s);
}
#pragma code_seg()
#pragma code_seg()

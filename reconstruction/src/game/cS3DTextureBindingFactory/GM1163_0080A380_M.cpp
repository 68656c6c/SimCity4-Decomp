//@@block 0080A380
struct Key881 { int a, b; };
struct Res881 { int m0; int m4; int m8; };
struct Bnd881 { void AddRef(); };
struct Ent881 { Bnd881* b; int m4; bool used; int mc; int m10; int pad[4]; int m24; };
struct HNode881 { HNode881* next; Key881 k; Ent881* v; };
struct IRes881 { virtual void v0(); virtual void v1(); virtual void Release(); virtual void* Get(); };
struct RM881 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual bool GetRes(Res881* key, unsigned iid, IRes881** out, int, int); };
struct HMap881 { int pad[5]; HNode881* _M_find(const Key881& k); Ent881*& operator[](const Key881& k); };
struct List881 { void* h; int remove(Ent881* const& v); };
struct Fac881 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
  virtual void Bound(Bnd881* b, void* x);
  char pad_0x4[0x3c - 4]; HMap881 map; List881 lst; int m54, m58, m5c, m60; char pad_0x64[0x7c - 0x64]; RM881* rm;
  Ent881* GetFreeBinding(void*);
  Ent881* CreateNewBinding(void*);
  bool Get(Res881* key, Bnd881** out);
};
#pragma code_seg(".text$0080A380")
bool Fac881::Get(Res881* key, Bnd881** out)
{
    Key881 k;
    Bnd881* b = 0;
    k.a = key->m4;
    k.b = key->m8;
    HNode881* n = map._M_find(k);
    if (n)
    {
        Ent881* e = n->v;
        bool u = e->used;
        Ent881* c_40 = e;
        if (!u)
        {
            Ent881* c_55 = e;
            lst.remove(c_40);
            m54 -= c_55->m24;
            m58 += c_55->m24;
            m60--;
            m5c++;
            c_55->used = 1;
        }
        b = e->b;
    }
    else
    {
        IRes881* r = 0;
        IRes881** a_26 = &r;
        if (!rm->GetRes(key, 0x1ab50c3f, a_26, 0, 0))
        {
            goto fail;
        }
        void* x = r->Get();
        if (x)
        {
            Ent881* e = GetFreeBinding(x);
            if (!e)
            {
                e = CreateNewBinding(x);
            }
            if (e)
            {
                e->used = 1;
                e->m10 = key->m4;
                e->mc = key->m8;
                map[k] = e;
                b = e->b;
                Bound(b, x);
            }
        }
        r->Release();
    }
    if (b)
    {
        b->AddRef();
        *out = b;
    }
    else
    {
    fail:
        *out = 0;
    }
    return b != 0;
}
#pragma code_seg()




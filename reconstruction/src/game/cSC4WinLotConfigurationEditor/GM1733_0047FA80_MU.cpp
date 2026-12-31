extern "C" void* __cdecl alloc854_0047FA80(unsigned);
extern "C" void __cdecl free854_0047FA80(void*);
struct Tag854_0047FA80 { Tag854_0047FA80() {} };
struct SS854_0047FA80 {
  char* b; char* e; char* c;
  void Assign(const char*, const char*, const Tag854_0047FA80&);
  void Append(const char*, const char*, const Tag854_0047FA80&);
  void AppendL(const char*, const char*, const Tag854_0047FA80&);
};
struct RZS854_0047FA80 {
  void* vt; SS854_0047FA80 s; int f;
  void Ctor(const char*);
  __forceinline void init() { s.b = 0; s.e = 0; s.c = 0; char* p = (char*)alloc854_0047FA80(8); s.b = p; s.e = p; s.c = p + 8; *p = 0; vt = (void*)0xa80810; f = 0; }
  __forceinline void fini() { vt = (void*)0xa80810; if (s.b) free854_0047FA80(s.b); }
};
struct HNode854_0047FA80 { HNode854_0047FA80* next; unsigned key; RZS854_0047FA80 val; };
extern HNode854_0047FA80** g_b21680_0047FA80;
extern HNode854_0047FA80** g_b21684_0047FA80;
struct PM854_0047FA80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual int GetFamilies(void* vec, unsigned id); };
struct UVec854_0047FA80 { unsigned* b; unsigned* e; unsigned* c; };
struct Ed854_0047FA80 {
  void GetPropName_0047FA80(unsigned, RZS854_0047FA80*, PM854_0047FA80*);
  void GetPropFamilyName(unsigned id, RZS854_0047FA80* out, PM854_0047FA80* pm);
};
#pragma code_seg(".text$0047FA80")
void Ed854_0047FA80::GetPropFamilyName(unsigned id, RZS854_0047FA80* out, PM854_0047FA80* pm)
{
    UVec854_0047FA80 v;
    v.b = 0;
    v.e = 0;
    v.c = 0;
    HNode854_0047FA80* n = g_b21680_0047FA80[id % (unsigned)(g_b21684_0047FA80 - g_b21680_0047FA80)];
    while (n && n->key != id)
    {
        n = n->next;
    }
    HNode854_0047FA80* c_n = n;
    if (0 != c_n)
    {
        RZS854_0047FA80* src = &c_n->val;
        SS854_0047FA80* ss = src ? &src->s : 0;
        if (ss != &out->s)
        {
            out->s.Assign(ss->b, ss->e, Tag854_0047FA80());
        }
    }
    else
    {
        if (pm->GetFamilies(&v, id))
        {
            long i = 0;
            RZS854_0047FA80 name;
            name.init();
            unsigned* end = v.e;
            for (unsigned* it = v.b; it != end; it++, ++i)
            {
                const Tag854_0047FA80 a_164 = Tag854_0047FA80();
                if (i >= 8)
                {
                    out->s.AppendL(", ...", ", ..." + 5, a_164);
                    break;
                }
                GetPropName_0047FA80(*it, &name, pm);
                if (i > 0)
                {
                    out->s.AppendL(", ", (", " + 2), a_164);
                }
                out->s.Append(name.s.b, name.s.e, a_164);
            }
            name.fini();
        }
        else
        {
            RZS854_0047FA80 tmp;
            tmp.Ctor("<Family>");
            char* tb = tmp.s.b;
            if (!(&tmp.s == &out->s))
            {
                out->s.Assign(tb, tmp.s.e, Tag854_0047FA80());
            }
            if (tb)
            {
                free854_0047FA80(tb);
            }
        }
    }
    if (v.b)
    {
        free854_0047FA80(v.b);
    }
}
#pragma code_seg()

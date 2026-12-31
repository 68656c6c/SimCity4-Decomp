extern void* g1017l_a80810[];
extern "C" void* __cdecl G1017l_alloc(unsigned);
extern "C" void __cdecl G1017l_free(void*);
struct G1017l_S {
    char* b; char* e; char* c;
    void assign3(const char* f, const char* l, void* a);
    void append3(const char* f, const char* l, void* a);
    void AppendC(const char* s);
};
struct G1017l_VT { void* vt; };
struct G1017l_RS : G1017l_VT, G1017l_S {
    int f;
    __forceinline G1017l_RS() {
        b = 0; e = 0; c = 0;
        char* q = (char*)G1017l_alloc(8);
        b = q; e = q; c = q + 8; *q = 0;
        vt = g1017l_a80810; f = 0;
    }
    __forceinline ~G1017l_RS() { vt = g1017l_a80810; if (b) G1017l_free(b); }
};
extern "C" void __cdecl G1017l_Sprintf(G1017l_RS*, const char*, ...);
struct G1017l_Veh {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual bool HasFlag(int f);
    char pad_0x4[0x2c8 - 4]; unsigned char f2c8; char pad_u1[3]; int f2cc;
    G1017l_RS* BaseText();
    G1017l_RS* GetDebugExtraText();
};
#pragma code_seg(".text$00532290")
G1017l_RS* G1017l_Veh::GetDebugExtraText()
{
    static G1017l_RS s;
    G1017l_RS* r = BaseText();
    G1017l_S* sp = r;
    char al;
    if (sp != static_cast<G1017l_S*>(&s)) s.assign3(sp->b, sp->e, &al);
    switch (f2cc) {
    case 0: s.AppendC(" [at station]"); break;
    case 1: s.AppendC(" [route blocked]"); break;
    case 2: s.AppendC(" [done]"); break;
    case 3: s.AppendC(" [en route]"); break;
    case 4: s.AppendC(" [no resources]"); break;
    case 5: s.AppendC(" [handling event]"); break;
    case 6: s.AppendC(" [returning home]"); break;
    }
    if (HasFlag(0x200)) {
        G1017l_RS t;
        G1017l_Sprintf(&t, " repath attempts: %d", f2c8);
        s.append3(t.b, t.e, &al);
    }
    return &s;
}
#pragma code_seg()











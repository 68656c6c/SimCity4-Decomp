#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" void __cdecl Free581(void* p);
extern char vt_00a80810;
struct Str581 {
    void* vt; char* b; char* e; char* c; int x;
    Str581(void* s);
    __forceinline ~Str581() { vt = &vt_00a80810; if (b) Free581(b); }
};
struct Rel581 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void Shutdown(); };
struct Mgr581 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Remove(Rel581* x);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void Add(Str581* s, Rel581* x); };
struct Sys581 { V16 V16 V4 V4 V4 V1 V1 V1 virtual Mgr581* GetMgr(); };
extern Sys581* g_b43cec;
struct Snd581 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void Stop(Rel581* x, int a, int b); };
extern Snd581* g_b43d0c;
struct Info581 { char unknown_0x00[0xc]; void* name; char unknown_0x10[8]; char active; };
struct Obj581 {
    char unknown_0x00[0xc]; Info581* info; char unknown_0x10[0xc]; char on; char unknown_0x1d[7]; Rel581* f24; Rel581* f28;
    void Stop(int a);
};
#pragma code_seg(".text$00581120")
void Obj581::Stop(int a)
{
    if (on) {
        Mgr581* m = g_b43cec->GetMgr();
        if (info->active) {
            if (m) {
                Str581 s(info->name);
                m->Add(&s, f24);
            }
        } else if (f28) {
            if (m) m->Remove(f28);
            Rel581* p = f28;
            if (p) { f28 = 0; p->Release(); }
        }
        if (f24) {
            if (g_b43d0c) g_b43d0c->Stop(f24, 0, 0);
            f24->Shutdown();
            Rel581* q = f24;
            if (q) { f24 = 0; q->Release(); }
        }
        on = 0;
    }
}
#pragma code_seg()




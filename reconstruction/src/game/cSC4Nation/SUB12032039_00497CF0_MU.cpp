#include <string>
#include <vector>
struct __declspec(novtable) ZIS_00497CF0_00497CF0 { virtual void QueryInterface(); virtual void AddRef(); virtual void Release(); };
class ZRS_00497CF0_00497CF0 : public ZIS_00497CF0_00497CF0, public std::string {
public:
    ZRS_00497CF0_00497CF0(const char *src) : std::string(src), refCount(0) {}
    virtual ~ZRS_00497CF0_00497CF0() {}
    unsigned refCount;
};
struct Name_00497CF0_00497CF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual bool IsEqual(ZRS_00497CF0_00497CF0*, bool); };
struct Region_00497CF0_00497CF0 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c();
    virtual void Init(Name_00497CF0_00497CF0*); virtual void vfn_0x14(); virtual void Load(Name_00497CF0_00497CF0*); virtual void Load2();
};
void* __cdecl Alloc_00497CF0_00497CF0(unsigned);
struct RegionImpl_00497CF0_00497CF0 : Region_00497CF0_00497CF0 { RegionImpl_00497CF0_00497CF0(); void* operator new(unsigned n) { return Alloc_00497CF0_00497CF0(n); } char d[96]; };
template <class T> struct ARef_00497CF0_00497CF0 {
    ARef_00497CF0_00497CF0(T* q) : p(q) { if (p) p->AddRef(); }
    ARef_00497CF0_00497CF0(const ARef_00497CF0_00497CF0& o) : p(o.p) { if (p) p->AddRef(); }
    ~ARef_00497CF0_00497CF0() { if (p) p->Release(); }
    T* p;
};
struct Entry_00497CF0_00497CF0 { unsigned p; Name_00497CF0_00497CF0 name; char pad_u1[0x10]; int type; };
struct Dir_00497CF0_00497CF0 {
    Dir_00497CF0_00497CF0(const void* path, bool a, bool b, bool c);
    ~Dir_00497CF0_00497CF0();
    unsigned GetEntryCount();
    Entry_00497CF0_00497CF0* GetNthEntry(unsigned);
    char d[0x34];
};
extern char g_path_00497CF0_00497CF0;
void* __cdecl Alloc_00497CF0_00497CF0(unsigned);
struct cSC4Nation_00497CF0 {
    char p[0x14];
    std::vector<ARef_00497CF0_00497CF0<Region_00497CF0_00497CF0> > regions;
    bool LoadRegions();
};
#pragma code_seg(".text$00497CF0")
bool cSC4Nation_00497CF0::LoadRegions()
{
    Dir_00497CF0_00497CF0 dir(&g_path_00497CF0_00497CF0, true, false, false);
    unsigned count = dir.GetEntryCount();
    unsigned loaded = 0;
    ZRS_00497CF0_00497CF0 downloads_00497CF0("Downloads");
    for (unsigned i = 0; i < count; i++) {
        Entry_00497CF0_00497CF0* en = dir.GetNthEntry(i);
        if (en->type != 4)
            continue;
        Name_00497CF0_00497CF0* name = &en->name;
        if (name->IsEqual(&downloads_00497CF0, false))
            continue;
        Region_00497CF0_00497CF0* r = new RegionImpl_00497CF0_00497CF0;
        regions.push_back(ARef_00497CF0_00497CF0<Region_00497CF0_00497CF0>(r));
        r->Init(name);
        r->Load(name);
        r->Load2();
        loaded++;
    }
    return loaded > 0;
}

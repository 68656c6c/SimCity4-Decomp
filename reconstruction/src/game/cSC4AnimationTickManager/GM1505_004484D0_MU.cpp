#include <hash_set>
#include <list>
#include "cRZTimer.h"
struct Obj448_004484D0 { virtual void a0(); virtual void a1(); virtual int Release(); };
struct H448_004484D0 { unsigned int operator()(Obj448_004484D0* p) const { return (unsigned int)p >> 2; } };
typedef std::hash_set<Obj448_004484D0*, H448_004484D0> Set448_004484D0;
struct Dev448_004484D0 : Obj448_004484D0 {
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void Stop(int); };
struct Svc448_004484D0 { void Shutdown(); char p[0x20]; };
struct Srv448_004484D0 { virtual void a0(); virtual void a1(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Remove(Svc448_004484D0*);
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24();
    virtual void Unregister(Svc448_004484D0*); };
Srv448_004484D0* __cdecl GetSrv448_004484D0();
struct C448_004484D0 {
    char pad_u1[0xc];
    Svc448_004484D0 mc;
    bool m2c; char pad_0x2d[3];
    Dev448_004484D0* m30; int p34;
    cRZTimer m38; char pad_0x39[0x84 - 0x39 - 0x17];
    int m84; int p88; bool m8c; char pad_0x8d[0xb0 - 0x8d];
    std::list<std::pair<int, Obj448_004484D0*> > mb0;
    Set448_004484D0 mb4;
    Set448_004484D0 mc8[4];
    bool Shutdown();
};
#pragma code_seg(".text$004484D0")
bool C448_004484D0::Shutdown()
{
    if (m2c) {
        if (m30) {
            m30->Stop(0);
            m30->Release();
            m30 = 0;
        }
        Srv448_004484D0* s = GetSrv448_004484D0();
        if (s) {
            s->Unregister(&mc);
            s->Remove(&mc);
        }
        mc.Shutdown();
        if (!mb0.empty()) {
            for (std::list<std::pair<int, Obj448_004484D0*> >::iterator it = mb0.begin(); it != mb0.end(); ++it)
                it->second->Release();
            mb0.clear();
            mb4.clear();
        }
        for (int i = 0; i < 4; i++) {
            for (Set448_004484D0::iterator it = mc8[i].begin(); it != mc8[i].end(); ++it)
                (*it)->Release();
            mc8[i].clear();
        }
        m2c = false;
        m84 = 0;
        m8c = false;
        m38.Reset();
    }
    return true;
}
#pragma code_seg()



#include "gzcom.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Ctl : cIGZUnknown { virtual void s3(); virtual int Get4(); virtual int Get5(); virtual void vfn_0x18(); virtual void Do7();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void Set16(int); };
struct Sim : cIGZUnknown { virtual void Init3(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void Get6(Ctl**); };
struct NetMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Sim* Get5(int, int); };
struct Disp {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Reg(void*, unsigned); };
struct Grid : cIGZUnknown { V1 V1 V1 virtual float Get6(); V16 V16 V16 V4 V4 V1 V1 V1 virtual cIGZUnknown* Get66(); };
struct Res {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Load7(const char*, cIGZUnknown**); };
struct Helper { int x; void Init(); };
extern Disp* DAT_00b43ccc;
extern Grid* DAT_00b43cf4;
extern Res* DAT_00b43d1c;
NetMgr* FUN_00602680();
template<class T> __forceinline T** OutP(T** p) { if (*p) { T* t = *p; *p = 0; t->Release(); } return p; }
struct Tool {
    void* vt; char inited; char pad_u1[7]; int mC; int m10; char pad_0x14[8]; int m1C; char pad_0x20[8];
    int m28; cIGZUnknown* m2C; float m30; char pad_0x34[0xc]; cIGZUnknown* m40; Helper m44; Sim* m48; Ctl* m4c; int m50;
    bool BaseInit();
    bool Init();
};
#pragma code_seg(".text$00662160")
bool Tool::Init()
{
    if (inited == 0)
    {
        Sim* n = FUN_00602680()->Get5(m50, 1);
        Sim* old = m48;
        if (n != old)
        {
            if (n)
            {
                n->AddRef();
            }
            m48 = n;
            if (old)
            {
                old->Release();
            }
        }
        m48->Init3();
        Sim* s = m48;
        s->Get6(OutP(&m4c));
        mC = m4c->Get4();
        m10 = m4c->Get5();
        bool r = BaseInit();
        if (r)
        {
            m4c->Set16(m1C);
            m4c->Do7();
        }
        DAT_00b43ccc->Reg(&m28, kSC4MessageChangeInputControl);
        Grid* g = DAT_00b43cf4;
        if (g)
        {
            m30 = g->Get6();
            cIGZUnknown* p = g->Get66();
            m2C = p;
            if (p)
            {
                p->AddRef();
            }
        }
        m44.Init();
        if (!m40)
        {
            Res* c_100 = DAT_00b43d1c;
            c_100->Load7("local_tile_outline", OutP(&m40));
        }
        inited = 1;
        return r;
    }
    else
    {
        return true;
    }
}
#pragma code_seg()

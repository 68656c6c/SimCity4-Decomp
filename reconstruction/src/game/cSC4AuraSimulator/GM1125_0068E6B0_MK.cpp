#include "SC4MessageIDs.h"
typedef unsigned int uint;
void __cdecl Free_(void*);
struct RZStrI {
	int vt; char* b; char* e; char* c; int rc;
	RZStrI(const char*);
	__forceinline ~RZStrI() { vt = 0xa80810; if (b) Free_(b); }
};
struct Eff {
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void vfn_0x08();
	virtual void Init();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void SetId(uint);
	virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual void Set24(int);
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
	virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void Set6c(int);
};
struct RawA {
	int v0; int v4; char b8; int c; int id; int p14; int x18; char pad_0x1c[0x1c]; int x38; int x3c; int x40;
	static void* __cdecl operator new(uint);
	__forceinline RawA() {
		*(volatile int*)&v4 = 0xa80784; v0 = 0xa87950; v4 = 0xa87934;
		b8 = 0; c = 0; id = 0x49b9e603; x18 = 0; x38 = 0; x3c = 0; x40 = 0;
	}
};
struct RawB {
	int v0; int v4; char b8; int c; int id; int p14; int x18; char pad_0x1c[0x1c]; int x38; int x3c; int x40;
	static void* __cdecl operator new(uint);
	__forceinline RawB() {
		*(volatile int*)&v4 = 0xa80784; v0 = 0xa879e0; v4 = 0xa879c4;
		b8 = 0; c = 0; id = 0x49b9e605; x18 = 0; x38 = 0; x3c = 0; x40 = 0;
	}
};
struct Ref { virtual void vfn_0x00(); virtual void AddRef(); };
struct MsgServ { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Sub(void*, uint); };
struct Sys {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void Reg(void*, int, RZStrI&, int); };
struct COM {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Get(uint, uint, void**); };
struct AutoRef { void* p; __forceinline AutoRef() { p = 0; } ~AutoRef(); };
struct IntVec { void resize(uint, const int&); };
extern char g_b47b5d;
extern Ref* g_b43cec;
extern Ref* g_b43d68;
extern MsgServ* g_b43ccc;
extern Sys* g_b43d5c;
COM* FUN_008793ec();
void __cdecl RegA(void*, const char*, int, int, int, void*);
void __cdecl RegB(void*, const char*, void*, void*, int, void*, void*);
void __cdecl Fx1();
void __cdecl Fx2();
struct Aura {
	int p0;
	char m4[8];
	char mc;
	char pad_u1[0x23];
	Ref* m30; MsgServ* m34; Ref* m38; int m3c;
	Eff* m40; Eff* m44; Eff* m48; Eff* m4c; Eff* m50; Eff* m54; Eff* m58;
	char pad_0x5c[0xc];
	Eff* m68; Eff* m6c; int m70; int p74; int m78;
	char pad_0x7c[0x60];
	IntVec mdc;
	void ReadTunables();
	bool Init();
};
#define MAKE_A(f, ident) { Eff* e_ = (Eff*)new RawA; f = e_; e_->AddRef(); f->Init(); f->Set24(m3c); f->SetId(ident); }
#define MAKE_B(f, ident) { Eff* e_ = (Eff*)new RawB; f = e_; e_->AddRef(); f->Init(); f->Set24(m3c); f->SetId(ident); }
#pragma code_seg(".text$0068E6B0")
bool Aura::Init()
{
    if (mc == 0)
    {
        if (!g_b47b5d)
        {
            g_b47b5d = 1;
        }
        mdc.resize(4, 0);
        m70 = 0;
        m78 = 0;
        if (!m30)
        {
            m30 = g_b43cec;
            m30->AddRef();
        }
        if (!m38)
        {
            m38 = g_b43d68;
            m38->AddRef();
        }
        if (!m40)
        {
            MAKE_A(m40, 0x69d5b600);
            m40->Set6c(0);
        }
        if (!m48)
        {
            MAKE_A(m48, 0x69d5b604);
            m48->Set6c(-0x80);
        }
        if (!m4c)
        {
            MAKE_A(m4c, 0x69d5b605);
            m4c->Set6c(0);
        }
        if (!m44)
        {
            Eff* e_ = (Eff*)new RawA;
            m44 = e_;
            e_->AddRef();
            m44->Init();
            m44->Set24(1);
            m44->SetId(0x69d5b606);
        }
        if (!m58)
        {
            MAKE_B(m58, 0x49d5b602);
        }
        if (!m54)
        {
            MAKE_B(m54, 0x2a674ca5);
            m54->Set6c(0);
        }
        if (!m68)
        {
            MAKE_B(m68, 0x8a674caf);
            m68->Set6c(0);
        }
        if (!m6c)
        {
            MAKE_B(m6c, 0x8a674caf);
            m6c->Set6c(0);
        }
        if (!m50)
        {
            MAKE_A(m50, 0x49d5b607);
            m50->Set6c(0);
        }
        m70 = 1;
        ReadTunables();
        if (!m34)
        {
            m34 = g_b43ccc;
            m34->AddRef();
            void* me = m4;
            m34->Sub(me, kSC4MessageInsertOccupant);
            m34->Sub(me, kSC4MessageRemoveOccupant);
            m34->Sub(me, kSC4MessageOrdinanceUpdated);
            m34->Sub(me, 0xc53d10aa);
            m34->Sub(me, kSC4MessagePostCityInit);
        }
        Sys* sys = g_b43d5c;
        if (sys)
        {
            RZStrI name("cSC4AuraSimulator");
            void* me = m4;
            sys->Reg(me, 0, name, 2);
            sys->Reg(me, 0xa, name, 2);
            sys->Reg(me, 4, name, 2);
            sys->Reg(me, 6, name, 2);
        }
        {
            AutoRef r;
            COM* c = FUN_008793ec();
            if (c)
            {
                c->Get(0xebe0e860, 0xe898ed03, &r.p);
            }
            RegA(this, "aura", 0, 0, 0, r.p);
        }
        {
            AutoRef r;
            COM* c = FUN_008793ec();
            if (c)
            {
                c->Get(0xebe0e860, 0xe898ed03, &r.p);
            }
            RegB((void*)Fx1, "add_transient_effect", (void*)Fx1, this, 0, this, r.p);
        }
        {
            AutoRef r;
            COM* c = FUN_008793ec();
            if (c)
            {
                c->Get(0xebe0e860, 0xe898ed03, &r.p);
            }
            RegB((void*)Fx2, "end_strike", (void*)Fx2, this, 0, this, r.p);
        }
        mc = 1;
    }
    return true;
}
#pragma code_seg()





#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
typedef unsigned int uint;
struct Svc {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void get(uint, uint, void *); };
struct A {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void pause(); virtual void resume(); };
struct B {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void set(int); };
struct C {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void on(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void off(); };
struct F3 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void set(int); };
struct E { V64 V16 V4 V1 V1 virtual F3 *get(); };
struct D { V16 V16 V4 V1 virtual E *get(); };
struct PA { A *p; void FUN_004495c0(); };
struct PB { B *p; void FUN_005f8f20(); };
struct PC { C *p; void FUN_005f8f20(); };
struct PD { D *p; void FUN_005f8f20(); };
Svc *__cdecl FUN_008793ec();
#pragma code_seg(".text$005F91C0")
void __cdecl FUN_005f91c0(char pause, char a, char b, char c, char d) {
    if (a) {
        PA s;
        s.p = 0;
        Svc *svc = FUN_008793ec();
        if (svc)
            svc->get(0xc416025c, 0x73283c, &s);
        if (s.p) {
            if (pause)
                s.p->pause();
            else
                s.p->resume();
        }
        s.FUN_004495c0();
    }
    if (b) {
        PB s;
        s.p = 0;
        Svc *svc = FUN_008793ec();
        if (svc)
            svc->get(0x86ad10ec, 0x86ad10ed, &s);
        if (s.p) {
            if (pause)
                s.p->set(1);
            else
                s.p->set(0);
        }
        s.FUN_005f8f20();
    }
    if (c) {
        PC s;
        s.p = 0;
        Svc *svc = FUN_008793ec();
        if (svc)
            svc->get(0x46956659, 0x8695664e, &s);
        if (s.p) {
            if (pause)
                s.p->on();
            else
                s.p->off();
        }
        s.FUN_005f8f20();
    }
    if (d) {
        PD s;
        s.p = 0;
        Svc *svc = FUN_008793ec();
        if (svc)
            svc->get(0x66, 0x26ce01c0, &s);
        if (s.p) {
            E *e = s.p->get();
            if (e) {
                F3 *f = e->get();
                if (f) {
                    if (pause) {
                        f->set(1);
                        s.FUN_005f8f20();
                        return;
                    }
                    f->set(0);
                }
            }
        }
        s.FUN_005f8f20();
    }
}
#pragma code_seg()



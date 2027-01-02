#include "SC4MessageIDs.h"
struct Svc_007CC0B0_007CC0B0 { virtual void a(); virtual void b(); virtual void c(); virtual void Add(void *m); };
struct Ref_007CC0B0_007CC0B0 { Svc_007CC0B0_007CC0B0 *p; void Dtor_004495C0(); };
struct Msg_007CC0B0_007CC0B0 {
    virtual void v0_007CC0B0(); virtual void AddRef(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void V5(unsigned a);
        virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
        virtual void c(); virtual void d();
    virtual void V12(void *a); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void V17(void *a);
    Msg_007CC0B0_007CC0B0 *Ctor_009134d6();
};
struct Mgr_007CC0B0_007CC0B0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void b();
    virtual void Q(unsigned a, unsigned b, Ref_007CC0B0_007CC0B0 *r); };
Mgr_007CC0B0_007CC0B0 *__cdecl Mgr_008793EC_007CC0B0();
void *__cdecl Alloc_009133DA_007CC0B0(unsigned n);
struct S_007CC0B0_007CC0B0 {
    char unknown_0x00[0x100];
    int a[4];
    int b[4];
    void F(int mode);
};
#pragma code_seg(".text$007CC0B0")
void S_007CC0B0_007CC0B0::F(int mode)
{
    if (mode == 0 || mode == 2 || mode == 3 || mode == 4)
    {
        Ref_007CC0B0_007CC0B0 ref;
        ref.p = 0;
        {
            Mgr_007CC0B0_007CC0B0 *mg = Mgr_008793EC_007CC0B0();
            if (mg)
            {
                mg->Q(0x4fa845b, 0x652294c7, &ref);
            }
        }
        void *mem = Alloc_009133DA_007CC0B0(0x2c);
        Msg_007CC0B0_007CC0B0 *m;
        if (mem)
        {
            m = ((Msg_007CC0B0_007CC0B0 *)mem)->Ctor_009134d6();
        }
        else
        {
            m = 0;
        }
        if (m)
        {
            m->AddRef();
        }
        if (2 == mode || mode == 3)
        {
            m->V5(kSC4MessageCameraUpdated);
            m->V12(this);
            ref.p->Add(m);
        }
        if (mode == 0)
        {
            m->V5(kSC4MessagePostViewInit);
        }
        else
        {
            if (mode == 2)
            {
                m->V5(kSC4MessageViewZRChange2);
            }
            else
            {
                if (mode == 3)
                {
                    m->V5(kSC4MessageViewTChange2);
                }
                else
                {
                    if (mode == 4)
                    {
                        m->V5(kSC4MessagePostViewRefresh);
                    }
                }
            }
        }
        m->V12(a);
        m->V17(b);
        ref.p->Add(m);
        if (mode == 2 || mode == 3)
        {
            if (mode == 2)
                m->V5(kSC4MessageViewZRChange3);
            else
                m->V5(kSC4MessageViewTChange3);
            ref.p->Add(m);
        }
        m->Release();
        ref.Dtor_004495C0();
    }
}
#pragma code_seg()

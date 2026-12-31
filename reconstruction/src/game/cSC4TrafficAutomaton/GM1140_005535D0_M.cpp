#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct EffMgr { bool Stop(int); };
struct TMgr { char pad_u1[0xab8]; EffMgr eff; };
struct PSys { void Delete(int); static void Shutdown(); };
struct IFx { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void F4(int); };
struct TState { int p0; int type; char pad_u2[0x5c]; int f64, f68; PSys *f6c; int f70; IFx *f74; };
struct TAuto {
    V16 V4 V4 V4 V1 V1 virtual void Set30(int, int); virtual bool Chk31(int);
    V64 V16 V16 V4 V1 V1 virtual void F134();
    V16 V4 V4 V1 virtual void F160();
    V4 V4 V4 V1 virtual TMgr *F174();
    bool BaseExit(TState *);
    bool HandleExitState(TState *);
};
#pragma code_seg(".text$005535D0")
bool TAuto::HandleExitState(TState *s)
{
    if (s)
    {
        int t = s->type;
        if (t == 0xd)
        {
            F160();
            Set30(0x10, 0);
            Set30(0x20, 0);
            return true;
        }
        if (t == 0x1e)
        {
            F160();
            Set30(0x10, 0);
            Set30(0x20, 0);
            BaseExit(s);
            return true;
        }
        if (t == 0x10)
        {
            if (!Chk31(1))
            {
                Set30(0x2000, 0);
                F134();
            }
            if (s->f64)
            {
                TMgr *m = F174();
                if (m)
                    m->eff.Stop(s->f64);
                s->f64 = 0;
            }
            if (s->f68)
            {
                TMgr *m2 = F174();
                if (m2)
                    m2->eff.Stop(s->f68);
                s->f68 = 0;
            }
            if (s->f74)
            {
                s->f74->F4(0);
                s->f74->Release();
            }
            if (s->f6c)
            {
                if (s->f70)
                {
                    s->f6c->Delete(s->f70);
                    s->f70 = 0;
                }
                PSys::Shutdown();
                s->f6c = 0;
            }
            return BaseExit(s);
        }
        else if (t == 0x15)
        {
            if (!Chk31(1))
                F134();
            return true;
        }
    }
    return BaseExit(s);
}
#pragma code_seg()






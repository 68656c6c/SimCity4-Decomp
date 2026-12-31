#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
#define G995M(T,o) (*(T*)((char*)this+(o)))
struct G995b_Msg_0070DBA0 {
    static void* operator new(unsigned int);
    G995b_Msg_0070DBA0();
    virtual void vfn_0x00();
    virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void SetType(unsigned long);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void SetVoid1(void*);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80();
    virtual void SetVoid2(void*);
    char unknown_0x04[0x28];
};
struct G995b_Disp_0070DBA0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Post(G995b_Msg_0070DBA0*, int); };
struct G995b_Src_0070DBA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual float* GetLevel(); };
struct G995b_Rand_0070DBA0 { double RandomDoubleUniform(); };
//<<
struct G995b_Traffic_0070DBA0 {
    char pad_u1[0x18]; G995b_Disp_0070DBA0 *disp; char pad_0x1c[0x414 - 0x1c]; bool b414; char pad_0x415[3]; float f418;
    char pad_0x41c[0x6fc - 0x41c]; G995b_Rand_0070DBA0 *rnd; char pad_0x700[0x728 - 0x700]; G995b_Src_0070DBA0 *src;
    char pad_0x72c[0x778 - 0x72c]; __int64 cnt; char pad_0x780[0x7a4 - 0x780]; int state; unsigned n7a8;
    char pad_0x7ac[0xb94 - 0x7ac]; float thr1; float thr2; unsigned nb9c; float kba0;
    void UpdateStrikes();
};
#pragma code_seg(".text$0070DBA0")
void G995b_Traffic_0070DBA0::UpdateStrikes()
{
    unsigned long type;
    float *lvl = src->GetLevel();
    switch (state) {
    case 0:
        if (!(*lvl >= thr1) && cnt != 0) {
            state = 1;
            type = 0x69247dc4;
            n7a8 = 0;
            b414 = true;
            break;
        }
        type = 0x69247dc3;
        state = 2;
        break;
    case 1:
        if (!(*lvl >= thr1) && n7a8 < nb9c && cnt != 0) {
            n7a8++;
            return;
        }
        type = 0x69247dc5;
        b414 = false;
        state = 2;
        break;
    case 2:
        if (*lvl < thr2 && cnt > 0) {
            float p = (thr2 - *lvl) * kba0;
            *(int *)&f418 = *(int *)&p;
            if (rnd->RandomDoubleUniform() < p) {
                state = 0;
                type = 0x69247dc6;
                break;
            }
        }
        return;
    default:
        return;
    }
    G995b_Msg_0070DBA0 *m = new G995b_Msg_0070DBA0;
    m->AddRef();
    m->SetType(type);
    m->SetVoid1(this);
    m->SetVoid2(this);
    disp->Post(m, 0);
    m->Release();
}
#pragma code_seg()
//>>

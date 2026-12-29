//@@block 0070DBA0
#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#endif
#define G995M(T,o) (*(T*)((char*)this+(o)))
struct G995b_Msg_0070DBA0 {
    static void* operator new(unsigned int);
    G995b_Msg_0070DBA0();
    V1
    virtual void AddRef();
    virtual void Release();
    V1 V1
    virtual void SetType(unsigned long);
    V4 V1 V1
    virtual void SetVoid1(void*);
    V16 V4
    virtual void SetVoid2(void*);
    char pad_0xad[0x28];
};
struct G995b_Disp_0070DBA0 { V4 virtual void Post(G995b_Msg_0070DBA0*, int); };
struct G995b_Src_0070DBA0 { V4 V4 V1 V1 virtual float* GetLevel(); };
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

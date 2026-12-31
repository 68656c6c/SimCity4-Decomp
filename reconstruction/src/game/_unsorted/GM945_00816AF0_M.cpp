struct Sock {
    virtual void vfn_0x00();
    virtual char IsOpen();
    virtual void vfn_0x08();
    virtual void Close();
};
struct Msg {
    virtual void vfn_0x00();
    virtual void AddRef();
    virtual void Release();
    virtual void Send(Msg* m);
    virtual void vfn_0x10();
    virtual void SetType(int v);
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28();
    virtual void SetA(int v);
    virtual void SetObj(void* o);
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void SetB(int v);
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void SetC(int v);
    Msg* FUN_009134d6();
};
struct Str { int b; int e; void FUN_0044d3a0(const char* a, const char* c); };
struct SLV { int b, e, c; void FUN_00408420(int a, int z, void* alloc); };
struct SL { void* vt; SLV v; int z; };
extern char DAT_00abf740[];
extern char DAT_00abf746[];
extern char PTR_00a80810[];
void* FUN_009133da(int n);
void RZSTLFree(void *block);
struct Net {
    char pad_u1[0x28];
    Msg* m28;
    char pad_0x2c[0x1b8 - 0x2c];
    int m1b8;
    int m1bc;
    char pad_0x1c0[0x1c8 - 0x1c0];
    Str m1c8;
    char pad_0x1d0[0xa14 - 0x1d0];
    char ma14;
    char ma15;
    void FUN_00816ac0();
    char FUN_00812290(SL* s);
    char FUN_00813d30(int* a, int* b);
    char FUN_00816af0(char arg);
};
#pragma code_seg(".text$00816AF0")
char Net::FUN_00816af0(char arg)
{
    if (m1b8 != 0) {
        if (ma14 != 0 && ma15 == 0 && arg == 0 && m28 != 0) {
            ma15 = 1;
            m1b8 = 4;
            m1bc = 0x65;
            FUN_00816ac0();
            return 1;
        }
        {
            SL s;
            int a, b;
            char ok;
            Sock* k;
            m1b8 = 3;
            Str* ps = &m1c8;
            ps->FUN_0044d3a0(DAT_00abf740, DAT_00abf746);
            s.v.b = 0;
            s.v.e = 0;
            s.v.c = 0;
            s.v.FUN_00408420(ps->b, ps->e, &arg);
            s.vt = PTR_00a80810;
            s.z = 0;
            ok = FUN_00812290(&s);
            if (s.v.b != 0)
                RZSTLFree((void *)s.v.b);
            if (ok)
                FUN_00813d30(&a, &b);
            k = (Sock*)((char*)this + 0x150);
            if (k->IsOpen())
                k->Close();
            k = (Sock*)((char*)this + 0xf0);
            if (k->IsOpen())
                k->Close();
            k = (Sock*)((char*)this + 0x90);
            if (k->IsOpen())
                k->Close();
            m1b8 = 0;
            if (m28 != 0) {
                void* p = FUN_009133da(0x2c);
                Msg* m = p ? ((Msg*)p)->FUN_009134d6() : 0;
                if (m != 0)
                    m->AddRef();
                m->SetType(0x57386939);
                m->SetA(0);
                m->SetB(0);
                m->SetC(1);
                m->SetObj(this);
                m28->Send(m);
                m->Release();
            }
            if (arg == 0)
                ma15 = 0;
        }
    }
    return 1;
}
#pragma code_seg()






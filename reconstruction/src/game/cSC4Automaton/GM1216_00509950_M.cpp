//@@block 00509950
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct I509 { V1 V1 virtual void Release(); };
struct Msg509 {
    static void* operator new(unsigned n);
    Msg509();
    V1 virtual void AddRef(); virtual void Release(); V1 V1 virtual void SetType(unsigned);
    V4 V1 virtual void S2c(I509*); V4 virtual void S40(int); V16 virtual void S84(int);
    char pad_0xad[0x28];
};
struct D509 { V4 virtual void Send(Msg509*, int); };
extern D509* DAT_00b43ccc;
void* FUN_004ecd60();
int FUN_004f7bb0();
struct A509 { V4 V1 virtual int Id(); char pad_0xad[0x88]; int m8c; bool StartSFX(I509* s); };
struct P509 { I509* p; P509() : p(0) {} ~P509() { if (p) p->Release(); } };
#pragma code_seg(".text$00509950")
bool A509::StartSFX(I509* s)
{
    if (s) {
        (void)(FUN_004ecd60() ? s : P509().p);
        m8c = FUN_004f7bb0();
        Msg509* m = new Msg509;
        m->AddRef();
        m->SetType(0x8a385dd8);
        m->S84(Id());
        m->S2c(s);
        m->S40(m8c);
        DAT_00b43ccc->Send(m, 0);
        m->Release();
        return true;
    }
    return false;
}
#pragma code_seg()









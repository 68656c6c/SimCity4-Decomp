typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
void RZSTLFree(void *block);

/* mac: cSC4AutomataController::DoAnimationTick (mac 000b4430, calls) */

struct G1305Q_517F80 { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct G1305RP_517F80 { G1305Q_517F80 *p; __forceinline ~G1305RP_517F80() { if (p) p->Rel(); } };
struct G1305BB_517F80 { void *p; __forceinline ~G1305BB_517F80() { if (p) RZSTLFree(p); } };
struct G1305BF_517F80 { virtual void m0(); G1305BB_517F80 buf; __forceinline ~G1305BF_517F80() {} };
struct G1305L_517F80 { int a, b; ~G1305L_517F80(); };
struct G1305A_517F80 { virtual void a0(); };
struct G1305B_517F80 { virtual void b0(); };
struct G1305S_517F80 : G1305A_517F80, G1305B_517F80 {
    int pad8;
    G1305RP_517F80 fc;
    int pad10[(0x28 - 0x10) / 4];
    G1305BF_517F80 f28;
    int pad30[(0x44 - 0x30) / 4];
    G1305L_517F80 f44;
    G1305RP_517F80 f4c;
    virtual void a0(); virtual void b0();
    ~G1305S_517F80();
};
#pragma code_seg(".text$00517F80")
G1305S_517F80::~G1305S_517F80()
{
}
#pragma code_seg()






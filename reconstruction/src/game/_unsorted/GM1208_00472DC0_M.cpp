struct B918_00472DC0 { char unknown_0x00[0x88]; ~B918_00472DC0(); };
void RZSTLFree(void *block);
struct V_00472DC0 { void *b, *e, *c; ~V_00472DC0() { if (b) RZSTLFree(b); } };
struct A_00472DC0 { virtual void f0(); V_00472DC0 v; ~A_00472DC0() {} };
struct D_00472DC0 : B918_00472DC0 {
    V_00472DC0 m88;
    V_00472DC0 m94;
    A_00472DC0 ma0;
    ~D_00472DC0();
};
#pragma code_seg(".text$00472DC0")
D_00472DC0::~D_00472DC0()
{
}
#pragma code_seg()




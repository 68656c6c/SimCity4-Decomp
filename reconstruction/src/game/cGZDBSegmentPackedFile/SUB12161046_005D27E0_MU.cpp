unsigned char __fastcall FUN_005d27e0_005D27E0(unsigned int self, int _edx, unsigned int param_2, unsigned int *param_3, unsigned int param_4);

struct I8_005D27E0_005D27E0 {
    virtual void a0() = 0; virtual void a1() = 0; virtual void a2() = 0; virtual void a3() = 0; virtual void a4() = 0; virtual void a5() = 0; virtual void a6() = 0;
    virtual void a7() = 0; virtual void a8() = 0; virtual void a9() = 0; virtual void a10() = 0; virtual void a11() = 0; virtual void a12() = 0; virtual void a13() = 0;
    virtual void a14() = 0; virtual void a15() = 0; virtual void a16() = 0; virtual void a17() = 0; virtual void a18() = 0; virtual void a19() = 0; virtual void a20() = 0;
    virtual char F(unsigned int, unsigned int, unsigned int) = 0;
};
struct cRZUnknown_005D27E0_005D27E0 {
    cRZUnknown_005D27E0_005D27E0();
    virtual char Q(unsigned, void*); virtual int AddRef(); virtual int Release();
    int rc;
};
struct Rec_005D27E0_005D27E0 : cRZUnknown_005D27E0_005D27E0, I8_005D27E0_005D27E0 {
    virtual char Q(unsigned, void*); virtual int AddRef(); virtual int Release();
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6();
    virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(); virtual void a20();
    virtual char F(unsigned int, unsigned int, unsigned int);
    bool c;
    int *vb_005D27E0, *ve, *vc_005D27E0;
    Rec_005D27E0_005D27E0() : c(1), vb_005D27E0(0), ve(0), vc_005D27E0(0) {}
    static void *operator new(unsigned n) { return (void *)::operator new(n); }
};
#pragma code_seg(".text$005D27E0")
unsigned char __fastcall FUN_005d27e0_005D27E0(unsigned int self, int _edx, unsigned int param_2, unsigned int *param_3, unsigned int param_4)
{
    // KEEP-WORSE
    char cVar1;
    unsigned char uVar2;
    Rec_005D27E0_005D27E0 *piVar3;
    *param_3 = 0;
    piVar3 = new Rec_005D27E0_005D27E0;
    if (piVar3)
    {
        piVar3->AddRef();
    }
    cVar1 = piVar3->F(self, param_2, param_4);
    if ('\0' != cVar1)
    {
        uVar2 = piVar3->Q(0x6999a8fb, param_3);
        piVar3->Release();
        return uVar2;
    }
    piVar3->Release();
    return 0;
}
#pragma code_seg()

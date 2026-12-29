//@@block 005D27E0
typedef unsigned char undefined1;
typedef unsigned int undefined4;
undefined1 __fastcall FUN_005d27e0_005D27E0(undefined4 param_1, int _edx, undefined4 param_2, undefined4 *param_3, undefined4 param_4);
int FUN_005e55e0_005D27E0(...);

#define RV5D_005D27E0(n) virtual void a##n()
struct I8_005D27E0_005D27E0 {
    RV5D_005D27E0(0) = 0; RV5D_005D27E0(1) = 0; RV5D_005D27E0(2) = 0; RV5D_005D27E0(3) = 0; RV5D_005D27E0(4) = 0; RV5D_005D27E0(5) = 0; RV5D_005D27E0(6) = 0;
    RV5D_005D27E0(7) = 0; RV5D_005D27E0(8) = 0; RV5D_005D27E0(9) = 0; RV5D_005D27E0(10) = 0; RV5D_005D27E0(11) = 0; RV5D_005D27E0(12) = 0; RV5D_005D27E0(13) = 0;
    RV5D_005D27E0(14) = 0; RV5D_005D27E0(15) = 0; RV5D_005D27E0(16) = 0; RV5D_005D27E0(17) = 0; RV5D_005D27E0(18) = 0; RV5D_005D27E0(19) = 0; RV5D_005D27E0(20) = 0;
    virtual char F(undefined4, undefined4, undefined4) = 0;
};
struct cRZUnknown_005D27E0_005D27E0 {
    cRZUnknown_005D27E0_005D27E0();
    virtual char Q(unsigned, void*); virtual int AddRef(); virtual int Release();
    int rc;
};
struct Rec_005D27E0_005D27E0 : cRZUnknown_005D27E0_005D27E0, I8_005D27E0_005D27E0 {
    virtual char Q(unsigned, void*); virtual int AddRef(); virtual int Release();
    RV5D_005D27E0(0); RV5D_005D27E0(1); RV5D_005D27E0(2); RV5D_005D27E0(3); RV5D_005D27E0(4); RV5D_005D27E0(5); RV5D_005D27E0(6);
    RV5D_005D27E0(7); RV5D_005D27E0(8); RV5D_005D27E0(9); RV5D_005D27E0(10); RV5D_005D27E0(11); RV5D_005D27E0(12); RV5D_005D27E0(13);
    RV5D_005D27E0(14); RV5D_005D27E0(15); RV5D_005D27E0(16); RV5D_005D27E0(17); RV5D_005D27E0(18); RV5D_005D27E0(19); RV5D_005D27E0(20);
    virtual char F(undefined4, undefined4, undefined4);
    bool c;
    int *vb_005D27E0, *ve, *vc_005D27E0;
    Rec_005D27E0_005D27E0() : c(1), vb_005D27E0(0), ve(0), vc_005D27E0(0) {}
    static void *operator new(unsigned n) { return (void *)FUN_005e55e0_005D27E0(n); }
};
#pragma code_seg(".text$005D27E0")
undefined1 __fastcall FUN_005d27e0_005D27E0(undefined4 param_1, int _edx, undefined4 param_2, undefined4 *param_3, undefined4 param_4)
{
    // KEEP-WORSE
    char cVar1;
    undefined1 uVar2;
    Rec_005D27E0_005D27E0 *piVar3;
    *param_3 = 0;
    piVar3 = new Rec_005D27E0_005D27E0;
    if (piVar3)
    {
        piVar3->AddRef();
    }
    cVar1 = piVar3->F(param_1, param_2, param_4);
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








// submitted: ploppable-llama; model claude-opus-5-5

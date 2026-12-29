struct G97E_Rel_00653DA0 { virtual void v0(); virtual void v1(); virtual void Release(); };
extern G97E_Rel_00653DA0 *DAT_00b46830;
#pragma code_seg(".text$00653DA0")
bool G97E_00653DA0()
{
    if (DAT_00b46830) { DAT_00b46830->Release(); DAT_00b46830 = 0; }
    return true;
}
#pragma code_seg()

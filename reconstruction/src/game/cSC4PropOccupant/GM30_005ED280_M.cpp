extern int *DAT_00b231a4;
struct G30F { char pad_0xad[0x5c]; unsigned short idx; int GetPropType(); };
#pragma code_seg(".text$005ED280")
int G30F::GetPropType() { return DAT_00b231a4[idx]; }
#pragma code_seg()

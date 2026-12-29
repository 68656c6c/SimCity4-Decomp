typedef unsigned int u32;
extern u32 *DAT_00b0a5a0;
#pragma code_seg(".text$005A6200")
void __stdcall DestroyParticle_005A6200(u32 *p) { if (p) { *p = (u32)DAT_00b0a5a0; DAT_00b0a5a0 = p; } }
#pragma code_seg()

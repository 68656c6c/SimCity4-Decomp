struct G97B_00654140 { void GetB(int *out); };
struct G97B_Prim_00654140 { virtual void v0(); virtual void v1(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
 virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(int *a, int *b); };
#pragma code_seg(".text$00654140")
void G97B_00654140::GetB(int *out)
{
 ((G97B_Prim_00654140*)((char*)this - 0x24c))->vfn_0x28(out, out + 3);
}
#pragma code_seg()

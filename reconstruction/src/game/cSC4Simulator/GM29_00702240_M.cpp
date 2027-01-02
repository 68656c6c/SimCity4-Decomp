struct G29F { char unknown_0x00[0x34]; int n; void Notify(unsigned, int, int, int); void HiddenResume(); };
#pragma code_seg(".text$00702240")
void G29F::HiddenResume() { if (--n == 0) Notify(0x4a7fb7e2, 0, 0, 0); }
#pragma code_seg()

struct G29F { char unknown_0x00[0x34]; int n; void Notify(unsigned, int, int, int); void HiddenPause(); };
#pragma code_seg(".text$00702200")
void G29F::HiddenPause() { if (++n == 1) Notify(0x4a7fb7e2, n, 0, 0); }
#pragma code_seg()

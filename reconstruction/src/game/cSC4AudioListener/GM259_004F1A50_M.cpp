struct G259R_004F1A50 { char unknown_0x00[4]; int ref; void D_004F19E0(); int Release(); };
#pragma code_seg(".text$004F1A50")
int G259R_004F1A50::Release() { if (ref > 1) return --ref; D_004F19E0(); operator delete(this); return 0; }
#pragma code_seg()

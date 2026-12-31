struct G259R_0079B820 { char unknown_0x00[0x3c]; unsigned ref; void D_0079B750(); int Release(); };
#pragma code_seg(".text$0079B820")
int G259R_0079B820::Release() { if (ref > 1) return --ref; D_0079B750(); operator delete(this); return 0; }
#pragma code_seg()

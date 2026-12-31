struct G259S_004A3CE0 { int x; void D_0049FB10(); };
struct G259R_004A3CE0 { int p0; G259S_004A3CE0 s; char unknown_0x08[8]; unsigned ref; int Release(); };
#pragma code_seg(".text$004A3CE0")
int G259R_004A3CE0::Release() { if (ref > 1) return --ref; s.D_0049FB10(); operator delete(this); return 0; }
#pragma code_seg()

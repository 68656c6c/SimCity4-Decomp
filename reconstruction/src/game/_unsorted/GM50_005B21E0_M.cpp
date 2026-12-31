struct G50S_005B21E0 { void G(bool a, bool b); };
struct G50_005B21E0 { char unknown_0x00[0x4]; G50S_005B21E0 sub; char unknown_0x05[0x187]; int v; void Stop(int a); };
#pragma code_seg(".text$005B21E0")
void G50_005B21E0::Stop(int a) { v = a; sub.G(a == 0, false); }
#pragma code_seg()

typedef unsigned int u32;
struct D48EA00 { int F(u32 m); };
#pragma code_seg(".text$0048EA00")
int D48EA00::F(u32 m) { if (m) { u32 bit = 1; for (int i = 0; i < 5; i++, bit <<= 1) { if (m & bit) return i; } } return 5; }
#pragma code_seg()

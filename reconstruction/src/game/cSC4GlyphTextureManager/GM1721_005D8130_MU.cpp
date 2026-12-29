typedef unsigned short u16_005D8130;
struct G97Sz_005D8130 { unsigned a, b; G97Sz_005D8130(unsigned x, unsigned y) : a(x), b(y) {} G97Sz_005D8130() {} };
struct G97_005D8130_005D8130 { char pad_u1[4]; u16_005D8130 w, h; G97Sz_005D8130 GetSize(); };
#pragma code_seg(".text$005D8130")
G97Sz_005D8130 G97_005D8130_005D8130::GetSize() { return G97Sz_005D8130(w, h); }
#pragma code_seg()

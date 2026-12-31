struct G13Base { G13Base(); virtual ~G13Base(); char unknown_0x04[0x24]; };
struct G13Sec { virtual void sv(); };
struct G13Ctl : G13Base, G13Sec { struct S { int a, b, c, d; S() : a(0), b(0), c(0), d(0) {} } m2c; G13Ctl(); virtual void sv(); virtual ~G13Ctl(); };
#pragma code_seg(".text$004B8690")
G13Ctl::G13Ctl() { *(int *)((char *)this + 0xc) = 0xabec6cfe; *(int *)((char *)this + 0x10) = 0x43401c71; }

#pragma code_seg()








//@@block 005C4DB0
struct Sub0c { char b[0xc]; void Ctor_00913603(); void Add_0091360F(unsigned id); };
struct Sub28 { char b[0x18]; void Ctor_0088FEDF(int n); };
struct C {
    int v0;
    int f4;
    char f8; char pad_0xad9[3];
    Sub0c s0c;
    struct T18 { int a, b, c; __forceinline void Z() { a = 0; b = 0; c = 0; } } f18;
    int f24;
    Sub28 s28;
    int f40;
    C();
};
extern char VT_00aa1648, VT_00aa1660;
#pragma code_seg(".text$005C4DB0")
C::C()
{
    v0 = (int)&VT_00aa1648;
    f4 = 0;
    f8 = 0;
    s0c.Ctor_00913603();
    v0 = (int)&VT_00aa1660;
    f18.Z();
    f24 = 0;
    s28.Ctor_0088FEDF(4);
    f40 = 0;
    s0c.Add_0091360F(0x0ba11ef8);
    s0c.Add_0091360F(0x4ba12ce5);
    s0c.Add_0091360F(0xaba12ce8);
    s0c.Add_0091360F(0x4ba6c540);
    s0c.Add_0091360F(0xabb17c0e);
    s0c.Add_0091360F(0x4bb151b8);
    s0c.Add_0091360F(0xabb151c8);
    s0c.Add_0091360F(0xebb151d7);
    s0c.Add_0091360F(0x4ba12cee);
    s0c.Add_0091360F(0x8ba12cf2);
    s0c.Add_0091360F(0xcba12cfa);
    s0c.Add_0091360F(0xeba12cfd);
    s0c.Add_0091360F(0x2ba12da6);
    s0c.Add_0091360F(0x8ba12d0f);
}
#pragma code_seg()





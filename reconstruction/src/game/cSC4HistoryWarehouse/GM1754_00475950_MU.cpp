struct In286_00475950 { int a, b; };
struct K286_00475950 { int h0, h1; In286_00475950 in; void Init(int a, int b, int c); void Init2(int a); void Fin(); };
struct P286_00475950 { virtual void d0_00475950(); virtual void d1_00475950(); virtual void d2_00475950(); virtual void d3_00475950(); virtual void d4_00475950(); virtual void d5_00475950(); virtual void d6_00475950(); virtual void d7_00475950(); virtual void d8_00475950(); virtual void vfn_0x24(); virtual void d10_00475950(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual int P34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual unsigned P5c(); };
struct Q286_00475950 { virtual void d0_00475950(); virtual void d1_00475950(); virtual void d2_00475950(); virtual void d3_00475950(); virtual void d4_00475950(); virtual void d5_00475950(); virtual void d6_00475950(); virtual P286_00475950* Q1c(); };
struct T286_00475950 { virtual void d0_00475950(); virtual void d1_00475950(); virtual void d2_00475950(); virtual void d3_00475950(); virtual void d4_00475950(); virtual void d5_00475950(); virtual void d6_00475950(); virtual void d7_00475950(); virtual void d8_00475950(); virtual void T24_00475950(unsigned a, In286_00475950* b, In286_00475950* c, int d); virtual void d10_00475950(); virtual void T2c_00475950(unsigned a, In286_00475950* b, In286_00475950* c); void VariableCoalesce(unsigned p); };
extern Q286_00475950* g286_b43d5c_00475950;
#pragma code_seg(".text$00475950")
void T286_00475950::VariableCoalesce(unsigned p)
{
    K286_00475950 o1;
    K286_00475950 B;
    K286_00475950 o2;
    K286_00475950 o3;
    K286_00475950 o4;
    K286_00475950 o5;
    P286_00475950* pp = g286_b43d5c_00475950->Q1c();
    unsigned m = pp->P5c();
    unsigned y = pp->P34();
    o1.Init(m > 1 ? m - 1 : 12, 1, m > 1 ? y : y - 1);
    o2.Init(1, 1, y - 10);
    o3.Init(1, 1, y - 50);
    o4.Init(1, 1, y - 100);
    o5.Init(1, 1, y - 500);
    B.Init2(0);
    T2c_00475950(p, &B.in, &o5.in);
    T24_00475950(p, &o5.in, &o4.in, 3);
    T24_00475950(p, &o4.in, &o3.in, 2);
    T24_00475950(p, &o3.in, &o2.in, 1);
    T24_00475950(p, &o2.in, &o1.in, 0);
    B.Fin();
    o5.Fin();
    o4.Fin();
    o3.Fin();
    o2.Fin();
    o1.Fin();
}
#pragma code_seg()



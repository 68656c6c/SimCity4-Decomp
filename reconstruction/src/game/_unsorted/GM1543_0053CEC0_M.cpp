#include <vector>
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


#pragma code_seg(".text$0053CEC0")
typedef std::vector<unsigned int> Z_53CEC0;
struct B0_53CEC0 { virtual void b0(); };
struct B1_53CEC0 { virtual void b1(); };
struct B2_53CEC0 { virtual void b2(); };
struct B3_53CEC0 { virtual void b3(); int m[4]; };
struct B4_53CEC0 { virtual void b4(); int m[5]; };
struct B5_53CEC0 { virtual void b5(); int m[0x9f]; };
struct cSC4Vehicle_53CEC0 : B0_53CEC0, B1_53CEC0, B2_53CEC0, B3_53CEC0, B4_53CEC0, B5_53CEC0 {
	cSC4Vehicle_53CEC0(unsigned int x, Z_53CEC0 z);   // 0x005628f0
};
struct I_53CEC0 { int v; I_53CEC0() : v(0x32) {} };
struct F_53CEC0 { float v; F_53CEC0(float f) : v(f) {} };
struct V_53CEC0 : cSC4Vehicle_53CEC0 {
	V_53CEC0();
	virtual void b0(); virtual void b1(); virtual void b2(); virtual void b3(); virtual void b4(); virtual void b5();
	I_53CEC0 f2b8;
	F_53CEC0 f2bc, f2c0;
};
V_53CEC0::V_53CEC0() : cSC4Vehicle_53CEC0(0, Z_53CEC0()), f2bc(48.0f), f2c0(10.0f)
{
}
#pragma code_seg()













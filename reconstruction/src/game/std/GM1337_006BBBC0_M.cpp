typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4LandfillDeveloper::Init (mac 000409b2, string) */

#include <vector>
struct E_006BBBC0 { virtual ~E_006BBBC0(); char unknown_0x04[0x1c]; };
struct I_006BBBC0 { virtual void a(); virtual void b(); virtual void Release(); };
struct P_006BBBC0 { I_006BBBC0 *p; ~P_006BBBC0() { if (p) p->Release(); } };
struct C_006BBBC0 {
  virtual ~C_006BBBC0();
  char unknown_0x04[0x18];
  std::vector<E_006BBBC0> v;
  char pad_0x28[0x44 - 0x28];
  P_006BBBC0 ptr;
};
#pragma code_seg(".text$006BBBC0")
C_006BBBC0::~C_006BBBC0()
{
}
#pragma code_seg()





#include <vector>
typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
extern unsigned char DAT_00000008;
extern unsigned char DAT_00b0dc14;
extern unsigned char DAT_00b0dc18;
extern unsigned char DAT_00b0dc19;
extern unsigned char DAT_00b0dc20;
extern unsigned char DAT_00b0dc34;
extern unsigned char DAT_00b43cc4;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b4e1ec;
extern unsigned char DAT_00b4e1f8;
extern unsigned char DAT_00b4e224;
extern unsigned char DAT_00b4e228;
extern unsigned char DAT_00b4e22c;
extern unsigned char DAT_00b4e230;
extern unsigned char DAT_00b4e234;
extern unsigned char DAT_00b4e238;
extern unsigned char DAT_00b4e258;
extern unsigned char DAT_00b4e25c;
extern unsigned char DAT_00b4e264;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00abaa38;
extern unsigned char PTR_FUN_00abaae0;
extern unsigned char PTR_FUN_00abab38;
extern unsigned char PTR_FUN_00abab50;
extern unsigned char PTR_FUN_00abab60;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;



























































































#pragma code_seg(".text$007CA180")
struct M_180 { virtual int s0(); virtual int s1(); virtual int s2(); virtual int s3(); virtual int s4(); virtual unsigned char *s5(); };
struct E_180 { M_180 *p; char flag; char unknown_0x05[0x2b]; };
class cSC43DRender_007CA180
{
public:
  bool IsModelInserted(M_180 *arg2);
  void Process();

  char unknown_0x000[0x1c4];
  std::vector<E_180> q;
};

bool cSC43DRender_007CA180::IsModelInserted(M_180 *arg2)
{
  unsigned char *r = arg2->s5();
  if (r == 0) {
    return false;
  }
  if ((r[6] & 0x10) != 0) {
    for (std::vector<E_180>::iterator it = q.begin(); it != q.end(); ++it) {
      if (it->p == arg2 && it->flag == 1) {
        return false;
      }
    }
    if (q.size() > 8) {
      Process();
    }
  }
  return true;
}










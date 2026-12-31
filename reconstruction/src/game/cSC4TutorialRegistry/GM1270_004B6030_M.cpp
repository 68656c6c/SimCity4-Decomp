//@@block 004B6030
#include <string>
#include "cRZString.h"
struct O4B6030 {
  int a, b, c, d; char e; cRZString str;
  O4B6030(const O4B6030 &s);
};
#pragma code_seg(".text$004B6030")
O4B6030::O4B6030(const O4B6030 &s) : a(s.a), b(s.b), c(s.c), d(s.d), e(s.e), str(s.str)
{
}
#pragma code_seg()









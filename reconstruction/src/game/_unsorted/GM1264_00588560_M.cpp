typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cGZWin::ChildMoveRelative (mac 0010cde6, vtable) */

struct M5 { int a[3]; void asg(const M5 *s); };
struct E5 { int a, b; M5 m1; M5 m2; int c, d; };
#pragma code_seg(".text$00588560")
E5 * FUN_00588560(E5 *src, E5 *end, E5 *dst)
{
  for (int n = end - src; n > 0; --n) {
    dst->a = src->a;
    dst->b = src->b;
    dst->m1.asg(&src->m1);
    dst->m2.asg(&src->m2);
    dst->c = src->c;
    dst->d = src->d;
    ++src; ++dst;
  }
  return dst;
}
#pragma code_seg()






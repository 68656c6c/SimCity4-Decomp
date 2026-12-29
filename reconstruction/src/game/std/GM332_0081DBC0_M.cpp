typedef unsigned int undefined4;
 typedef unsigned short wchar_t;
#define true 1
#define false 0
struct Sub_0081DBC0 { void M_004089b0(int a, int b, int c, int *d); };
struct T3_0081DBC0 { int a, b, c; };
struct C81_0081DBC0 {
  int vt; Sub_0081DBC0 s; int pad[2]; int f10; T3_0081DBC0 t;
  C81_0081DBC0(int *src, const T3_0081DBC0 *p3);
};
extern undefined4 PTR_FUN_00a80810[];
#pragma code_seg(".text$0081DBC0")
C81_0081DBC0::C81_0081DBC0(int *src, const T3_0081DBC0 *p3) {
  int i1;
  if (src != 0) { i1 = (int)src + 4; } else { i1 = 0; }
  s.M_004089b0(i1, 0, -1, (int *)&src);
  vt = (int)PTR_FUN_00a80810;
  f10 = 0;
  t = *p3;
}
#pragma code_seg()

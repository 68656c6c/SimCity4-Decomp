 typedef unsigned short wchar_t;
#define true 1
#define false 0
char FUN_004965f0(int a);
struct S91_00491A30 {
  bool M_00490C70(int a, int b, int c, int d);
  void M_00491230(int a, int b, int c);
  bool LoadPropModels(int a, int b, int c, int d);
};
#pragma code_seg(".text$00491A30")
bool S91_00491A30::LoadPropModels(int a, int b, int c, int d) {
  if (FUN_004965f0(a)) {
    if (M_00490C70(a, b, c, d)) { M_00491230(a, b, c); }
  }
  return true;
}
#pragma code_seg()

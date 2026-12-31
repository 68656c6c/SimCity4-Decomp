

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define D1 virtual void VP(d,__COUNTER__)();
#define D4 D1 D1 D1 D1
#define D16 D4 D4 D4 D4
struct C509 {
  D16 D16 D16 D4
  virtual bool s52(int,int,int,int,int,int,int);
  virtual char s53();
  D1 D1
  virtual char *s56();
  int pad[0x2c];
  int *b;
  int *e;
  bool F(int a2, int a3, int a4, int a5, int a6, int a7, int a8);
};
#pragma code_seg(".text$00509860")
bool C509::F(int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
  if (b != e) {
    do {
      char *p = s56();
      if (p != 0 && p[0x14] != 0) {
        return false;
      }
    } while (s53() && b != e);
  }
  return s52(a2, a3, a4, a5, a6, a7, a8);
}
#pragma code_seg()





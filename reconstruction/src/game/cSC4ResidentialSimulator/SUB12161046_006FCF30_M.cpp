typedef unsigned int uint;
typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
#define NAN(x) ((x)!=(x))
#define out(x,y) do{}while(0)
extern uint NAN;


#include <vector>
struct __declspec(novtable) IGridA {
  virtual int QueryInterface(int, int) = 0; virtual int AddRef() = 0; virtual int Release() = 0;
  virtual int Init() = 0; virtual int Shutdown() = 0; virtual int s5() = 0;
  virtual int SetType(int) = 0; virtual int s7() = 0; virtual int s8() = 0; virtual int SetSize(int) = 0;
};
struct GridBaseA { virtual int b0(); };
struct GridA : IGridA, GridBaseA {
  bool f8; int fc; int f10; int f14; int f18; int f1c[7]; std::vector<int> v38;
  GridA() : f8(false), fc(0), f10(0x49b9e60a), f18(0) {}
  virtual int QueryInterface(int, int); virtual int AddRef(); virtual int Release();
  virtual int Init(); virtual int Shutdown(); virtual int s5();
  virtual int SetType(int); virtual int s7(); virtual int s8(); virtual int SetSize(int);
  virtual int b0();
};
struct RS938a { int pad[0x1e]; int f78; void Avg(int a, int b, IGridA *c, int d, int e); void GetAverageEQGrid(IGridA **out, int a2, int a3); };
#pragma code_seg(".text$006FCF30")
void RS938a::GetAverageEQGrid(IGridA **out, int a2, int a3)
{
  IGridA *p = new GridA;
  *out = p;
  p->AddRef();
  (*out)->Init();
  (*out)->SetSize(f78);
  (*out)->SetType(0x69d5c351);
  Avg((int)this + 0x7c, (int)this + 0x48, *out, a2, a3);
}
#pragma code_seg()

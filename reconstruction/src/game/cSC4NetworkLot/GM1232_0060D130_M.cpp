typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


struct G1232R_0060D130 { virtual void a(); virtual void b(); virtual void Release(); };
struct G1232P_0060D130 { G1232R_0060D130 *p; ~G1232P_0060D130() { if (p) p->Release(); } };
struct G1232N_0060D130 {
  virtual void v0();
  G1232P_0060D130 a4;
  G1232P_0060D130 a8;
  ~G1232N_0060D130() {}
  G1232N_0060D130 *Del(unsigned f);
};
#pragma code_seg(".text$0060D130")
G1232N_0060D130 *G1232N_0060D130::Del(unsigned f)
{
  this->G1232N_0060D130::~G1232N_0060D130();
  if (f & 1) {
    operator delete(this);
  }
  return this;
}
#pragma code_seg()






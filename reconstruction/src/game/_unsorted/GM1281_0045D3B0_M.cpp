typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cGZWinLuaScriptView::GetScriptNameList (mac 00455524, fp) */

struct G1281S_D3B0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
  virtual void ReadU32(unsigned int *v); };
struct G1281D_D3B0 { int vp; unsigned int m4; bool M(G1281S_D3B0 *s); };
#pragma code_seg(".text$0045D3B0")
bool G1281D_D3B0::M(G1281S_D3B0 *s)
{
  unsigned int v;
  s->ReadU32(&v);
  if (v != 0) return false;
  s->ReadU32(&m4);
  return true;
}
#pragma code_seg()



















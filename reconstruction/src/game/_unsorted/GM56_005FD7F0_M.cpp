struct G56I_005FD7F0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void V6(int a); };
struct G56D_005FD7F0 { int vp; G56I_005FD7F0 o; bool SetPropertyValue(int a); };
#pragma code_seg(".text$005FD7F0")
bool G56D_005FD7F0::SetPropertyValue(int a) { o.V6(a); return true; }
#pragma code_seg()

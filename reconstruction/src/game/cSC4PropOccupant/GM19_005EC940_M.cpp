struct G19P { unsigned p0, f4, f8; };
struct G19X {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual bool v5();
  void Cb(); bool Init();
  int Fa(G19P* p, unsigned a);
};
#pragma code_seg(".text$005EC940")
bool G19X::Init() { if (!v5()) Cb(); return true; }
#pragma code_seg()

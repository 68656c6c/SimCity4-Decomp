struct G97R_0048C940 { virtual void v0(); virtual unsigned AddRef(); virtual unsigned Release(); };
struct G97_0048C940 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual unsigned AddRef(); bool QueryInterface(unsigned id, void **out); };
#pragma code_seg(".text$0048C940")
bool G97_0048C940::QueryInterface(unsigned id, void **out)
{
    switch (id) { case 1: *out = this; ((G97R_0048C940*)this)->AddRef(); return true; }
    return false;
}
#pragma code_seg()

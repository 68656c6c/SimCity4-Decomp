struct G97R_005E2A80 { virtual void v0(); virtual unsigned AddRef(); virtual unsigned Release(); };
struct G97_005E2A80 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual bool V5(); char pad_0x4[0x38-4]; G97R_005E2A80 *r; bool Shutdown(); void F5e8980(); };
#pragma code_seg(".text$005E2A80")
bool G97_005E2A80::Shutdown()
{
    if (V5()) {
        if (r) { G97R_005E2A80 *t = r; r = 0; t->Release(); }
        F5e8980();
    }
    return true;
}
#pragma code_seg()

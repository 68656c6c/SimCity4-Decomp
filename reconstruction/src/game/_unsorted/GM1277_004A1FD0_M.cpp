

struct gm1277_P_4A1 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void *B(int a, int b, int c); };
struct gm1277_S_4A1 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
  virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
  virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
  virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
  virtual bool C(int a, void *o);
  char unknown_0x04[0x1c]; gm1277_P_4A1 *p20;
  bool GetLotProps(int a, int b, int c);
};
#pragma code_seg(".text$004A1FD0")
bool gm1277_S_4A1::GetLotProps(int a, int b, int c)
{
    if (p20) {
        void *o = p20->B(b, c, 0);
        if (o)
            return C(a, o);
    }
    return false;
}
#pragma code_seg()





//@@block 006CF180

























































































































struct gm1304_J_6CF180 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual int *Find(int a, int b);
};
struct gm1304_I_6CF180 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
  virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
  virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
  virtual gm1304_J_6CF180 *Get();
};
extern gm1304_I_6CF180 *gm1304_g_b43c94;
struct gm1304_T_6CF180 { char pad_0xad[0x30]; int a, b; int GetCityOnOtherSideOfConnection(); };
#pragma code_seg(".text$006CF180")
int gm1304_T_6CF180::GetCityOnOtherSideOfConnection()
{
  gm1304_J_6CF180 *j = gm1304_g_b43c94->Get();
  if (j) {
    int *r = j->Find(a, b);
    if (r)
      return *r;
  }
  return 0;
}


















































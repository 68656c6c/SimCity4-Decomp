typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;
unsigned int  FUN_004e2c20(...);

/* mac: cWinSC4App::cWinSC4App (mac 00495d74, fp) */

struct gm1277_I_4E2 {
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual bool A(); virtual void v16(); virtual bool B();
};
extern gm1277_I_4E2 *gm1277_g_b43d5c;
#pragma code_seg(".text$004E2C20")
unsigned int  FUN_004e2c20()
{
  gm1277_I_4E2 *p = gm1277_g_b43d5c;
  if (p->A() && !p->B())
    return 1;
  return 0;
}
#pragma code_seg()





#include "SC4ViewUtilities.h"

struct G41P { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();  virtual bool v9(); };
struct G41R { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();  virtual int v27(); };
extern G41P *DAT_00B43DDC; extern G41R *DAT_00B43D5C; extern SC4ViewUtilities *DAT_00B43DD8;
#pragma code_seg(".text$004E2AB0")
bool G41_004E2AB0() { return !DAT_00B43DDC->v9(); }
#pragma code_seg(".text$004E2C70")
bool G41_004E2C70() { return DAT_00B43D5C->v27() == 1; }
#pragma code_seg(".text$004E2B60")
bool G41_004E2B60() { int a, b; DAT_00B43DD8->GetZoomAndRotation(a, b); return a == 1; }
#pragma code_seg()

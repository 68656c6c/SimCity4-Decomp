struct G290X_0058E800 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
  virtual int v8(int a); virtual void v9(); virtual void va(); virtual void vb(); virtual void vc(); virtual void vd(); virtual void ve();
  virtual void vf(int a); virtual void v10(); virtual void v11(); virtual G290X_0058E800 *v12(int a); };
G290X_0058E800 *FUN_00602160();
struct G290S_0058E800;
void __fastcall FUN_0058dd30(G290S_0058E800 *);
struct G290S_0058E800 { char unknown_0x00[0xdbc]; int f_dbc; int f_dc0; void SetSnowlineState(char flag); };
#pragma code_seg(".text$0058E800")
void G290S_0058E800::SetSnowlineState(char flag)
{
    G290X_0058E800 *o = FUN_00602160();
    if (o) {
        G290X_0058E800 *p = o->v12(0);
        if (flag) {
            if (f_dbc == -1) f_dbc = p->v8(0x7f94207);
            f_dc0 = 0;
            FUN_0058dd30(this);
            return;
        }
        if (f_dbc != -1) {
            p->vf(f_dbc);
            f_dbc = -1;
        }
    }
}
#pragma code_seg()

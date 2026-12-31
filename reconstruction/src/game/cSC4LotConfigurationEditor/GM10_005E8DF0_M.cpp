struct Sub { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(int a); };
int __cdecl Fn933015(void* p, int a);
struct H7 { char unknown_0x00[8]; Sub s; void* m0c; int Shutdown(); };
#pragma code_seg(".text$005E8DF0")
int H7::Shutdown() { int r = Fn933015(&m0c, -1); if (r) return r; m0c = 0; s.v22(1); return 0; }
#pragma code_seg()

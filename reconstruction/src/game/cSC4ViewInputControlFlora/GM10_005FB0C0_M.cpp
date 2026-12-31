struct Obj68 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(int a); };
struct H4 { char unknown_0x00[0x1c]; Obj68* o; void Dtor(); };
#pragma code_seg(".text$005FB0C0")
void H4::Dtor() { if (o) o->vfn_0x68(0); }
#pragma code_seg()

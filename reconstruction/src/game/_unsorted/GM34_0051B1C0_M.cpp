typedef unsigned int u32;
struct B51B1C0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void V4(); char p[0x14-4]; u32 rc; void Cl(); u32 Release(); };
#pragma code_seg(".text$0051B1C0")
u32 B51B1C0::Release() { if (rc > 1) return --rc; V4(); Cl(); operator delete(this); return 0; }
#pragma code_seg()

struct Cb { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14();
 virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual bool vfn_0x30(int a); virtual bool vfn_0x34(int a);
 virtual bool vfn_0x38(int a); virtual bool vfn_0x3c(int a); virtual bool vfn_0x40(int a); virtual bool vfn_0x44(int a); virtual bool vfn_0x48(int a); virtual bool vfn_0x4c(int a); virtual bool vfn_0x50(int a); virtual bool vfn_0x54(int a); virtual bool vfn_0x58(int a); virtual bool vfn_0x5c(int a); virtual bool vfn_0x60(int a); virtual bool vfn_0x64(int a); virtual bool vfn_0x68(int a); virtual bool vfn_0x6c(int a);  virtual bool vfn_0x70(int a); virtual bool vfn_0x74(int a); virtual bool vfn_0x78(int a); };
struct G2 { char unknown_0x00[0x18]; int p18; char unknown_0x1c[4]; Cb* p20; bool f(); };
#pragma code_seg(".text$005FB150")
bool G2::f() { if (p18) return p20->vfn_0x78(p18); return false; }
#pragma code_seg()

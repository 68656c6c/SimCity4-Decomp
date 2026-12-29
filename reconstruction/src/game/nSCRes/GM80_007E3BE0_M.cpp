struct G80P_007E3BE0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
  virtual int Get(); };
struct cSimpleCommandT { virtual void x0(); virtual void x1(); virtual void x2(); virtual void Parse(void *a, int v);
  void Parse_007E3BE0(void *a, G80P_007E3BE0 *p); };
#pragma code_seg(".text$007E3BE0")
void cSimpleCommandT::Parse_007E3BE0(void *a, G80P_007E3BE0 *p)
{
    Parse(a, p->Get());
}
#pragma code_seg()

struct G20Svc { virtual void d1_a(); virtual void d2_a(); virtual void d3_a(); virtual void d4_a(); virtual void d5_a(); virtual void d6_a(); virtual void d7_a();  virtual void vfn_0x1c(int x); virtual void d1_b(); virtual void d2_b(); virtual void d3_b(); virtual void d4_b(); virtual void d5_b(); virtual void d6_b(); virtual void d7_b(); virtual void d8_b(); virtual void d9_b(); virtual void d10_b();  virtual char vfn_0x48(); };
struct G20Sys { bool SetID(G20Svc *s); };
#pragma code_seg(".text$005E97C0")
bool G20Sys::SetID(G20Svc *s)
{
	s->vfn_0x1c(3);
	return !s->vfn_0x48();
}
#pragma code_seg()

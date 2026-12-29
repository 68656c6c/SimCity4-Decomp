struct G19Sub { unsigned a, b; unsigned F(unsigned a, unsigned b); };
struct cSCPropertyHolder_005FF3C0 { unsigned p0, p4; G19Sub s; unsigned RemoveAllProperties(int); };
#pragma code_seg(".text$005FF3C0")
unsigned cSCPropertyHolder_005FF3C0::RemoveAllProperties(int) { G19Sub* q = &s; return q->F(q->a, q->b); }
#pragma code_seg()

//@@block 0060AC80
void __cdecl Free_0090CF63_0060AC80(void*);
void __cdecl Del_005E5620_0060AC80(void*);
struct I0_60A_0060AC80 { virtual void a0_0060AC80(); };
struct B_60A_0060AC80 { virtual void b0_0060AC80(); int f8; ~B_60A_0060AC80(); };
struct RP_60A_0060AC80 { void *p; ~RP_60A_0060AC80() { if (p) Free_0090CF63_0060AC80(p); } };
struct S309_0060AC80 : I0_60A_0060AC80, B_60A_0060AC80 { RP_60A_0060AC80 fc; virtual void a0_0060AC80(); virtual void b0_0060AC80(); ~S309_0060AC80() {} S309_0060AC80* D(unsigned char f); };
#pragma code_seg(".text$0060AC80")
S309_0060AC80* S309_0060AC80::D(unsigned char f)
{
	this->S309_0060AC80::~S309_0060AC80();
	if (f & 1) Del_005E5620_0060AC80(this);
	return this;
}
#pragma code_seg()





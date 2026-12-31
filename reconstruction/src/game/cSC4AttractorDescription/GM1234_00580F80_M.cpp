void RZSTLFree(void *block);
struct I0_580 { virtual void a0(); };
struct B_580 { virtual void b0(); int f8; ~B_580(); };
struct RP_580 { void *p; ~RP_580() { if (p) RZSTLFree(p); } };
struct S309 : I0_580, B_580 { RP_580 fc; virtual void a0(); virtual void b0(); ~S309() {} S309* D(unsigned char f); };
#pragma code_seg(".text$00580F80")
S309* S309::D(unsigned char f)
{
	this->S309::~S309();
	if (f & 1) operator delete(this);
	return this;
}
#pragma code_seg()





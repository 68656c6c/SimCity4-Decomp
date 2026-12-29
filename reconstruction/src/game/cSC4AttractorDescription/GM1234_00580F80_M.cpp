//@@block 00580F80
void __cdecl Free_0090CF63(void*);
void __cdecl Del_005E5620(void*);
struct I0_580 { virtual void a0(); };
struct B_580 { virtual void b0(); int f8; ~B_580(); };
struct RP_580 { void *p; ~RP_580() { if (p) Free_0090CF63(p); } };
struct S309 : I0_580, B_580 { RP_580 fc; virtual void a0(); virtual void b0(); ~S309() {} S309* D(unsigned char f); };
#pragma code_seg(".text$00580F80")
S309* S309::D(unsigned char f)
{
	this->S309::~S309();
	if (f & 1) Del_005E5620(this);
	return this;
}
#pragma code_seg()





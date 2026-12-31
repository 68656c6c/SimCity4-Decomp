void *RZSTLAlloc(unsigned size);
struct G363E1_005C8960 { int a,b,c; void Ctor_005c8510(const G363E1_005C8960 *s); };
struct G363E2_005C8960 { int a,b,c; void Ctor_005c8510(const G363E2_005C8960 *s); };
struct G363Nd_005C8960 { char unknown_0x00[0x10]; unsigned key; char body[24]; };
#pragma code_seg(".text$005C8960")
G363Nd_005C8960 *__stdcall FUN_005C8960(unsigned *p)
{
	G363Nd_005C8960 *n = (G363Nd_005C8960 *)RZSTLAlloc(44);
	unsigned *d = &n->key;
	if (d) {
		*d = *p;
		const char *se = (const char *)p + 4;
		char *de = (char *)d + 4;
		((G363E1_005C8960 *)de)->Ctor_005c8510((const G363E1_005C8960 *)se);
		((G363E2_005C8960 *)(de + 12))->Ctor_005c8510((const G363E2_005C8960 *)(se + 12));
	}
	return n;
}
#pragma code_seg()

struct S64_0064F0F0 { char unknown_0x00[0x384]; unsigned a; unsigned b; char unknown_0x38c[0x20]; int c; float d; int F(); };
#pragma code_seg(".text$0064F0F0")
int S64_0064F0F0::F() {
	unsigned n = b;
	if (n > 1) return (int)((float)a * d) + c * n;
	return 0;
}
#pragma code_seg()

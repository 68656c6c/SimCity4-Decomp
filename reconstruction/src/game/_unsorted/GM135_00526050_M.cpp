struct G135R_00526050 { virtual void d0(); virtual void d1(); virtual void Release(); };
struct G135N_00526050 { G135N_00526050 *next; G135R_00526050 *p; };
void RZSTLFree(void *block);
struct G135C_00526050 {
	int pad;
	G135N_00526050 **b; G135N_00526050 **e;
	int pad2;
	unsigned cnt;
	void F();
};
#pragma code_seg(".text$00526050")
void G135C_00526050::F()
{
	for (unsigned i = 0; i < (unsigned)(e - b); i++) {
		G135N_00526050 *n = b[i];
		while (n) {
			G135N_00526050 *nx = n->next;
			G135R_00526050 *p = n->p;
			if (p) p->Release();
			RZSTLFree(n);
			n = nx;
		}
		b[i] = 0;
	}
	cnt = 0;
}
#pragma code_seg()

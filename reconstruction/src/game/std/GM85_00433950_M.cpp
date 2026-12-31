inline void *operator new(unsigned, void *p) { return p; }
void *RZSTLAlloc(unsigned size);
struct G85R_00433950 { virtual void d0(); virtual void d1(); virtual void Rel(); };
struct G85T_00433950 {
	G85R_00433950 *p; char unknown_0x04[36];
	G85T_00433950(const G85T_00433950 &o);
	~G85T_00433950() { if (p) p->Rel(); }
};
struct G85_00433950 {
	char unknown_0x00[0x10]; G85T_00433950 *cur, *first, *last; G85T_00433950 ***fin; G85T_00433950 ***mstart; unsigned msize;
	void Grow_008EC5B0(unsigned n, int b);
	void M(const G85T_00433950 &v);
};
#pragma code_seg(".text$00433950")
void G85_00433950::M(const G85T_00433950 &v)
{
	G85T_00433950 t(v);
	if (msize - (fin - mstart) < 2)
		Grow_008EC5B0(1, 0);
	fin[1] = (G85T_00433950 **)RZSTLAlloc(0x78);
	if (cur) new (cur) G85T_00433950(t);
	G85T_00433950 ***n = fin + 1;
	fin = n;
	first = (G85T_00433950 *)*n;
	last = first + 3;
	cur = first;
}
#pragma code_seg()

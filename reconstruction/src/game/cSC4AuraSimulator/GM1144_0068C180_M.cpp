struct P16 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct Src16 { virtual void QI(int, P16**); };
struct Svc16 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int Do(P16*, P16*, int, int, int);
	virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual int Get24(P16*);
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
	virtual int Get54();
};
#pragma code_seg(".text$0068C180")
int FUN_0068c180(Src16* a1, int a2, Src16* a3, int a4, int a5, Svc16* s)
{
	if (a1 == 0 || s == 0) return 0;
	int id = s->Get54();
	P16* l = 0;
	P16* m = 0;
	a1->QI(1, &l);
	if (a3 != 0) {
		if (m != 0) {
			P16* t = m;
			m = 0;
			t->Release();
		}
		a3->QI(1, &m);
		id = s->Get24(m);
	}
	if (id != 0) {
		int r = s->Do(l, (P16*)a2, id, a4, a5);
		if (m) m->Release();
		if (l) l->Release();
		return r;
	}
	if (m) m->Release();
	if (l) l->Release();
	return 0;
}
#pragma code_seg()









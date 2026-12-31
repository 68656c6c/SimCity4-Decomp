struct R_00584050 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct P_00584050 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Fn5(int a, R_00584050 **o); };
struct Svc_00584050 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(void *id, unsigned k, P_00584050 **out, int x, int y); };
extern Svc_00584050 *DAT_00b43ca8;
struct S_00584050 {
	char unknown_0x00[0x8c];
	R_00584050 *m;
	void F(void *a);
};
#pragma code_seg(".text$00584050")
void S_00584050::F(void *a)
{
	unsigned id[3];
	P_00584050 *p;
	if (!a)
		return;
	id[0] = 0x5ad0e817; id[1] = 0xbadb57f1; id[2] = (unsigned)a;
	p = 0;
	if (DAT_00b43ca8->Get(id, 0x9ad0e7e3, &p, 0, 0)) {
		P_00584050 *pp = p;
		R_00584050 *t = m;
		if (t) {
			m = 0;
			t->Release();
		}
		pp->Fn5(0, &m);
	}
	if (p)
		p->Release();
}
#pragma code_seg()


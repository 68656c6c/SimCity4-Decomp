struct R_005AB0F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct P_005AB0F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void Fn6(int a, R_005AB0F0 **o); };
struct Svc_005AB0F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Get(void *id, unsigned k, P_005AB0F0 **out, int x, int y); };
extern Svc_005AB0F0 *DAT_00b43ca8;
struct S_005AB0F0 {
	char unknown_0x00[0x254];
	R_005AB0F0 *m;
	void F_005AAE80(R_005AB0F0 *r);
	void F(void *a);
};
#pragma code_seg(".text$005AB0F0")
void S_005AB0F0::F(void *a)
{
	unsigned id[3];
	P_005AB0F0 *p;
	if (!a)
		return;
	id[0] = 0x5ad0e817; id[1] = 0xbadb57f1; id[2] = (unsigned)a;
	p = 0;
	if (DAT_00b43ca8->Get(id, 0x9ad0e7e3, &p, 0, 0)) {
		P_005AB0F0 *pp = p;
		R_005AB0F0 *t = m;
		if (t) {
			m = 0;
			t->Release();
		}
		pp->Fn6(0, &m);
		F_005AAE80(m);
	}
	if (p)
		p->Release();
}
#pragma code_seg()


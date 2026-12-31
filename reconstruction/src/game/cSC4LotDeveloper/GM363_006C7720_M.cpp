#define D2(n) virtual void n##0(); virtual void n##1();
#define D4(n) D2(n##a) D2(n##b)
#define D8(n) D4(n##a) D4(n##b)
struct G363U_006C7720 { virtual void s0(); virtual void s1(); virtual void Release(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual unsigned Flags(); };
struct G363N_006C7720 { G363N_006C7720 *next; G363N_006C7720 *prev; G363U_006C7720 *v; };
struct G363Svc_006C7720 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void b0(); virtual int En(G363U_006C7720 *u, G363N_006C7720 **h, int fl); };
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct G363S_006C7720 {
	D8(a) D8(b) D8(c) D8(d) D8(e) D8(f) D8(g) D4(h) virtual void i0();
	virtual void V61(G363U_006C7720 *u);
	char pad_0x4[0x24 - 4];
	G363Svc_006C7720 *svc;
	void F(G363U_006C7720 *x);
};
#pragma code_seg(".text$006C7720")
void G363S_006C7720::F(G363U_006C7720 *x)
{
	G363N_006C7720 *head = 0;
	G363N_006C7720 *h = (G363N_006C7720 *)RZSTLAlloc(0xc);
	h->next = h;
	h->prev = h;
	head = h;
	if (svc->En(x, &head, 0xf)) {
		for (G363N_006C7720 *n = head->next; n != head; n = n->next) {
			G363U_006C7720 *o = n->v;
			if (o->Flags() & 3)
				V61(o);
		}
	}
	G363N_006C7720 *n = head->next;
	while (n != head) {
		G363N_006C7720 *cur = n;
		n = n->next;
		G363U_006C7720 *u = cur->v;
		if (u)
			u->Release();
		RZSTLFree(cur);
	}
	head->next = head;
	head->prev = head;
	RZSTLFree(head);
}
#pragma code_seg()

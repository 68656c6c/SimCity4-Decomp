struct G363U_0072CAE0 { virtual void s0_0072CAE0(); virtual void s1(); virtual void Release(); };
struct G363N_0072CAE0 { G363N_0072CAE0 *next; G363N_0072CAE0 *prev; G363U_0072CAE0 *v; };
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct G363E_0072CAE0 {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void d0_0072CAE0();
	virtual int En_0072CAE0(G363N_0072CAE0 **h, unsigned a, unsigned b, unsigned c, unsigned d, unsigned z);
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void R_0072CAE0(G363U_0072CAE0 *u);
	void F(unsigned a, unsigned b, unsigned c, unsigned d);
};
#pragma code_seg(".text$0072CAE0")
void G363E_0072CAE0::F(unsigned a, unsigned b, unsigned c, unsigned d)
{
    G363N_0072CAE0 *head = 0;
    G363N_0072CAE0 *h = (G363N_0072CAE0 *)RZSTLAlloc(0xc);
    h->next = h;
    h->prev = h;
    head = h;
    if (En_0072CAE0(&head, a, b, c, d, 0))
    {
        G363N_0072CAE0 * c_17;
        c_17 = head;
        for (G363N_0072CAE0 *n = c_17->next; n != c_17; n = n->next)
        {
            R_0072CAE0(n->v);
        }
    }
    G363N_0072CAE0 *n = head->next;
    while (n != head)
    {
        G363N_0072CAE0 *cur = n;
        n = n->next;
        G363U_0072CAE0 * c_158 = cur->v;
        if (c_158)
        {
            c_158->Release();
        }
        RZSTLFree(cur);
    }
    head->next = head;
    head->prev = head;
    RZSTLFree(head);
}
#pragma code_seg()

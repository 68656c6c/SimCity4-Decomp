//@@block 0079DBB0
struct G115I_0079DBB0_0079DBB0 { virtual void v0_0079DBB0(); virtual void v1_0079DBB0(); virtual void v2_0079DBB0(); virtual void v3(); virtual void v4(); virtual void v5_0079DBB0(); virtual void v6_0079DBB0(); virtual void v7_0079DBB0(); virtual void v8_0079DBB0(); virtual void v9_0079DBB0(); virtual void v10_0079DBB0(); virtual void v11_0079DBB0(); virtual void v12_0079DBB0(); virtual void v13_0079DBB0(); virtual void v14_0079DBB0(); virtual void v15_0079DBB0(); virtual void v16_0079DBB0();  virtual void Update(void *p); };
struct G115P_0079DBB0_0079DBB0 { char *a; char *b; void Assign_00408A70(char const *f, char const *l, char *t); };
struct G115S_0079DBB0_0079DBB0 { int pad; G115P_0079DBB0_0079DBB0 end; };
struct G115N_0079DBB0_0079DBB0 { int pad; G115P_0079DBB0_0079DBB0 val; };
struct G115C_0079DBB0_0079DBB0 {
	char pad_u1[0xd8]; G115I_0079DBB0_0079DBB0 *iface; G115S_0079DBB0_0079DBB0 sub;
	void SetInitialDirectory(G115N_0079DBB0_0079DBB0 *n);
};
#pragma code_seg(".text$0079DBB0")
void G115C_0079DBB0_0079DBB0::SetInitialDirectory(G115N_0079DBB0_0079DBB0 *n)
{
    G115S_0079DBB0_0079DBB0 *s = &sub;
    G115P_0079DBB0_0079DBB0 *p;
    p = n ? &n->val : 0;
    if (p != &s->end)
    {
        s->end.Assign_00408A70(p->a, p->b, (char *)&n);
    }
    if (iface)
    {
        iface->Update(s);
    }
}
#pragma code_seg()




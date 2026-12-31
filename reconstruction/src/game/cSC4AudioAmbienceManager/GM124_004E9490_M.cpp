struct G124Q_004E9490 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual unsigned Id(); };
struct G124P_004E9490 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual G124Q_004E9490 *Get(); };
struct G124C_004E9490 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40();
    virtual void Set(unsigned id);
};
struct G124N_004E9490 { G124N_004E9490 *next; G124N_004E9490 *prev; G124C_004E9490 *val; };
struct G124_004E9490 {
    char unknown_0x00[0x2c]; G124N_004E9490 *head;
    void Run(G124P_004E9490 *p);
};
#pragma code_seg(".text$004E9490")
void G124_004E9490::Run(G124P_004E9490 *p)
{
    if (p) {
        G124N_004E9490 *h = head;
        for (G124N_004E9490 *n = h->next; n != h; n = n->next)
        { G124Q_004E9490 *q = p->Get(); G124C_004E9490 *c = n->val; c->Set(q->Id()); }
    }
}
#pragma code_seg()

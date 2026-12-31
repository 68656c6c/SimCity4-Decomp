struct G120_I_004A21A0 { virtual void a0(); virtual void a1(); virtual void Rel(); };
struct G120_P_004A21A0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ae(); virtual void af(); virtual void ag(); virtual void ah();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void be(); virtual void bf(); virtual void bg(); virtual void bh();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void ce(); virtual void cf(); virtual void cg(); virtual void ch();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void de(); virtual void df(); virtual void dg(); virtual void dh();
    virtual void z0();
    virtual bool Q(G120_I_004A21A0 **out, unsigned a, unsigned b, unsigned iid);
};
struct G120_C_004A21A0 {
    virtual void aa(); virtual void ab(); virtual void ac(); virtual void ad();
    virtual void ae(); virtual void af(); virtual void ag(); virtual void ah();
    virtual void ba(); virtual void bb(); virtual void bc(); virtual void bd();
    virtual void be(); virtual void bf(); virtual void bg(); virtual void bh();
    virtual void ca(); virtual void cb(); virtual void cc(); virtual void cd();
    virtual void ce(); virtual void cf(); virtual void cg(); virtual void ch();
    virtual void da(); virtual void db(); virtual void dc(); virtual void dd();
    virtual void de(); virtual void df(); virtual void dg(); virtual void dh();
    virtual void z0(); virtual void z1(); virtual void z2(); virtual void z3(); virtual void z4(); virtual void z5();
    virtual bool V(G120_I_004A21A0 *i);
    int pad[4];
    G120_P_004A21A0 *p;
    bool F(unsigned a, G120_I_004A21A0 *b);
};
#pragma code_seg(".text$004A21A0")
bool G120_C_004A21A0::F(unsigned a, G120_I_004A21A0 *b)
{
    bool r = false;
    if (p) {
        if (p->Q(&b, a, (unsigned)b, 0x278128a0)) {
            r = V(b);
            b->Rel();
        }
    }
    return r;
}
#pragma code_seg()

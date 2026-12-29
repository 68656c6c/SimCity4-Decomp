//@@block 006F7A10

#pragma code_seg(".text$006F7A10")
struct G1258I_006F7A10 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9();
    virtual unsigned S28();
};
struct cSC4ResidentialSimulator_006F7A10 {
    char pad_0xad[0x48];
    char f48[0x40];
    G1258I_006F7A10 *g;
    float GetCellHQ(unsigned a, unsigned b);
    float Q_006F6FC0(void *x, void *y, unsigned c, unsigned d);
};
float cSC4ResidentialSimulator_006F7A10::GetCellHQ(unsigned a, unsigned b)
{
    return Q_006F6FC0(&g, f48, a / g->S28(), b / g->S28());
}
#pragma code_seg()





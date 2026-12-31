















#include <list>
struct Grp_555B10_00555B10 { char unknown_0x00[0x50]; std::list<int> l; };
struct Base_555B10_00555B10 {
    virtual void aA0(); virtual void aA1(); virtual void aA2(); virtual void aA3();
    virtual void aB0(); virtual void aB1(); virtual void aB2(); virtual void aB3();
    virtual void aC0(); virtual void aC1(); virtual void aC2(); virtual void aC3();
    virtual void aD0(); virtual void aD1(); virtual void aD2(); virtual void aD3();
    virtual void bA0(); virtual void bA1(); virtual void bA2(); virtual void bA3();
    virtual void bB0(); virtual void bB1(); virtual void bB2(); virtual void bB3();
    virtual void bC0(); virtual void bC1(); virtual void bC2(); virtual void bC3();
    virtual void bD0(); virtual void bD1(); virtual void bD2(); virtual void bD3();
    virtual void cA0(); virtual void cA1(); virtual void cA2(); virtual void cA3();
    virtual void cB0(); virtual void cB1(); virtual void cB2(); virtual void cB3();
    virtual void cC0(); virtual void cC1(); virtual void cC2(); virtual void cC3();
    virtual void cD0(); virtual void cD1(); virtual void cD2(); virtual void cD3();
    virtual void dA0(); virtual void dA1(); virtual void dA2(); virtual void dA3();
    virtual void dB0(); virtual void dB1(); virtual void dB2(); virtual void dB3();
    virtual void dC0(); virtual void dC1(); virtual void dC2(); virtual void dC3();
    virtual void dD0(); virtual void dD1(); virtual void dD2(); virtual void dD3();
    virtual void eA0(); virtual void eA1(); virtual void eA2(); virtual void eA3();
    virtual void eB0(); virtual void eB1(); virtual void eB2(); virtual void eB3();
    virtual void eC0(); virtual void eC1(); virtual void eC2(); virtual void eC3();
    virtual void eD0(); virtual void eD1(); virtual void eD2(); virtual void eD3();
    virtual void fA0(); virtual void fA1(); virtual void fA2(); virtual void fA3();
    virtual void fB0(); virtual void fB1(); virtual void fB2(); virtual void fB3();
    virtual void fC0(); virtual void fC1(); virtual void fC2(); virtual void fC3();
    virtual void fD0(); virtual void fD1(); virtual void fD2(); virtual void fD3();
    virtual void gA0(); virtual void gA1(); virtual void gA2(); virtual void gA3();
    virtual void gB0(); virtual void gB1(); virtual void gB2(); virtual void gB3();
    virtual void gC0(); virtual void gC1(); virtual void gC2(); virtual void gC3();
    virtual void gD0(); virtual void gD1(); virtual void gD2(); virtual void gD3();
    virtual void hA0(); virtual void hA1(); virtual void hA2(); virtual void hA3();
    virtual void hB0(); virtual void hB1(); virtual void hB2(); virtual void hB3();
    virtual void hC0(); virtual void hC1(); virtual void hC2(); virtual void hC3();
    virtual void hD0(); virtual void hD1(); virtual void hD2(); virtual void hD3();
    virtual void iA0(); virtual void iA1(); virtual void iA2(); virtual void iA3();
    virtual void iB0(); virtual void iB1(); virtual void iB2(); virtual void iB3();
    virtual void iC0(); virtual void iC1(); virtual void iC2(); virtual void iC3();
    virtual void iD0(); virtual void iD1(); virtual void iD2(); virtual void iD3();
    virtual void jA0(); virtual void jA1(); virtual void jA2(); virtual void jA3();
    virtual void jB0(); virtual void jB1(); virtual void jB2(); virtual void jB3();
    virtual void jC0(); virtual void jC1(); virtual void jC2(); virtual void jC3();
    virtual void jD0(); virtual void jD1(); virtual void jD2(); virtual void jD3();
    virtual void kA0(); virtual void kA1(); virtual void kA2(); virtual void kA3();
    virtual void kB0(); virtual void kB1(); virtual void kB2(); virtual void kB3();
    virtual void kC0(); virtual void kC1(); virtual void kC2(); virtual void kC3();
    virtual void kD0(); virtual void kD1(); virtual void kD2(); virtual void kD3();
    virtual void lA0(); virtual void lA1(); virtual void lA2(); virtual void lA3();
    virtual void lB0(); virtual void lB1(); virtual void lB2(); virtual void lB3();
    virtual void lC0(); virtual void lC1(); virtual void lC2(); virtual void lC3();
    virtual void lD0(); virtual void lD1(); virtual void lD2(); virtual void lD3();
    virtual void Add(int v);
    void SetAutomataGroup_50F140(Grp_555B10_00555B10 *g);
};
struct Veh_555B10_00555B10 : Base_555B10_00555B10 {
    void SetAutomataGroup(Grp_555B10_00555B10 *g);
};
#pragma code_seg(".text$00555B10")
void Veh_555B10_00555B10::SetAutomataGroup(Grp_555B10_00555B10 *g)
{
    Base_555B10_00555B10::SetAutomataGroup_50F140(g);
    if (g && !g->l.empty()) {
        for (std::list<int>::iterator it = g->l.begin(); it != g->l.end(); ++it)
            Add(*it);
    }
}
















































































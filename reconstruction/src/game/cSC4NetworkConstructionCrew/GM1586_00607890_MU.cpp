#include <list>
#include "SC4MessageIDs.h"
struct G1519Ob_00607890_00607890 {
    virtual void v00_00607890(); virtual void AddRef(); virtual void v08_00607890(); virtual void v0c_00607890(); virtual void v10_00607890(); virtual void v14_00607890(); virtual void v18_00607890(); virtual void v1c_00607890();
    virtual void v20_00607890(); virtual void v24_00607890(); virtual void v28_00607890(); virtual void v2c_00607890(); virtual unsigned v30(); virtual void v34_00607890(); virtual void v38_00607890(); virtual void v3c_00607890();
    virtual void v40_00607890(); virtual void v44_00607890(); virtual void v48_00607890(); virtual void v4c_00607890(); virtual void v50_00607890(); virtual void v54_00607890(); virtual void v58_00607890(); virtual void v5c_00607890();
    virtual void v60_00607890(); virtual void v64_00607890(); virtual void v68_00607890(); virtual void v6c_00607890(); virtual void v70_00607890(); virtual void v74_00607890(); virtual void v78_00607890(); virtual void v7c_00607890();
    virtual void v80_00607890(); virtual void v84_00607890(); virtual void v88_00607890(); virtual void v8c_00607890(); virtual void v90_00607890(); virtual void v94_00607890(); virtual void v98_00607890(); virtual void v9c_00607890();
    virtual void va0_00607890(); virtual void va4_00607890(); virtual void va8_00607890(); virtual void vac_00607890(); virtual void vb0_00607890(); virtual void vb4_00607890(); virtual void vb8_00607890(); virtual void vbc_00607890();
    virtual void *vc0();
};
struct G1519Eff_00607890_00607890;
struct G1519Cr_00607890_00607890 {
    char unknown_0x00[8];
    G1519Ob_00607890_00607890 *lead;
    G1519Eff_00607890_00607890 *effect;
    char pad_0x10[0x1c - 0x10];
    std::list<G1519Ob_00607890_00607890 *> vehicles;
    char pad_0x20[0x38 - 0x20];
    bool b38;
    char unknown_0x39[3];
    int m3c;
};
struct G1519NCC_00607890_00607890 {
    char unknown_0x00[0x18];
    int m18;
    G1519Eff_00607890_00607890 *CreateParticles_00607890(G1519Ob_00607890_00607890 *o);
    void CreateAutomata_00607890(G1519Cr_00607890_00607890 *c);
    void Send_00607890(unsigned msg, void *a, unsigned b, unsigned c);
    void PlaceLeadVehicle_00607890(std::list<G1519Ob_00607890_00607890 *> *l, G1519Ob_00607890_00607890 *o, int *p, bool b);
    void CreateConstructionCrewParticleEffect(G1519Cr_00607890_00607890 *c);
};
#pragma code_seg(".text$00607890")
void G1519NCC_00607890_00607890::CreateConstructionCrewParticleEffect(G1519Cr_00607890_00607890 *c)
{
    if (!c->vehicles.empty())
    {
        c->lead = c->vehicles.front();
        if (c->lead)
        {
            c->lead->AddRef();
            c->effect = CreateParticles_00607890(c->lead);
            CreateAutomata_00607890(c);
            if (m18)
            {
                Send_00607890(kSC4MsgConstructionRoadCrewStart, c->lead->vc0(), 1, c->lead->v30());
            }
            PlaceLeadVehicle_00607890(&c->vehicles, c->lead, &c->m3c, c->b38);
        }
    }
}
#pragma code_seg()




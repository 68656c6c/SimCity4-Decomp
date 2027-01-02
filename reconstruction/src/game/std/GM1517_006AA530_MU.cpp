extern unsigned char DAT_00b0d284_006AA530;


#include <set>
struct Holder_A530_006AA530 { virtual void v0_006AA530(); virtual void v1_006AA530(); virtual void Release(); };
typedef std::set<std::pair<Holder_A530_006AA530 *, unsigned long> > S_A530_006AA530;
struct Sim_A530_006AA530 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
    virtual void Notify(void *, int) = 0;
    virtual void g12_006AA530(); virtual void g13_006AA530();
    virtual __int64 Pending_006AA530() = 0;
    virtual void g15_006AA530(); virtual void g16_006AA530(); virtual void g17_006AA530(); virtual void g18_006AA530(); virtual void g19_006AA530(); virtual void g20_006AA530(); virtual void g21_006AA530(); virtual void g22_006AA530(); virtual void g23_006AA530(); virtual void g24_006AA530();
    virtual void Detach_006AA530(Holder_A530_006AA530 *, int, int, unsigned long) = 0;
    char pad_0x4[0x58 - 4];
    S_A530_006AA530 holders;
    void RemoveLocallyFundedObject(Holder_A530_006AA530 *h, unsigned long id);
};
#pragma code_seg(".text$006AA530")
void Sim_A530_006AA530::RemoveLocallyFundedObject(Holder_A530_006AA530 *h, unsigned long id)
{
    S_A530_006AA530::iterator it = holders.find(std::pair<Holder_A530_006AA530 *, unsigned long>(h, id));
    if (it != holders.end())
    {
        Detach_006AA530(h, 0, 0, id);
        h->Release();
        holders.erase(it);
        if (holders.size() == 0 && Pending_006AA530() == 0)
            Notify(&DAT_00b0d284_006AA530, 0);
    }
}
#pragma code_seg()




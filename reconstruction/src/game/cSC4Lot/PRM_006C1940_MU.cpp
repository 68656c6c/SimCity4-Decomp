//@@block 006C1940
// ---- generated vtable types (work/gx/vtypes.py): use these, do not redefine; adjust param/return types only ----
#include <vector>
#include <map>
typedef std::map<unsigned long, unsigned short> G229S_PopMap_006C1940;
struct G229S_Vec_006C1940 { char pad_0xad[0xc]; std::vector<G229S_PopMap_006C1940> maps; };
struct G229S_Sim_006C1940 { virtual void v0_006C1940(); virtual void v1_006C1940(); virtual void v2_006C1940(); virtual void v3(); virtual void v4(); virtual void v5_006C1940(); virtual void v6_006C1940(); virtual void v7_006C1940(); virtual void v8_006C1940(); virtual void v9_006C1940(); virtual void v10_006C1940(); virtual void v11_006C1940(); virtual void v12_006C1940(); virtual void v13_006C1940(); virtual void v14_006C1940(); virtual void v15_006C1940(); virtual void v16_006C1940(); virtual void v17_006C1940(); virtual void v18_006C1940(); virtual void v19_006C1940(); virtual void v20_006C1940(); virtual void v21_006C1940(); virtual void v22_006C1940(); virtual void v23_006C1940(); virtual void v24_006C1940(); virtual void v25_006C1940(); virtual void v26_006C1940(); virtual void v27_006C1940(); virtual void v28_006C1940(); virtual void v29_006C1940(); virtual void v30_006C1940(); virtual void v31_006C1940(); virtual void v32_006C1940(); virtual void v33_006C1940(); virtual void v34_006C1940(); virtual void v35_006C1940(); virtual void v36_006C1940(); virtual void v37_006C1940(); virtual void v38_006C1940();  virtual G229S_Vec_006C1940* V9C(int x); };
extern G229S_Sim_006C1940* DAT_00b43d68_006C1940;
struct G229S_Lot_006C1940 {
    virtual void v0_006C1940(); virtual void v1_006C1940(); virtual void v2_006C1940(); virtual void v3(); virtual void v4(); virtual void v5_006C1940(); virtual void v6_006C1940(); virtual void v7_006C1940(); virtual void v8_006C1940(); virtual void v9_006C1940(); virtual void v10_006C1940(); virtual void v11_006C1940(); virtual void v12_006C1940(); virtual void v13_006C1940(); virtual void v14_006C1940(); virtual void v15_006C1940(); virtual void v16_006C1940(); virtual void v17_006C1940(); virtual void v18_006C1940(); virtual void v19_006C1940(); virtual void v20_006C1940(); virtual void v21_006C1940(); virtual void v22_006C1940(); virtual void v23_006C1940(); virtual void v24_006C1940(); virtual void v25_006C1940(); virtual void v26_006C1940(); virtual void v27_006C1940(); virtual void v28_006C1940(); virtual void v29_006C1940(); virtual void v30_006C1940(); virtual void v31_006C1940(); virtual void v32_006C1940(); virtual void v33_006C1940(); virtual void v34_006C1940(); virtual void v35_006C1940(); virtual void v36_006C1940(); virtual void v37_006C1940(); virtual void v38_006C1940(); virtual void v39_006C1940(); virtual void v40_006C1940(); virtual void v41_006C1940(); virtual void v42_006C1940(); virtual void v43_006C1940(); virtual void v44_006C1940(); virtual void v45_006C1940();  virtual int VB8_006C1940(int a);
    virtual void v47_006C1940(); virtual void v48_006C1940(); virtual void v49_006C1940(); virtual void v50_006C1940(); virtual void v51_006C1940();  virtual unsigned short VD0_006C1940(unsigned long k, int z);
    char pad_0x4[0x54 - 4]; std::vector<G229S_PopMap_006C1940> pops;
    void Upd_006C1430_006C1940();
    bool SetPopulation(unsigned long key, unsigned short pop);
};
#pragma code_seg(".text$006C1940")
bool G229S_Lot_006C1940::SetPopulation(unsigned long key, unsigned short pop)
{
    unsigned short mx = VD0_006C1940(key, 0);
    if (pop > mx)
    {
        pop = mx;
    }
    G229S_Sim_006C1940 *sim = DAT_00b43d68_006C1940;
    G229S_Vec_006C1940 *v = sim->V9C(VB8_006C1940(1));
    std::vector<G229S_PopMap_006C1940> &maps = v->maps;
    for (unsigned i = 0; i < maps.size(); i++)
    {
        if (maps[i].find(key) != maps[i].end())
        {
            unsigned long c_53 = key;
            pops[i][c_53] = pop;
            Upd_006C1430_006C1940();
            return true;
        }
    }
    return false;
}
#pragma code_seg()

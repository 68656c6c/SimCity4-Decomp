#include <hash_map>
#include <hash_set>
struct Auto_48A_0048A8B0_0048A8B0 {
    virtual void a0_0048A8B0(); virtual void AddRef(); virtual void a2(); virtual unsigned long GetId_0048A8B0();
    virtual void a4_0048A8B0(); virtual void a5_0048A8B0(); virtual void a6_0048A8B0(); virtual void GetPos(int *x, int *z);
};
extern std::hash_map<unsigned long, Auto_48A_0048A8B0_0048A8B0 *> g_autos_B216C8_0048A8B0x_0048A8B0;
struct PH_0048A8B0_0048A8B0 { size_t operator()(Auto_48A_0048A8B0_0048A8B0 *p) const { return (size_t)p; } };
struct Mgr_48A_0048A8B0_0048A8B0 {
    int GetLotConfigurationsBySize(std::hash_set<Auto_48A_0048A8B0_0048A8B0 *, PH_0048A8B0_0048A8B0> *out, int x, int z);
};
#pragma code_seg(".text$0048A8B0")
int Mgr_48A_0048A8B0_0048A8B0::GetLotConfigurationsBySize(std::hash_set<Auto_48A_0048A8B0_0048A8B0 *, PH_0048A8B0_0048A8B0> *out, int x, int z)
{
    int n = 0;
    for (std::hash_map<unsigned long, Auto_48A_0048A8B0_0048A8B0 *>::iterator it = g_autos_B216C8_0048A8B0x_0048A8B0.begin(); it != g_autos_B216C8_0048A8B0x_0048A8B0.end(); ++it) {
        Auto_48A_0048A8B0_0048A8B0 *a = (*it).second;
        int ax, az;
        a->GetPos(&ax, &az);
        if (ax == x && az == z) {
            a->AddRef();
            out->insert(a);
            n++;
        }
    }
    return n;
}
#pragma code_seg()




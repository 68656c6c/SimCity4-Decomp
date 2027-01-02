#include <hash_map>
#include <hash_set>
struct H48A_0048A7E0_0048A7E0 { size_t operator()(unsigned long x) const { return x; } };
typedef std::hash_set<unsigned long, H48A_0048A7E0_0048A7E0> Set48A_0048A7E0_0048A7E0;
struct Auto_48A_0048A7E0_0048A7E0 {
    virtual void a0_0048A7E0_0048A7E0(); virtual unsigned long AddRef(); virtual void a2(); virtual void a3_0048A7E0_0048A7E0();
    virtual void a4_0048A7E0_0048A7E0(); virtual bool Matches(int what);
};
extern std::hash_map<unsigned long, Auto_48A_0048A7E0_0048A7E0 *> g_autos_B216C8_0048A7E0_0048A7E0;
struct Mgr_48A_0048A7E0_0048A7E0 {
    int GetLotConfigurationsByFamily(Set48A_0048A7E0_0048A7E0 *out, int what);
};
#pragma code_seg(".text$0048A7E0")
int Mgr_48A_0048A7E0_0048A7E0::GetLotConfigurationsByFamily(Set48A_0048A7E0_0048A7E0 *out, int what)
{
    int n = 0;
    for (std::hash_map<unsigned long, Auto_48A_0048A7E0_0048A7E0 *>::iterator it = g_autos_B216C8_0048A7E0_0048A7E0.begin(); it != g_autos_B216C8_0048A7E0_0048A7E0.end(); ++it) {
        Auto_48A_0048A7E0_0048A7E0 *a = (*it).second;
        if (a->Matches(what)) {
            a->AddRef();
            out->insert(*(unsigned long *)&a);
            n++;
        }
    }
    return n;
}
#pragma code_seg()






//@@block 0061C5F0
struct G179_Ob_0061C5F0_0061C5F0 { void Rel(); };
#include <hash_map>
typedef std::hash_map<unsigned long, G179_Ob_0061C5F0_0061C5F0*> G179_M_0061C5F0;
struct G179_A_0061C5F0_0061C5F0 { char pad_0xad[0x14]; int f14; };
extern int DAT_00b0b374_0061C5F0;
extern G179_M_0061C5F0 DAT_00b45278_0061C5F0;
void __stdcall G179_F_0061C5F0_0061C5F0(G179_A_0061C5F0_0061C5F0* a);
#pragma code_seg(".text$0061C5F0")
void __stdcall G179_F_0061C5F0_0061C5F0(G179_A_0061C5F0_0061C5F0* a)
{
    DAT_00b0b374_0061C5F0 = a->f14;
    for (G179_M_0061C5F0::iterator it = DAT_00b45278_0061C5F0.begin(); it != DAT_00b45278_0061C5F0.end(); ++it)
    {
        if ((*it).second)
        {
            (*it).second->Rel();
            (*it).second = 0;
        }
    }
    DAT_00b45278_0061C5F0.clear();
}
#pragma code_seg()


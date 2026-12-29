//@@block 0061C520
#include <hash_map>
struct G223_V_0061C520_0061C520 { void D(); };
typedef std::hash_map<unsigned long, G223_V_0061C520_0061C520 *> G223_Map_0061C520_0061C520;
struct G223_RC_0061C520_0061C520 { virtual void v0_0061C520(); virtual void v1_0061C520(); virtual void Release(); };
extern bool DAT_00b45250_0061C520;
extern G223_RC_0061C520_0061C520 *DAT_00b45254_0061C520;
extern G223_RC_0061C520_0061C520 *DAT_00b45258_0061C520;
extern G223_Map_0061C520_0061C520 DAT_00b45278_0061C520;
#pragma code_seg(".text$0061C520")
bool G223_Shut_0061C520_0061C520()
{
    if (DAT_00b45250_0061C520)
    {
        DAT_00b45250_0061C520 = false;
        G223_Map_0061C520_0061C520::iterator e = DAT_00b45278_0061C520.end();
        for (G223_Map_0061C520_0061C520::iterator it = DAT_00b45278_0061C520.begin(); it != e; ++it)
        {
            if ((*it).second)
                (*it).second->D();
        }
        DAT_00b45278_0061C520.clear();
        if (DAT_00b45258_0061C520)
        {
            DAT_00b45258_0061C520->Release();
            DAT_00b45258_0061C520 = 0;
        }
        if (DAT_00b45254_0061C520)
        {
            DAT_00b45254_0061C520->Release();
            DAT_00b45254_0061C520 = 0;
        }
    }
    return true;
}
#pragma code_seg()








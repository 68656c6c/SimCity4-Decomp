//@@block 0064BD80
#include <hash_map>
struct G223_V_0064BD80_0064BD80_0064BD80 { void D(); };
typedef std::hash_map<unsigned long, G223_V_0064BD80_0064BD80_0064BD80 *> G223_Map_0064BD80_0064BD80_0064BD80;
struct G223_RC_0064BD80_0064BD80_0064BD80 { virtual void v0_0064BD80_0064BD80(); virtual void v1_0064BD80_0064BD80(); virtual void Release(); };
extern bool DAT_00b46764_0064BD80_0064BD80;
extern G223_RC_0064BD80_0064BD80_0064BD80 *DAT_00b46768_0064BD80_0064BD80;
extern G223_RC_0064BD80_0064BD80_0064BD80 *DAT_00b46758_0064BD80_0064BD80;
extern G223_Map_0064BD80_0064BD80_0064BD80 DAT_00b46784_0064BD80_0064BD80;
#pragma code_seg(".text$0064BD80")
bool G223_Shut_0064BD80_0064BD80_0064BD80()
{
    if (DAT_00b46764_0064BD80_0064BD80)
    {
        DAT_00b46764_0064BD80_0064BD80 = false;
        G223_Map_0064BD80_0064BD80_0064BD80::iterator e = DAT_00b46784_0064BD80_0064BD80.end();
        for (G223_Map_0064BD80_0064BD80_0064BD80::iterator it = DAT_00b46784_0064BD80_0064BD80.begin(); it != e; ++it)
        {
            if ((*it).second)
                (*it).second->D();
        }
        DAT_00b46784_0064BD80_0064BD80.clear();
        if (DAT_00b46758_0064BD80_0064BD80)
        {
            DAT_00b46758_0064BD80_0064BD80->Release();
            DAT_00b46758_0064BD80_0064BD80 = 0;
        }
        if (DAT_00b46768_0064BD80_0064BD80)
        {
            DAT_00b46768_0064BD80_0064BD80->Release();
            DAT_00b46768_0064BD80_0064BD80 = 0;
        }
    }
    return true;
}
#pragma code_seg()









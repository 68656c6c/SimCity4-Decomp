#include <hash_map>
#include <vector>
#include <set>
struct O_Obj_0060DBF0 { virtual void vfn_0x0(); virtual void AddRef(); };
typedef std::set<O_Obj_0060DBF0*> O_Set_0060DBF0;
typedef std::hash_map<unsigned long, std::vector<O_Obj_0060DBF0*> > O_M_0060DBF0;
struct O_This_0060DBF0 { char unknown_0x00[0x20]; O_M_0060DBF0 tbl; void GetNetworkLotConfigurationSet(O_Set_0060DBF0* s); };
#pragma code_seg(".text$0060DBF0")
void O_This_0060DBF0::GetNetworkLotConfigurationSet(O_Set_0060DBF0* s)
{
    s->clear();

    for (O_M_0060DBF0::iterator it = tbl.begin(); it != tbl.end(); ++it)
    {
        std::vector<O_Obj_0060DBF0*> &v = (*it).second;
        for (unsigned i = 0; i < v.size(); i++)
        {
            O_Obj_0060DBF0* o = v[i]; s->insert(o);
            v[i]->AddRef();
        }
    }
}
#pragma code_seg()


#include <hash_map>
#include <vector>
struct I60_0060D9A0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual int Id(); };
typedef std::hash_map<unsigned long, std::vector<I60_0060D9A0*> > HM60_0060D9A0;
struct M60_0060D9A0 { char pad_u1[0x20]; HM60_0060D9A0 map; bool GetNetworkLotConfigurationById(int id, int unused); };
#pragma code_seg(".text$0060D9A0")
bool M60_0060D9A0::GetNetworkLotConfigurationById(int id, int)
{
    for (HM60_0060D9A0::iterator it = map.begin(); it != map.end(); ++it)
    {
        std::vector<I60_0060D9A0*> &v = (*it).second;
        for (unsigned i = 0; i < v.size(); ++i)
            if (v[i]->Id() == id)
                return true;
    }
    return false;
}
#pragma code_seg()


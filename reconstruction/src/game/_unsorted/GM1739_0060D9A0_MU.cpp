//@@block 0060D9A0
#include <hash_map>
#include <vector>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
struct I60_0060D9A0 { V1 V1 V1 V1 virtual int Id(); };
typedef std::hash_map<unsigned long, std::vector<I60_0060D9A0*> > HM60_0060D9A0;
struct M60_0060D9A0 { char pad_u1[0x20]; HM60_0060D9A0 map; bool Has(int id, int unused); };
#pragma code_seg(".text$0060D9A0")
bool M60_0060D9A0::Has(int id, int)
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


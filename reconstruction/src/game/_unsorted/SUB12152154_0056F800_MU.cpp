#include <vector>
#include <hash_map>
#include "cRZAutoRefCount.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Type_0056F800_0056F800 { char pad_0x0[0x10]; int id; };
struct Props_0056F800_0056F800 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool HasProperty(unsigned); };
struct cISC4Automaton_0056F800_0056F800 {
    V1
    virtual unsigned AddRef();
    virtual unsigned Release();
    V1 V1
    virtual Props_0056F800_0056F800 *AsOccupant();
    V16 V16 V16 V4 V4 V4 V1
    virtual Type_0056F800_0056F800 *GetType();
};
typedef cRZAutoRefCount<cISC4Automaton_0056F800_0056F800> AutoRef_0056F800_0056F800;
struct Ent_0056F800_0056F800 { AutoRef_0056F800_0056F800 automaton; char pad_0x4[0x38]; };
struct Group_0056F800_0056F800 { int p0, p4; std::vector<Ent_0056F800_0056F800> ents; unsigned val; };
typedef std::hash_map<unsigned, Group_0056F800_0056F800> GroupMap_0056F800_0056F800;
typedef std::hash_map<unsigned, unsigned> UMap_0056F800_0056F800;
typedef std::hash_map<unsigned, AutoRef_0056F800_0056F800> AutoMap_0056F800_0056F800;
struct cSC4AutomataManager_0056F800_0056F800 {
    bool RemoveAutomaton(cISC4Automaton_0056F800_0056F800 *a, bool destroy);
};
struct cSC4WatercraftManager_0056F800_0056F800 : cSC4AutomataManager_0056F800_0056F800 {
    char pad_0x0[0xa8c];
    GroupMap_0056F800_0056F800 groups;
    UMap_0056F800_0056F800 map1;
    AutoMap_0056F800_0056F800 boats;
    std::vector<AutoRef_0056F800_0056F800> others;
    bool RemoveAutomaton(cISC4Automaton_0056F800_0056F800 *a, bool destroy);
};
#pragma code_seg(".text$0056F800")
bool cSC4WatercraftManager_0056F800_0056F800::RemoveAutomaton(cISC4Automaton_0056F800_0056F800 *a, bool destroy)
{
    if (a)
    {
        if (a->GetType()->id == 0x4400 || a->GetType()->id == 0x4402)
        {
            for (GroupMap_0056F800_0056F800::iterator it = groups.begin(); it != groups.end(); ++it)
            {
                Group_0056F800_0056F800 &g = const_cast<Group_0056F800_0056F800 &>((*it).second);
                for (std::vector<Ent_0056F800_0056F800>::iterator e = g.ents.begin(); e != g.ents.end(); ++e)
                {
                    if (e->automaton == a)
                    {
                        e->automaton = 0;
                        return cSC4AutomataManager_0056F800_0056F800::RemoveAutomaton(a, destroy);
                    }
                }
            }
        }
        if (a->AsOccupant()->HasProperty(0x4416) || a->AsOccupant()->HasProperty(0x4411)
            || a->AsOccupant()->HasProperty(0x440f) || a->AsOccupant()->HasProperty(0x440a))
        {
            for (AutoMap_0056F800_0056F800::iterator it = boats.begin(); it != boats.end(); ++it)
            {
                if ((*it).second == a)
                {
                    const_cast<AutoRef_0056F800_0056F800 &>((*it).second) = 0;
                    return cSC4AutomataManager_0056F800_0056F800::RemoveAutomaton(a, destroy);
                }
            }
        }
        if (a->AsOccupant()->HasProperty(0x4418))
        {
            for (std::vector<AutoRef_0056F800_0056F800>::iterator v = others.begin(); v != others.end(); ++v)
            {
                if (*v == a)
                {
                    *v = 0;
                    others.erase(v);
                    return cSC4AutomataManager_0056F800_0056F800::RemoveAutomaton(a, destroy);
                }
            }
        }
    }
    return cSC4AutomataManager_0056F800_0056F800::RemoveAutomaton(a, destroy);
}
#pragma code_seg()

//@@block 0050F790
// rewrite of cSC4AutomataManager::AddAutomaton (0050F790)
#include <hash_map>
#include <hash_set>
#include <list>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Grp_50F790_0050F790 {
    V16 V4 V1 V1
    virtual bool IsInGroup(unsigned long);
};
struct cISC4Automaton_0050F790 {
    V1 virtual int AddRef();
    V1
    virtual void Init();
    V1
    virtual Grp_50F790_0050F790 *AsOccupant();
    V1 V1 V1
    virtual void SetVisible(bool);
};
struct Filter_50F790_0050F790 {
    V1 V1
    virtual int Release();
    virtual bool Accept(Grp_50F790_0050F790 *);
};
struct Sim_50F790_0050F790 {
    V16 V1 V1
    virtual bool GetFilter(Filter_50F790_0050F790 **);
};
extern Sim_50F790_0050F790 *DAT_00b43dc4_0050F790;
struct tAutomatonPtrHash_50F790_0050F790 {
    size_t operator()(cISC4Automaton_0050F790 *p) const { return (size_t)p; }
};
typedef std::hash_set<cISC4Automaton_0050F790 *, tAutomatonPtrHash_50F790_0050F790> ASet_50F790_0050F790;
typedef std::hash_map<unsigned long, ASet_50F790_0050F790> GMap_50F790_0050F790;
struct cSC4AutomataManager_50F790_0050F790 {
    V16 V16 V16 V4 V4 V4 V1
    virtual void AddAutomatonInternal_0050F790(cISC4Automaton_0050F790 *);
    char pad_u1[0x40];
    std::list<cISC4Automaton_0050F790 *> all;
    int count;
    bool visible;
    char pad_0x4d[0xa50 - 0x4d];
    GMap_50F790_0050F790 groups;
    bool AddAutomaton(cISC4Automaton_0050F790 *a);
};
#pragma code_seg(".text$0050F790")
bool cSC4AutomataManager_50F790_0050F790::AddAutomaton(cISC4Automaton_0050F790 *a)
{
    GMap_50F790_0050F790::iterator it;
    if (a)
    {
        a->AddRef();
        a->Init();
        all.push_back(a);
        count++;
        it = groups.begin();
        while (it != groups.end())
        {
            if (a->AsOccupant()->IsInGroup((*it).first))
            {
                ASet_50F790_0050F790 &s = (*it).second;
                if (s.count(a) == 0)
                {
                    s.insert(a);
                    a->AddRef();
                }
            }
            ++it;
        }
        AddAutomatonInternal_0050F790(a);
        Filter_50F790_0050F790 *f = 0;
        DAT_00b43dc4_0050F790->GetFilter(&f);
        if (f && !f->Accept(a->AsOccupant()))
        {
            a->SetVisible(false);
        }
        else
        {
            a->SetVisible(visible);
        }
        if (f)
        {
            f->Release();
        }
    }
    return true;
}
#pragma code_seg()



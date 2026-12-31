#include <hash_map>
#include <hash_set>
#include <list>
#include <algorithm>
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Grp_0050C990_0050C990 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual bool IsInGroup(unsigned long);
};
struct Sub18c_0050C990_0050C990 {
    virtual void vfn_0x00(); virtual void vfn_0x04();
    virtual void Release(int);
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Enable(int);
};
struct cISC4Automaton_0050C990_0050C990 {
    V1 V1
    virtual int Release();
    V1
    virtual void Shutdown();
    virtual Grp_0050C990_0050C990 *AsOccupant();
    V16 V4 V4 V1 V1 V1
    virtual void SetFlag33(int, unsigned);
    V16 V16 V16 V4 V1 V1 V1
    virtual void SetVisible89(int);
    V4 V4 V4
    virtual void SetState102(int, int);
    char pad_4[0x18c - 4];
    Sub18c_0050C990_0050C990 sub;
};
struct Notifier_0050C990_0050C990 { void Notify(cISC4Automaton_0050C990_0050C990 *a); };
extern Notifier_0050C990_0050C990 *DAT_00b21b98_0050C990;
extern cISC4Automaton_0050C990_0050C990 *DAT_00b21b8c_0050C990;
extern unsigned DAT_00b21c84_0050C990;
struct tAutomatonPtrHash_0050C990_0050C990 {
    size_t operator()(cISC4Automaton_0050C990_0050C990 *p) const { return (size_t)p; }
};
typedef std::hash_set<cISC4Automaton_0050C990_0050C990 *, tAutomatonPtrHash_0050C990_0050C990> ASet_0050C990_0050C990;
typedef std::hash_map<unsigned long, ASet_0050C990_0050C990> GMap_0050C990_0050C990;
struct cSC4AutomataManager_0050C990_0050C990 {
    V16 V16 V1 V1
    virtual void SetFocus_0050C990_0050C990(int);
    V16 V4 V4 V1 V1 V1
    virtual void OnRemove_0050C990_0050C990(cISC4Automaton_0050C990_0050C990 *);
    char pad_u1[0x40];
    std::list<cISC4Automaton_0050C990_0050C990 *> all;
    int count;
    bool visible;
    char pad_0x4d[0xa50 - 0x4d];
    GMap_0050C990_0050C990 groups;
    bool RemoveAutomaton(cISC4Automaton_0050C990_0050C990 *a, bool destroy);
};
#pragma code_seg(".text$0050C990")

bool cSC4AutomataManager_0050C990_0050C990::RemoveAutomaton(cISC4Automaton_0050C990_0050C990 *a, bool destroy)
{
    if (a)
    {
        if (destroy)
        {
            a->SetState102(3, 0);
            a->SetVisible89(1);
            if (DAT_00b21b98_0050C990)
                DAT_00b21b98_0050C990->Notify(a);
            for (GMap_0050C990_0050C990::const_iterator it = groups.begin(); it != groups.end(); ++it)
            {
                if (a->AsOccupant()->IsInGroup((*it).first))
                {
                    ASet_0050C990_0050C990 &s = const_cast<ASet_0050C990_0050C990 &>((*it).second);
                    if (s.count(a) > 0)
                    {
                        s.erase(a);
                        a->Release();
                    }
                }
            }
            std::list<cISC4Automaton_0050C990_0050C990 *>::iterator li = std::find(all.begin(), all.end(), a);
            if (li != all.end())
            {
                all.erase(li);
                count--;
            }
            if (a == DAT_00b21b8c_0050C990)
                SetFocus_0050C990_0050C990(0);
            OnRemove_0050C990_0050C990(a);
            a->Shutdown();
            a->Release();
            return true;
        }
        a->SetState102(2, 0);
        a->SetVisible89(1);
        a->SetFlag33(0, DAT_00b21c84_0050C990);
        a->sub.Enable(1);
        a->sub.Release(0);
    }
    return true;
}
#pragma code_seg()

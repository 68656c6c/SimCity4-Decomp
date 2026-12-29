//@@block 00591160
#include <vector>
struct cSC4DecalEffect_00591160_00591160_00591160 {
    virtual void v0_00591160_00591160_00591160(); virtual void v1_00591160_00591160_00591160(); virtual void v2_00591160_00591160_00591160(); virtual void v3();
    virtual void v4(); virtual void v5_00591160_00591160_00591160(); virtual void v6_00591160_00591160_00591160();
    virtual void AddRef(); virtual void Release();
    cSC4DecalEffect_00591160_00591160_00591160();
    unsigned char Init();
    char pad_0xad[0x120];
};
template <class T> struct ARef_00591160_00591160_00591160
{
    T *p;
    __forceinline ARef_00591160_00591160_00591160(T *x) : p(x) { if (p) p->AddRef(); }
    __forceinline ARef_00591160_00591160_00591160(const ARef_00591160_00591160_00591160 &o) : p(o.p) { if (p) p->AddRef(); }
    __forceinline ~ARef_00591160_00591160_00591160() { if (p) p->Release(); }
    __forceinline T *get() const { return p; }
};
struct cSC4EffectsManager_00591160_00591160_00591160 {
    char pad_0xad[0xbc4];
    std::vector<ARef_00591160_00591160_00591160<cSC4DecalEffect_00591160_00591160_00591160> > effects;
    std::vector<unsigned long> used;
    std::vector<unsigned long> freeIdx;
    cSC4DecalEffect_00591160_00591160_00591160* NewDecalEffect();
};
#pragma code_seg(".text$00591160")
cSC4DecalEffect_00591160_00591160_00591160* cSC4EffectsManager_00591160_00591160_00591160::NewDecalEffect()
{
    if (!freeIdx.empty())
    {
        unsigned int idx = freeIdx.back();
        freeIdx.pop_back();
        used.push_back(idx);
        return effects[idx].get();
    }
    cSC4DecalEffect_00591160_00591160_00591160* e = new cSC4DecalEffect_00591160_00591160_00591160();
    e->Init();
    used.push_back(effects.size());
    effects.push_back(ARef_00591160_00591160_00591160<cSC4DecalEffect_00591160_00591160_00591160>(e));
    return e;
}
#pragma code_seg()


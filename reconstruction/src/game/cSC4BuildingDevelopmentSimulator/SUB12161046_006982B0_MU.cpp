struct Key3_006982B0 { unsigned t, g, i; };
struct HNode_006982B0 { HNode_006982B0 *next; unsigned key; Key3_006982B0 val; };
struct HVec_006982B0 { HNode_006982B0 **b; HNode_006982B0 **e; };
extern HVec_006982B0 DAT_00b485bc_006982B0;
struct HIt_006982B0_006982B0 {
    HNode_006982B0 *cur; HVec_006982B0 *ht_006982B0;
    HIt_006982B0_006982B0(HNode_006982B0 *n, HVec_006982B0 *h) : cur(n), ht_006982B0(h) {}
    bool operator!=(const HIt_006982B0_006982B0 &o) const { return cur != o.cur; }
};
__forceinline HIt_006982B0_006982B0 Find_006982B0_006982B0(unsigned key)
{
    HNode_006982B0 *n;
    for (n = DAT_00b485bc_006982B0.b[key % (unsigned)(DAT_00b485bc_006982B0.e - DAT_00b485bc_006982B0.b)]; n && n->key != key; n = n->next) {}
    return HIt_006982B0_006982B0(n, &DAT_00b485bc_006982B0);
}
struct cIPH_006982B0;
struct cIX_006982B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void SetFrom(void *res); };
struct cIRes_006982B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct cIOcc2_006982B0 { virtual bool QueryInterface(unsigned iid, void **out);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14();
    virtual cIPH_006982B0 *GetPH(); };
struct cIBld_006982B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual cIOcc2_006982B0 *GetOcc(); virtual unsigned GetKey();
    virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void SetVal(unsigned v); };
struct cIRM_006982B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool GetResource(const Key3_006982B0 *k, unsigned iid, void **out, int a, int b); };
char __cdecl FUN_005fd4f0_006982B0(cIPH_006982B0 *ph, unsigned id, unsigned *out);
struct cSC4BuildingDevelopmentSimulator_006982B0 {
    char pad[0x24];
    cIRM_006982B0 *rm;
    bool LoadFoundationProperties(cIBld_006982B0 *bld, unsigned key);
};
#pragma code_seg(".text$006982B0")
bool cSC4BuildingDevelopmentSimulator_006982B0::LoadFoundationProperties(cIBld_006982B0 *bld, unsigned key)
{
    bool ok = false;
    cIOcc2_006982B0 *occ = bld->GetOcc();
    cIPH_006982B0 *ph = occ->GetPH();
    cIX_006982B0 *x = 0;
    occ->QueryInterface(0xac2b5f7, (void **)&x);
    if (!key) key = bld->GetKey();
    HIt_006982B0_006982B0 it = Find_006982B0_006982B0(key);
    if (it != HIt_006982B0_006982B0(0, &DAT_00b485bc_006982B0)) {
        HNode_006982B0 *n = it.cur;
        cIRes_006982B0 *res;
        if (rm->GetResource(&n->val, 0xa52160f5, (void **)&res, 0, 0)) {
            x->SetFrom(res);
            unsigned v = 0;
            if (FUN_005fd4f0_006982B0(ph, 0x88fcc3e3, &v)) bld->SetVal(v);
            res->Release();
            ok = true;
        }
    }
    if (x) x->Release();
    return ok;
}
#pragma code_seg()

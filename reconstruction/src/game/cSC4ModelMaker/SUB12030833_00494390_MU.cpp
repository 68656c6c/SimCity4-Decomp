typedef unsigned int uint;
template <class T> struct W_prmw_00494390 { T v; W_prmw_00494390() {} W_prmw_00494390(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00494390 &operator=(T x) { v = x; return *this; } };
struct Bounds_00494390 { int x0, y0, x1, y1; };
struct cISC4Occupant_00494390 {
    virtual bool QueryInterface(uint id, void* out);
    virtual void vfn_0x04();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void GetBoundingCityCells(Bounds_00494390* b);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void* GetHilight();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual struct cModel_00494390* GetOrCreatePlaceableObject();
    virtual void vfn_0x54();
    virtual char GetKind();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual bool IsFlagSet(int f);
};
struct cModel_00494390 {
    virtual void vfn_0x00();
    virtual void AddRef();
    virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c();
    virtual void SetVisible(int v);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void SetMaskA(int m);
    virtual void vfn_0x38(); virtual void SetMaskB(int m);
};
struct cVisTest_00494390 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Test(cISC4Occupant_00494390* o); };
struct cTypeTest_00494390 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual bool Test(uint type); };
struct cAnimCoord_00494390 { void SetOccupantAnimation(cISC4Occupant_00494390* o, int v); };
struct cISC4Location_00494390 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68();
    virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
    virtual void vfn_0x7c();
    virtual bool IsFlagged(); };
struct ARef_00494390 { cISC4Location_00494390* p; ARef_00494390() : p(0) {} void** AsPP(); };
bool RetainingWallModels_00494390(cISC4Occupant_00494390* o, int a, int b);
bool FoundationUsesBuildingStyle_00494390(cISC4Occupant_00494390* o);
bool OccupantUsesBuildingStyle_00494390(cISC4Occupant_00494390* o);
struct cSC4ModelMaker_00494390 {
    char unknown_0x00[0x50];
    bool mDisableHiding;
    char pad_0x51[0x58 - 0x51];
    cVisTest_00494390* m58;
    char unknown_0x5c[4];
    cTypeTest_00494390* m60;
    char pad_0x64[0x74 - 0x64];
    cAnimCoord_00494390* m74;
    char pad_0x78[0x8c - 0x78];
    int minX, minY, maxX, maxY;
    char pad_0x9c[0xb0 - 0x9c];
    int defMaskA, defMaskB;

    bool LoadNetworkModels_00494390(cISC4Occupant_00494390* o, int a, int b);
    bool CreateOccupantShadow_00494390(cISC4Occupant_00494390* o, int a, int b);
    bool ApplyLotStateEffect_00494390(cISC4Occupant_00494390* o, uint type, int c, int d);
    bool LoadBuildingModels_00494390(cISC4Occupant_00494390* o, int a, int b, uint type);
    void DoBuildingCompletionChanged_00494390(cISC4Occupant_00494390* p);
    bool GetOccupantLotCondition_00494390(cISC4Occupant_00494390* o, int* c);
    bool LoadFoundationModels_00494390(cISC4Occupant_00494390* o, int a, int b, uint type);
    bool ApplyStateEffectToModels_00494390(cISC4Occupant_00494390* o, uint type, int c, int d);
    bool LoadFloraModels_00494390(cISC4Occupant_00494390* o, int a, int b, uint type);
    bool LoadModelsCommon_00494390(cISC4Occupant_00494390* o, int a, int b, uint type);
    bool LoadUndergroundConnectionModels_00494390(cISC4Occupant_00494390* o, int a, int b);
    bool LoadPropModels_00494390(cISC4Occupant_00494390* o, int a, int b, uint type);
    void DoTerrainHidingForOccupantCells_00494390(cISC4Occupant_00494390* o, uint type, int v);
    void DoOccupantHilighted_00494390(cISC4Occupant_00494390* o, int a, void* h);
    bool AddModels(cISC4Occupant_00494390* o, int a, int b, uint type, bool visible);
};
#pragma code_seg(".text$00494390")
bool cSC4ModelMaker_00494390::AddModels(cISC4Occupant_00494390* o, int a, int b, uint type, bool visible)
{
    bool result = false;
    Bounds_00494390 r;
    o->GetBoundingCityCells(&r);
    bool in = r.x1 >= minX && r.x0 <= maxX && r.y1 >= minY && r.y0 <= maxY;
    if (!in)
        return false;
    int maskA = 1 << a;
    int maskB = 1 << b;
    cModel_00494390* model = o->GetOrCreatePlaceableObject();
    if (model)
        model->AddRef();
    switch (type)
    {
    case 0x2890d4de:
        result = LoadNetworkModels_00494390(o, a, b);
        CreateOccupantShadow_00494390(o, a, b);
        ApplyLotStateEffect_00494390(o, 0x2890d4de, 0, 0);
        break;
    case 0x68fd0c69:
        result = LoadFoundationModels_00494390(o, a, b, type);
        if (result)
        {
            int cond;
            if (GetOccupantLotCondition_00494390(o, &cond))
                ApplyStateEffectToModels_00494390(o, 0x68fd0c69, cond, 0);
            if (!FoundationUsesBuildingStyle_00494390(o))
            {
                maskA = defMaskA;
                maskB = defMaskB;
            }
        }
        break;
    case 0x278128a0:
        result = LoadBuildingModels_00494390(o, a, b, 0x278128a0);
        if (result)
        {
            cISC4Occupant_00494390* p;
            if (o->QueryInterface(0x87dda3a9, &p))
            {
                DoBuildingCompletionChanged_00494390(p);
                p->Release();
            }
            int cond;
            if (GetOccupantLotCondition_00494390(o, &cond))
                result = ApplyLotStateEffect_00494390(o, 0x278128a0, cond, 0);
        }
        break;
    case 0x497f6d9d:
        result = LoadFloraModels_00494390(o, a, b, 0x497f6d9d);
        maskA = defMaskA;
        maskB = defMaskB;
        break;
    case 0x6a11bd2b:
        result = LoadModelsCommon_00494390(o, a, b, 0x6a11bd2b);
        break;
    case 0x895d1169:
        result = RetainingWallModels_00494390(o, 1, 0);
        maskA = defMaskA;
        maskB = defMaskB;
        break;
    case 0x74758926:
        result = LoadBuildingModels_00494390(o, a, b, 0x74758926);
        break;
    case 0x2a183167:
    case 0x8a13918a:
        result = LoadUndergroundConnectionModels_00494390(o, a, b);
        ApplyLotStateEffect_00494390(o, type, 0, 0);
        break;
    case 0xc772bf98:
    {
        result = LoadNetworkModels_00494390(o, a, b);
        ApplyLotStateEffect_00494390(o, 0xc772bf98, 0, 0);
        ARef_00494390 ref;
        if (o->QueryInterface(0xa821ef94, ref.AsPP()) && !ref.p->IsFlagged())
        {
            maskA = defMaskA;
            maskB = defMaskB;
        }
        if (ref.p)
            ref.p->Release();
        break;
    }
    case 0xa823821e:
    {
        result = LoadPropModels_00494390(o, a, b, 0xa823821e);
        cISC4Occupant_00494390* p;
        if (o->QueryInterface(0xe9793a65, &p))
        {
            if (p->GetKind() == 2)
            {
                int cond;
                if (GetOccupantLotCondition_00494390(o, &cond))
                    result = ApplyLotStateEffect_00494390(o, 0xa823821e, cond, 0);
            }
            p->Release();
        }
        if (!OccupantUsesBuildingStyle_00494390(o))
        {
            maskA = defMaskA;
            maskB = defMaskB;
        }
        break;
    }
    }
    if (visible && o->IsFlagSet(4) && m58->Test(o))
    {
        if (!mDisableHiding && m60->Test(type))
            DoTerrainHidingForOccupantCells_00494390(o, type, 1);
        model->SetVisible(1);
        m74->SetOccupantAnimation(o, 1);
    }
    if (o->GetHilight())
        DoOccupantHilighted_00494390(o, 0, o->GetHilight());
    model->SetMaskA(maskA);
    model->SetMaskB(maskB);
    model->Release();
    return result;
}
#pragma code_seg()

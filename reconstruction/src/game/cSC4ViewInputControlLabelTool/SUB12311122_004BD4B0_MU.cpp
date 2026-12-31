extern int DAT_00a905a0_004BD4B0[];
extern float DAT_00b21830_004BD4B0;
struct G229R_V3_004BD4B0 { float x, y, z; G229R_V3_004BD4B0(float a, float b, float c) : x(a), y(b), z(c) {} G229R_V3_004BD4B0(const G229R_V3_004BD4B0 &o) : x(o.x), y(o.y), z(o.z) {} };
struct G229R_Pos_004BD4B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();  virtual void GetPos(G229R_V3_004BD4B0* v); };
struct G229R_Obj_004BD4B0 { virtual void v0(); virtual void AddRef(); virtual void Release(); virtual G229R_Pos_004BD4B0* GetPos(); };
struct G229R_Pm_004BD4B0 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();  virtual void Remove(G229R_Pos_004BD4B0* p); };
extern G229R_Pm_004BD4B0* DAT_00b43d10_004BD4B0;
template <class T> struct tPointer_004BD4B0 { T *object; };
// Smart pointer that hands out its pointer in a one-member struct. The original tests the pointer once more in the copy constructor
// behind `if (obj && ..)`; with a plain getter, or with cRZAutoRefCount.h, cl drops that second test. The struct is a guess that keeps it.
template <class T> struct cRefPtr_004BD4B0
{
    tPointer_004BD4B0<T> held;
    cRefPtr_004BD4B0(const cRefPtr_004BD4B0 &other) { held = other.held; if (held.object) held.object->AddRef(); }
    ~cRefPtr_004BD4B0() { if (held.object) held.object->Release(); }
    cRefPtr_004BD4B0 &operator=(T *next) { T *old = held.object; if (next != old) { if (next) next->AddRef(); held.object = next; if (old) old->Release(); } return *this; }
    T *operator->() const { return held.object; }
    tPointer_004BD4B0<T> Get() const { return held; }
    operator T *() const { return Get().object; }
};
struct cSC4ViewInputControlLabelTool_004BD4B0 {
    virtual void t0();
    char pad[0x2c - 4]; int f2c; cRefPtr_004BD4B0<G229R_Obj_004BD4B0> obj; char pad2[0x40 - 0x34]; int f40;
    long UpdateTextDecal(G229R_V3_004BD4B0 v, G229R_Obj_004BD4B0* o);
    bool OnKeyDown(int key, int m);
};
#pragma code_seg(".text$004BD4B0")
bool cSC4ViewInputControlLabelTool_004BD4B0::OnKeyDown(int key, int m)
{
    if (key == 0x2e)
    {
        if (obj && f2c == 0)
        {
            cRefPtr_004BD4B0<G229R_Obj_004BD4B0> r(obj);
            obj = 0;
            G229R_Pm_004BD4B0 *pm = DAT_00b43d10_004BD4B0;
            pm->Remove(r->GetPos());
            return true;
        }
    }
    else if (key == 0x24 || key == 0x23)
    {
        if (obj)
        {
            f40 = DAT_00a905a0_004BD4B0[(key != 0x24) + f40 * 2];
            G229R_V3_004BD4B0 v(DAT_00b21830_004BD4B0, DAT_00b21830_004BD4B0, DAT_00b21830_004BD4B0);
            obj->GetPos()->GetPos(&v);
            UpdateTextDecal(v, obj);
        }
    }
    return false;
}
#pragma code_seg()

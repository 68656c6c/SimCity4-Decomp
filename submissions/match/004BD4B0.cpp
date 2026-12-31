extern int DAT_00a905a0[];
extern float DAT_00b21830;
struct G229R_V3 { float x, y, z; G229R_V3(float a, float b, float c) : x(a), y(b), z(c) {} G229R_V3(const G229R_V3 &o) : x(o.x), y(o.y), z(o.z) {} };
struct G229R_Pos { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();  virtual void GetPos(G229R_V3* v); };
struct G229R_Obj { virtual void v0(); virtual void AddRef(); virtual void Release(); virtual G229R_Pos* GetPos(); };
struct G229R_Pm { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();  virtual void Remove(G229R_Pos* p); };
extern G229R_Pm* DAT_00b43d10;
template <class T> struct tPointer { T *object; };
// Smart pointer that hands out its pointer as a one-member struct: the null test on that copy does not
// tell cl that the pointer is set, so the copy constructor below keeps its own test.
template <class T> struct cRefPtr
{
    tPointer<T> held;
    cRefPtr(const cRefPtr &other) { held = other.held; if (held.object) held.object->AddRef(); }
    ~cRefPtr() { if (held.object) held.object->Release(); }
    cRefPtr &operator=(T *next) { T *old = held.object; if (next != old) { if (next) next->AddRef(); held.object = next; if (old) old->Release(); } return *this; }
    T *operator->() const { return held.object; }
    tPointer<T> Get() const { return held; }
    operator T *() const { return Get().object; }
};
struct G229R_Tool {
    virtual void t0();
    char pad[0x2c - 4]; int f2c; cRefPtr<G229R_Obj> obj; char pad2[0x40 - 0x34]; int f40;
    long Move_004BD320(G229R_V3 v, G229R_Obj* o);
    bool Key_004BD4B0(int key, int m);
};
#pragma code_seg(".text$004BD4B0")
bool G229R_Tool::Key_004BD4B0(int key, int m)
{
    if (key == 0x2e)
    {
        if (obj && f2c == 0)
        {
            cRefPtr<G229R_Obj> r(obj);
            obj = 0;
            G229R_Pm *pm = DAT_00b43d10;
            pm->Remove(r->GetPos());
            return true;
        }
    }
    else if (key == 0x24 || key == 0x23)
    {
        if (obj)
        {
            f40 = DAT_00a905a0[(key != 0x24) + f40 * 2];
            G229R_V3 v(DAT_00b21830, DAT_00b21830, DAT_00b21830);
            obj->GetPos()->GetPos(&v);
            Move_004BD320(v, obj);
        }
    }
    return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

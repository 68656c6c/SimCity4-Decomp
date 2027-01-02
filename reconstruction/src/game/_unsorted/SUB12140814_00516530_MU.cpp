extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)
extern float g_b227cc_00516530;
extern float g_b09a14_00516530;
struct C2Vec_00516530 { float x, y, z; __forceinline C2Vec_00516530() { x = g_b227cc_00516530; y = g_b227cc_00516530; z = g_b227cc_00516530; } };
struct C2P_00516530 { float x, y, z; };
struct V3_00516530 { float x, y, z; __forceinline V3_00516530() {} __forceinline V3_00516530(float a, float b, float c) : x(a), y(b), z(c) {} };
struct C2Obj_00516530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(C2Vec_00516530* p); };
struct C2Attr_00516530 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int GetType(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void Update(); virtual void vfn_0x24(); virtual bool IsActive();
    virtual void Pos2(C2Vec_00516530* p); virtual bool HasFlag(int f);
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54();
        virtual void Pos3(C2Vec_00516530* p);
    virtual bool Check(C2Vec_00516530* p, int* id);
        virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
        virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
        virtual void vfn_0x80();
        virtual bool IsOff();
    bool TestAutomataFilter(C2Obj_00516530* o);
    float GetCurrentStrength(void* p, int id);
};
struct C2Node_00516530 { C2Node_00516530* next; C2Node_00516530* prev; C2Attr_00516530* item; };
struct C2List_00516530 { C2Node_00516530* head; };
struct C2Grid_00516530 { C2List_00516530* GetTractByWorldPos(float x, float z); };
struct C2Ctl_00516530 {
    char pad_u1[0x1c]; C2Grid_00516530 grid; char pad_0x1d[0x34 - 0x1d]; char f34[0x55 - 0x34]; char b55;
    C2Attr_00516530* GetCompositeAttractionEffect(C2Obj_00516530* o, C2P_00516530* out, int* outId, float* outS);
};
#pragma code_seg(".text$00516530")
C2Attr_00516530* C2Ctl_00516530::GetCompositeAttractionEffect(C2Obj_00516530* o, C2P_00516530* out, int* outId, float* outS)
{
    C2Attr_00516530* best = 0;
    if (b55 != 0 && o != 0)
    {
        C2Vec_00516530 b;
        C2Vec_00516530 a;
        float bestS = 0.0f;
        o->GetPos(&b);
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        C2List_00516530* l = grid.GetTractByWorldPos(b.x, b.z);
        for (C2Node_00516530* n = l->head->next; n != l->head; n = n->next)
        {
            C2Attr_00516530* at = n->item;
            int id;
            if (at->IsActive() && !at->IsOff() && at->GetType() == 0x6a1628ba &&
                at->Check(&b, &id) && at->TestAutomataFilter(o))
            {
                float s = at->GetCurrentStrength(f34, id);
                at->Update();
                if (at->HasFlag(0x10))
                {
                    at->Pos3(&a);
                }
                else
                {
                    at->Pos2(&a);
                }
                V3_00516530 d(a.x - b.x, 0.0f, a.z - b.z);
                float inv = g_b09a14_00516530 / (float)sqrt(d.x * d.x + (d.y * d.y + d.z * d.z));
                a.x = d.x * inv;
                a.y = d.y * inv;
                a.z = d.z * inv;
                C2P_00516530 t;
                t.x = a.x * s; t.y = a.y * s; t.z = a.z * s;
                out->x += t.x;
                out->y += t.y;
                out->z += t.z;
                float as = (float)fabs(s);
                if (as > bestS)
                {
                    best = at;
                    *outS = s;
                    *outId = id;
                    bestS = as;
                }
            }
        }
    }
    return best;
}
#pragma code_seg()

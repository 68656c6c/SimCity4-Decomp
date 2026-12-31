//@@block 00521C70
#include <string.h>
#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
extern "C" unsigned long __cdecl strtoul(const char*, char**, int);
void __cdecl Free90_00521C70(void*);
template <class T> struct W_prmw_00521C70 { T v; W_prmw_00521C70() {} W_prmw_00521C70(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_00521C70 &operator=(T x) { v = x; return *this; } };
struct Lua_00521C70 { V4 V4 V1 V1 V1 virtual void Pop(int); V4 V4 V4 virtual const char* ToString(int); };
struct LuaRef_00521C70 {
    int f0; cRZString s; long idx; char done; char pad_0xad[3];
    LuaRef_00521C70(Lua_00521C70*, int);
};
struct LuaIt_00521C70 {
    int f0; cRZString s; int idx; char done; char pad_0xad[3];
    LuaIt_00521C70(Lua_00521C70*, const char*);
    void Begin();
    void Next();
};
char __cdecl GetField_00521C70(Lua_00521C70*, const char*, int);
char __cdecl ReadList_00521C70(Lua_00521C70*, void*, int);
char __cdecl ReadArray_00521C70(Lua_00521C70*, void*, int);
char __cdecl ReadStr_00521C70(Lua_00521C70*, const char*, cRZString*, int);
void __cdecl Del5_00521C70(void*);
void* __cdecl New5_00521C70(unsigned);
extern const char* gGroupName_00521C70;
struct G_00521C70 {
    V1 virtual void AddRef();
    char pad_0xad[0x50];
    W_prmw_00521C70<int> trailers; int kph0; unsigned kph1; void* air; void* pd; unsigned img; unsigned src;
};
struct IV_00521C70 { int* b; int* e; int* c; };
struct Pair { char* b; char* e; char* c; G_00521C70* g; char Assign(const char*, const char*, char*); };
struct InsRes_00521C70 { void* n; void* t; char inserted; };
struct GroupHash_00521C70 { int a[4]; unsigned count; void Resize(int); void Insert(InsRes_00521C70*, Pair*);
    __forceinline InsRes_00521C70* InsertUnique(InsRes_00521C70* r, Pair* p) { Resize(count + 1); Insert(r, p); return r; } };
struct Sys_00521C70 {
    char pad_0xad0[0x18]; Lua_00521C70* lua; char pad_0xad1[0x44]; GroupHash_00521C70 ht;
    G_00521C70* ImportSingle_00521C70(cRZString*, int);
    char ImportAir_00521C70(int, void*);
    char ImportHeli_00521C70(int, void*);
    void ImportWater_00521C70(int, void*);
    char ImportPD_00521C70(int, void*);
    char ImportKeys_00521C70(int, G_00521C70*);
    unsigned char ImportGroups();
};
#pragma code_seg(".text$00521C70")
unsigned char Sys_00521C70::ImportGroups()
{
    Lua_00521C70 *c_916;
    Lua_00521C70 *c_619;
    {
        LuaIt_00521C70 it(lua, gGroupName_00521C70);
        it.Begin();
        if (!it.done)
        {
            int *ps_x;
            do
            {
                int a_253 = -2;
                const char* src = lua->ToString(a_253);
                {
                    cRZString s(src);
                    {
                        LuaRef_00521C70 child(lua, -1);
                        {
                            G_00521C70* g = ImportSingle_00521C70(&s, child.idx);
                            G_00521C70* c_665 = g;
                            G_00521C70 * pm_g = c_665;
                            if (pm_g)
                            {
                                {
                                    char al;
                                    Pair pair;
                                    pair.b = 0;
                                    pair.e = 0;
                                    pair.c = 0;
                                    pair.Assign(s.begin(), s.end(), &al);
                                    pair.g = g;
                                    {
                                        InsRes_00521C70 res;
                                        ht.InsertUnique(&res, &pair);
                                        if (pair.b)
                                        {
                                            Free90_00521C70(pair.b);
                                        }
                                        if (res.inserted)
                                        {
                                            g->AddRef();
                                        }
                                    }
                                    Lua_00521C70* c_688 = lua;
                                    if (GetField_00521C70(c_688, "trailers", child.idx))
                                    {
                                        ReadList_00521C70(lua, &pm_g->trailers, -1);
                                        lua->Pop(1);
                                    }
                                    pm_g->kph0 = 0;
                                    {
                                        pm_g->kph1 = 0;
                                    }
                                    c_619 = lua;
                                    if (GetField_00521C70(c_619, "kph", child.idx))
                                    {
                                        IV_00521C70 v;
                                        v.b = 0;
                                        v.e = 0;
                                        v.c = 0;
                                        ReadArray_00521C70(lua, &v, -1);
                                        int* b = v.b;
                                        {
                                            int* e = v.e;
                                            if (b != e)
                                            {
                                                pm_g->kph0 = b[0];
                                            }
                                            if ((unsigned)(e - b) > 1)
                                            {
                                                pm_g->kph1 = b[1];
                                            }
                                        }
                                        lua->Pop(1);
                                        if (v.b)
                                        {
                                            Free90_00521C70(v.b);
                                        }
                                    }
                                    if (pm_g->air)
                                    {
                                        Del5_00521C70(pm_g->air);
                                        pm_g->air = 0;
                                    }
                                    Lua_00521C70* c_258 = lua;
                                    if (GetField_00521C70(c_258, "airplane", child.idx))
                                    {
                                        pm_g->air = New5_00521C70(0xa0);
                                        LuaRef_00521C70 r(lua, -1);
                                        ImportAir_00521C70(r.idx, pm_g->air);
                                        lua->Pop(1);
                                    }
                                    else
                                    {
                                        Lua_00521C70* c_450 = lua;
                                        if (GetField_00521C70(c_450, "helicopter", child.idx))
                                        {
                                            pm_g->air = New5_00521C70(0xa0);
                                            {
                                                LuaRef_00521C70 r(lua, -1);
                                                void* c_18 = pm_g->air;
                                                ImportHeli_00521C70(r.idx, c_18);
                                                lua->Pop(1);
                                            }
                                        }
                                        else
                                        {
                                            c_916 = lua;
                                            if (GetField_00521C70(c_916, "WatercraftDriveParams", child.idx))
                                            {
                                                pm_g->air = New5_00521C70(0xa0);
                                                {
                                                    LuaRef_00521C70 r(lua, -1);
                                                    ImportWater_00521C70(r.idx, pm_g->air);
                                                    lua->Pop(1);
                                                }
                                            }
                                        }
                                    }
                                    if (pm_g->pd)
                                    {
                                        Del5_00521C70(pm_g->pd);
                                        pm_g->pd = 0;
                                    }
                                    Lua_00521C70* c_970 = lua;
                                    Lua_00521C70* c_599 = c_970;
                                    if (!(!(GetField_00521C70(c_599, "playerdrive", child.idx))))
                                    {
                                        pm_g->pd = New5_00521C70(0x94);
                                        LuaRef_00521C70 r(lua, -1);
                                        ImportPD_00521C70(r.idx, (pm_g->pd));
                                        lua->Pop(1);
                                    }
                                    cRZString s2;
                                    ReadStr_00521C70(lua, "csi_image", &s2, child.idx);
                                    pm_g->img = strtoul(s2.ToChar(), 0, 16);
                                    cRZString s3;
                                    ReadStr_00521C70(lua, "source_building", &s3, child.idx);
                                    pm_g->src = strtoul(s3.ToChar(), 0, 16);
                                    {
                                        Lua_00521C70* c_125 = lua;
                                        if (GetField_00521C70(c_125, "key_effects", child.idx))
                                        {
                                            LuaRef_00521C70 r(lua, -1);
                                            ImportKeys_00521C70(r.idx, g);
                                            lua->Pop(1);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                it.Next();
            }
            while (!it.done);
        }
        lua->Pop(1);
    }
    return 1;
}
#pragma code_seg()







// submitted: wave17-e; model Claude Opus 5.5

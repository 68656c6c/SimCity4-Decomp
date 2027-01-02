#include "SC4MessageIDs.h"
struct G165_M_00654180 { virtual void v0(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4(); virtual void S14(unsigned a); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void S30(void *a); virtual void v13(); virtual void v14(); virtual void v15(); virtual void S40(int a); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void S54(int a); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void S68(int a); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void S84(void *a); };
struct G165_O_00654180 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual int G1c(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual unsigned char G80(int a); };
struct G165_D_00654180 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Post(void *m, int a); };
extern G165_D_00654180 *DAT_00b23194;
extern G165_D_00654180 *DAT_00b43ccc;
void __stdcall G165_Pre_00654180(int a, int b);
void *__cdecl G165_New_00654180(unsigned n);
struct G165_Mem_00654180 { G165_M_00654180 *Ctor(); };
struct G165_T_00654180 {
    void PostOccupantMessage(int id, int arg);
};
#pragma code_seg(".text$00654180")
void G165_T_00654180::PostOccupantMessage(int id, int arg)
{
    G165_Pre_00654180(id, arg);
    if (id == static_cast<int>(kSC4MessageInsertOccupant) || id == static_cast<int>(kSC4MessageRemoveOccupant)) {
        if (!DAT_00b23194) DAT_00b23194 = DAT_00b43ccc;
        G165_Mem_00654180 *mem = (G165_Mem_00654180 *)G165_New_00654180(0x2c);
        G165_M_00654180 *m = mem ? mem->Ctor() : 0;
        if (mem && m) m->AddRef();
        G165_O_00654180 *o = (G165_O_00654180 *)this;
        m->S14(id == static_cast<int>(kSC4MessageInsertOccupant) ? kSC4MessageInsertUndergroundOccupant : kSC4MessageRemoveUndergroundOccupant);
        m->S30(this);
        m->S84(this);
        m->S40(o->G80(4));
        m->S54(o->G1c());
        m->S68(arg);
        DAT_00b23194->Post(m, 0);
        m->Release();
    }
}
#pragma code_seg()





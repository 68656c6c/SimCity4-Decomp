#include "cS3DVector3.h"
#ifndef VP_
#define VP_(a,b) a##b
#endif
extern float g_f_b49b48_006DAE30;
struct P16Row_006DAE30 { unsigned char* b; unsigned char* e; unsigned char* cap; };
struct P16Arr_006DAE30 { P16Row_006DAE30* b; };
struct P16Grid_006DAE30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void ToCell(float x, float z, int* cx, int* cz);
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual P16Arr_006DAE30* Cells(); };
struct P16Occ_006DAE30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void GetBox(cS3DVector3* a, cS3DVector3* b); };
struct P16Lot_006DAE30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void GetRect(int* r); };
struct P16LotMgr_006DAE30 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual P16Lot_006DAE30* GetLot(int x, int z, int f); };
extern long g_b49b48_006DAE30;
extern P16LotMgr_006DAE30* g_b43d08_006DAE30;
#pragma code_seg(".text$006DAE30")
void __stdcall P16_Fill_006DAE30(P16Grid_006DAE30* g, P16Occ_006DAE30* occ, unsigned char flag)
{
    cS3DVector3 a(g_f_b49b48_006DAE30, g_f_b49b48_006DAE30, g_f_b49b48_006DAE30);
    cS3DVector3 c(g_f_b49b48_006DAE30, g_f_b49b48_006DAE30, g_f_b49b48_006DAE30);
    {
        P16Arr_006DAE30* arr = g->Cells();
        occ->GetBox(&a, &c);
        int x0, z0, x1, z1;
        g->ToCell(a.x, a.z, &x0, &z0);
        P16Lot_006DAE30* lot = g_b43d08_006DAE30->GetLot(x0, z0, 0);
        if (lot)
        {
            int r[4];
            lot->GetRect(r);
            x0 = r[0];
            z0 = r[1];
            x1 = r[2] + 1;
            z1 = r[3] + 1;
        }
        else
        {
            g->ToCell(c.x, c.z, &x1, &z1);
        }
        for (int x = x0; x < x1; x++)
        {
            for (int z = z0; z < z1; z++)
            {
                arr->b[x].b[z] |= flag;
            }
        }
    }
}
#pragma code_seg()

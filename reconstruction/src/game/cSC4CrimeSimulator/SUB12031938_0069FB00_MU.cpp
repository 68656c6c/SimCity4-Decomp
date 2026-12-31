#include <string.h>
struct VecU69_0069FB00 { unsigned short* b; unsigned short* e; unsigned short* c; };
struct VecF69_0069FB00 { float* b; float* e; float* c; };
struct VVU69_0069FB00 { VecU69_0069FB00* b; VecU69_0069FB00* e; VecU69_0069FB00* c; };
struct VVF69_0069FB00 { VecF69_0069FB00* b; VecF69_0069FB00* e; VecF69_0069FB00* c; };
struct Grid69_0069FB00 {
    virtual void p0(); virtual void p1();
    virtual void Release();
    virtual void p3(); virtual void p4(); virtual void p5(); virtual void p6();
    virtual void p7(); virtual void p8(); virtual void p9(); virtual void p10();
    virtual void p11();
    virtual int Rows();
    virtual int Cols();
    virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19(); virtual void p20(); virtual void p21();
    virtual void p22(); virtual void vfn_0x5c();
    virtual void* Data();
};
struct Src69_0069FB00 {
    virtual void p0(); virtual void p1(); virtual void vfn_0x08(); virtual void p3();
    virtual void p4(); virtual void p5(); virtual void p6(); virtual void p7();
    virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void p14(); virtual void p15(); virtual void p16(); virtual void p17();
    virtual void p18(); virtual void p19();
    virtual void p20(); virtual void p21(); virtual void p22();
    virtual void GetB(Grid69_0069FB00** a, Grid69_0069FB00** b, Grid69_0069FB00** c);
    virtual void vfn_0x60();
    virtual void GetA(Grid69_0069FB00** a, Grid69_0069FB00** b, Grid69_0069FB00** c);
};
extern Src69_0069FB00* g_pSim69_0069FB00;
struct Crime69_0069FB00 {
    unsigned char unknown_0x00[0x9c];
    int hist[3][4];
    void DoCensus();
};
#pragma code_seg(".text$0069FB00")
void Crime69_0069FB00::DoCensus()
{
    Grid69_0069FB00* a[3];
    Grid69_0069FB00* b[3];
    g_pSim69_0069FB00->GetA(&a[0], &a[1], &a[2]);
    g_pSim69_0069FB00->GetB(&b[0], &b[1], &b[2]);
    int k;
    for (k = 0; k < 3; k++)
    {
        Grid69_0069FB00* g = a[k];
        for (int j = 0; j < 4; j++) hist[k][j] = 0;
        VVU69_0069FB00* vu = (VVU69_0069FB00*)g->Data();
        VVF69_0069FB00* vf = (VVF69_0069FB00*)b[k]->Data();
        int rows = g->Rows();
        int cols = g->Cols();
        for (int r = 0; r < rows; r++)
            for (int c = 0; c < cols; c++)
            {
                int bucket = (int)(vf->b[r].b[c] * 0.02f);
                hist[k][bucket] += vu->b[r].b[c];
            }
    }
    for (k = 0; k < 3; k++)
    {
        a[k]->Release();
        b[k]->Release();
    }
}
#pragma code_seg()

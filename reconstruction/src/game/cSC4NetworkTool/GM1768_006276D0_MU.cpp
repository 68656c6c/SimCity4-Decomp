#include <list>
typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Occ2_006276D0 { virtual void vfn_0x00(); virtual void f1();
    virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void f8(void*); };
struct Occ_006276D0 {
  V1 V1 virtual void f2();
  V4 V1 V1 V1 virtual void f10(int);
  virtual void f11(int);
  V16 V1 V1 virtual void f30(int,int);
  V16 V1 virtual Occ2_006276D0* f48();
  V1 V1 virtual void f51(int);
  V16 V4 virtual void f72(int,int);
  void FUN_0061d230();
};
struct M48_006276D0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual char f20(Occ2_006276D0*,int); };
struct Cell_006276D0 { int a; int b; char pad_u1[0x4c]; char m54; char pad_u2[3]; float m58; float m5c; float m60; float m64; };
typedef std::list<Occ_006276D0*> List_006276D0;
struct Tool_006276D0 {
  V16 V16 V16 V4 V1 V1 virtual void f54(Cell_006276D0*,Occ_006276D0**,void*,uint);
  char pad_u3[0x44]; M48_006276D0* m48; char pad_u4[0x1bc]; int m208; char pad_u5[0x158]; int m364;
  void FUN_00624860_006276D0(Occ_006276D0*,int,float*,int,uint);
  void FUN_006272f0_006276D0(int,int,int);
  void InsertHighwayIntersectionPiece(Cell_006276D0* c, List_006276D0* l, char f, int a4, int a5, int a6, int a7, int a8);
};
#pragma code_seg(".text$006276D0")
void Tool_006276D0::InsertHighwayIntersectionPiece(Cell_006276D0* c, List_006276D0* l, char f, int a4, int a5, int a6, int a7, int a8)
{
    Occ_006276D0* occ;
    {
        char x[0x30];
        occ = 0;
        f54(c,&occ,x,0x49c1a034);
        char y[12];
        occ->f48()->f8(y);
        float z[3];
        z[0] = 0;
        z[2] = 0;
        z[1] = 0;
        FUN_00624860_006276D0(occ,a4,z,a5,0xa8434037);
    }
    occ->f30(a4,a5);
    occ->f11(0x2000000);
    occ->f11(0x4000000);
    occ->f10(0x8000000);
    if (c->m60 + c->m58 > c->m64 + c->m5c)
    {
        occ->f10(0x1000000);
    }
    occ->FUN_0061d230();
    if (a8)
    {
        occ->f51(a8);
    }
    FUN_006272f0_006276D0(c->a,c->b,m364);
    if (m48)
    {
        c->m54 = m48->f20(occ->f48(),m208);
    }
    if (f)
    {
        occ->f10(0x10000000);
        occ->f11(0x4000);
    }
    occ->f10(0x500000);
    occ->f72(a6,a7);
    if (l)
    {
        occ->f48()->f1();
        Occ_006276D0 *o = occ;
        l->push_back(o);
    }
    if (occ)
    {
        occ->f2();
    }
}
#pragma code_seg()

#include <map>
struct Item_007F06B0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void s2(); };
struct CV_007F06B0 { virtual void vfn_0x00(); virtual void s1(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void s4(Item_007F06B0*); CV_007F06B0* FUN_0079b500(); };
typedef std::map<unsigned, Item_007F06B0*> RMap7F0_007F06B0;
struct View_007F06B0 { void FUN_007eff40_007F06B0(int a, int b, int c, RMap7F0_007F06B0* m); CV_007F06B0* CreateBuildingMenu(int a, int b, int c, int d, int e); };
void CreateCatalogItemList_0078EF30_007F06B0(RMap7F0_007F06B0*, CV_007F06B0*, unsigned, unsigned, int, int);
#pragma code_seg(".text$007F06B0")
CV_007F06B0* View_007F06B0::CreateBuildingMenu(int a, int b, int c, int d, int e)
{
    RMap7F0_007F06B0 m;
    void* mem = operator new(0x140);
    CV_007F06B0* v = mem ? ((CV_007F06B0*)mem)->FUN_0079b500() : 0;
    v->s1();
    if (d)
        CreateCatalogItemList_0078EF30_007F06B0(&m, v, 0x2a3858e4, 0x4a2b2467, 0, d);
    if (e > 0)
        CreateCatalogItemList_0078EF30_007F06B0(&m, v, 0x2a3858e4, 0x4a2b2466, 0, e);
    FUN_007eff40_007F06B0(a, b, c, &m);
    for (RMap7F0_007F06B0::iterator it = m.begin(); it != m.end(); ++it)
    {
        v->s4((*it).second);
        (*it).second->s2();
    }
    return v;
}
#pragma code_seg()

typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4ViewInputControlCityScroll::Shutdown (mac 00206428, vtable) */

struct I74_4B8ED0 {
    virtual void s0(); virtual void s1(); virtual void Release(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void Remove(int a, int b);
};
struct SC4MarkedCellView_4B8ED0 { void ClearMarkedCells(); };
struct cRZCellMapB_4B8ED0 { ~cRZCellMapB_4B8ED0(); virtual void c0(); };
struct cRZCellMap_4B8ED0 : cRZCellMapB_4B8ED0 { ~cRZCellMap_4B8ED0() {} virtual void c0(); };
struct Region_4B8ED0 { char unknown_0x00[0x10]; cRZCellMap_4B8ED0 map; };
struct Demolish_4B8ED0 {
    char unknown_0x00[0x68];
    Region_4B8ED0 *region;
    char unknown_0x6c[8];
    struct Ref {
        I74_4B8ED0 *p;
        void Clear() { if (p) { I74_4B8ED0 *t = p; p = 0; t->Release(); } }
    } view;
    int id;
    char unknown_0x7c[0x14];
    SC4MarkedCellView_4B8ED0 *marked;
    void ClearSelectedRegion();
};
#pragma code_seg(".text$004B8ED0")
void Demolish_4B8ED0::ClearSelectedRegion()
{
    if (view.p)
    {
        view.p->Remove(id, 0);
        id = 0;
        view.Clear();
    }
    marked->ClearMarkedCells();
    delete region;
    region = 0;
}
#pragma code_seg()





struct Rect_49C_0049CEA0 { int x1, y1, x2, y2; };
extern void* PTR_FUN_00a86364_0049CEA0;
struct CellMap_49C_0049CEA0 {
    void* vt; int d[4];
    CellMap_49C_0049CEA0(int w, int h, const bool& init);
    __forceinline ~CellMap_49C_0049CEA0() { vt = &PTR_FUN_00a86364_0049CEA0; Destroy(); }
    void Destroy();
};
struct I38_49C_0049CEA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void s18(int, Rect_49C_0049CEA0*, int, int, int, int, int, int, int, int, int); };
struct I34_49C_0049CEA0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void s2c(Rect_49C_0049CEA0*, int, int, int, int, int, int, int, int, int); };
struct Obl_49C_0049CEA0 {
    char unknown_0x00[0x2c]; int m2c; char unknown_0x30[4]; I34_49C_0049CEA0* m34; I38_49C_0049CEA0* m38;
    void F(const Rect_49C_0049CEA0* pr, bool flag);
};
#pragma code_seg(".text$0049CEA0")
void Obl_49C_0049CEA0::F(const Rect_49C_0049CEA0* pr, bool flag)
{
    struct { bool t; Rect_49C_0049CEA0 r; } L;
    L.t = true;
    L.r = *pr;
    CellMap_49C_0049CEA0 m(pr->x2 - pr->x1 + 1, pr->y2 - pr->y1 + 1, L.t);
    m38->s18(1, &L.r, 0, 0x2000, 0, m2c, 0, 0, 0, 0, 0);
    if (flag)
    {
        m34->s2c(&L.r, 0, 1, 1, 1, 1, 0, 0, 0, 0);
    }
}
#pragma code_seg()




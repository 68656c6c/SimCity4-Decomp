extern void *PTR_FUN_00a86364_004DBD40;
struct Pt4DB_004DBD40 { int x, y; Pt4DB_004DBD40() {} Pt4DB_004DBD40(const Pt4DB_004DBD40& o) : x(o.x), y(o.y) {} };
struct CM4DB_004DBD40 { void *vt; void Dtor_00441a60_004DBD40();
    __forceinline void Destroy() { vt = &PTR_FUN_00a86364_004DBD40; Dtor_00441a60_004DBD40(); } };
struct Rg4DB_004DBD40 { char unknown_0x00[0x10]; CM4DB_004DBD40 cm; };
struct Ui4DB_004DBD40 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual void Merge(Rg4DB_004DBD40 *, void *, Pt4DB_004DBD40 *, Rg4DB_004DBD40 **); };
extern Ui4DB_004DBD40 *DAT_00b43db0_004DBD40;
struct Zone4DB_004DBD40 {
    char unknown_0x00[0x3c]; void *x3c; char unknown_0x40[4]; Pt4DB_004DBD40 p44; Pt4DB_004DBD40 p4c; float x54; Rg4DB_004DBD40 *x58;
    Rg4DB_004DBD40 *FloodFillRegion_004daa20_004DBD40(Pt4DB_004DBD40 p);
    char ComputeAndMarkSelectedArea_004db240_004DBD40();
    void DoCursorUpdate();
};
#pragma code_seg(".text$004DBD40")
void Zone4DB_004DBD40::DoCursorUpdate()
{
    if (p4c.x == p44.x && p4c.y == p44.y) {
        if (x54 > 750.0f && x58 == 0) {
            x58 = FloodFillRegion_004daa20_004DBD40(p44);
            if (x58 && x3c) {
                Pt4DB_004DBD40 p = p44;
                Rg4DB_004DBD40 *out = 0;
                DAT_00b43db0_004DBD40->Merge(x58, x3c, &p, &out);
                Rg4DB_004DBD40 *r = x58;
                if (r) { r->cm.Destroy(); operator delete(r); }
                x58 = out;
            }
            ComputeAndMarkSelectedArea_004db240_004DBD40();
        }
    } else {
        x54 = 0;
        Rg4DB_004DBD40 *r = x58;
        if (r) { r->cm.Destroy(); operator delete(r); x58 = 0; }
    }
}
#pragma code_seg()








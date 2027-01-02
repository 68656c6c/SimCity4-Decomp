struct Cell_72AAC0_0072AAC0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual unsigned Flags() = 0; virtual void g0_0072AAC0() = 0; virtual void g1_0072AAC0() = 0; virtual void g2_0072AAC0() = 0; virtual void Act() = 0; };
struct View_72AAC0_0072AAC0 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0;
    virtual void At(float x, float z) = 0; };
struct Row_72AAC0_0072AAC0 { Cell_72AAC0_0072AAC0 **cells; int a, b; };
struct Grid_72AAC0_0072AAC0 {
    char unknown_0x00[0x30];
    View_72AAC0_0072AAC0 *view;
    char pad_0x34[0x50 - 0x34];
    Row_72AAC0_0072AAC0 *rows;
    void GetLotSavvyCellAltitude(int x, int z, bool *hit);
};
#pragma code_seg(".text$0072AAC0")
void Grid_72AAC0_0072AAC0::GetLotSavvyCellAltitude(int x, int z, bool *hit)
{
    Cell_72AAC0_0072AAC0 *c = rows[x].cells[z];
    if (c && (c->Flags() & 1)) {
        if (hit)
            *hit = true;
        c->Act();
        return;
    }
    if (hit)
        *hit = false;
    view->At(((float)x + 0.5f) * 16.0f, ((float)z + 0.5f) * 16.0f);
}
#pragma code_seg()

//@@block 00735720
struct Rect20 { int x0, y0, x1, y1; };
struct TerrainView3D20 {
    char DrawOverlayWaterRectDynamic(Rect20 r, int a);
    char DrawOverlayWaterRect(Rect20 r, int a);
    void DrawSubsetExtInView(int a, int vb, Rect20 r);
    void DrawSubsetExtInDraw(int a, int vb, Rect20 r);
    void DrawSubsetInView(Rect20 r, int a);
    void DrawSubsetInDraw(Rect20 r, int a);
};
struct OverlayMgr20 {
    char pad_0xad0[0x15]; char b15; char b16; char pad_0x17[0x8c - 0x17];
    TerrainView3D20* view; int f90; int vb;
    void DrawRect(int a, const Rect20* r);
};
#pragma code_seg(".text$00735720")
void OverlayMgr20::DrawRect(int a, const Rect20* r)
{
    Rect20 t = *r;
    t.x1++; t.y1++;
    if (b16) {
        if (b15) view->DrawOverlayWaterRectDynamic(t, a);
        else view->DrawOverlayWaterRect(t, a);
        return;
    }
    if (vb) {
        if (b15) view->DrawSubsetExtInView(a, vb, t);
        else view->DrawSubsetExtInDraw(a, vb, t);
        return;
    }
    if (b15) view->DrawSubsetInView(t, a);
    else view->DrawSubsetInDraw(t, a);
}
#pragma code_seg()








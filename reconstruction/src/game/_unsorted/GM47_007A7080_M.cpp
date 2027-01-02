struct G47R_007A7080 { virtual void v0(); virtual void AddRef(); virtual void Release(); };
struct G47O_007A7080 { char unknown_0x00[0x1c]; G47R_007A7080 *p; char unknown_0x20[6]; char flag; void SetOverlay(G47R_007A7080 *n); };
#pragma code_seg(".text$007A7080")
void G47O_007A7080::SetOverlay(G47R_007A7080 *n)
{
    G47R_007A7080 *old = p;
    if (n != old) {
        if (n) n->AddRef();
        p = n;
        if (old) old->Release();
    }
    flag = 1;
}
#pragma code_seg()

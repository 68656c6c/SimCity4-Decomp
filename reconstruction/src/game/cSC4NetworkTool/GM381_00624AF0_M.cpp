struct S_00624AF0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void M10(int v); };
struct Hd_00624AF0 { char pad_u1[0x30]; char *arr; };
struct C_00624AF0 {
    char unknown_0x00[0x358]; Hd_00624AF0 *h;
    void F(S_00624AF0 *s, int i);
};
#pragma code_seg(".text$00624AF0")
void C_00624AF0::F(S_00624AF0 *s, int i)
{
    s->M10(*(int *)(h->arr + i * 0x178 + 0x15c));
}
#pragma code_seg()


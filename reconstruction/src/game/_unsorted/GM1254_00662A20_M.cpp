struct gm1254_A662 { void Sub(void *a, int b, int c, void *d); };
extern void *PTR_FUN_00a80810;
struct gm1254_B662 { void *vt; int pad[3]; int f10; int f14; gm1254_B662 *FUN_00662a20(char *src, int *p3); };
#pragma code_seg(".text$00662A20")
gm1254_B662 *gm1254_B662::FUN_00662a20(char *src, int *p3)
{
    void *a = src ? src + 4 : 0;
    ((gm1254_A662 *)((char *)this + 4))->Sub(a, 0, -1, &src);
    vt = &PTR_FUN_00a80810;
    f10 = 0;
    f14 = *p3;
    return this;
}
#pragma code_seg()


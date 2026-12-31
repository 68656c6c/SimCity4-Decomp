struct G290A_00680DE0 { void Sub(void *a, int b, int c, void *d); };
struct G290I_00680DE0 { virtual void v0(); virtual void v1(); };
extern void *PTR_FUN_00a80810;
struct G290B_00680DE0 { void *vt; int pad[3]; int f10; G290I_00680DE0 *f14; G290B_00680DE0 *FUN_00680de0(G290B_00680DE0 *src); };
#pragma code_seg(".text$00680DE0")
G290B_00680DE0 *G290B_00680DE0::FUN_00680de0(G290B_00680DE0 *src)
{
    void *a = src ? (char *)src + 4 : 0;
    G290B_00680DE0 *p = src;
    ((G290A_00680DE0 *)((char *)this + 4))->Sub(a, 0, -1, &src);
    vt = &PTR_FUN_00a80810;
    f10 = 0;
    G290I_00680DE0 *o = p->f14;
    f14 = o;
    if (!o)
    {
        return this;
    }
    o->v1();
    return this;
}
#pragma code_seg()

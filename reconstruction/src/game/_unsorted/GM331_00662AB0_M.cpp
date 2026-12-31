struct G331A_00662AB0 { void Sub(void *a, int b, int c, void *d); };
struct G331I_00662AB0 { virtual void v0(); virtual void v1(); };
extern void *PTR_FUN_00a80810;
struct G331B_00662AB0 { void *vt; int pad[3]; int f10; G331I_00662AB0 *f14; G331B_00662AB0 *FUN_00662ab0(G331B_00662AB0 *src); };
#pragma code_seg(".text$00662AB0")
G331B_00662AB0 *G331B_00662AB0::FUN_00662ab0(G331B_00662AB0 *src)
{
    void *a = src ? (char *)src + 4 : 0;
    G331B_00662AB0 *p = src;
    ((G331A_00662AB0 *)((char *)this + 4))->Sub(a, 0, -1, &src);
    vt = &PTR_FUN_00a80810;
    f10 = 0;
    f14 = p->f14;
    return this;
}
#pragma code_seg()

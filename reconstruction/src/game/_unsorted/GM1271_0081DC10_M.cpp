struct G1271_S81D { char unknown_0x00[12]; void Init_004089B0(G1271_S81D *p, unsigned a, unsigned b, void *r); };
struct G1271_W81D { void *vt; };
struct G1271_R81D { int a, b, c; };
struct G1271_C81D : G1271_W81D, G1271_S81D { int f10; G1271_R81D r; G1271_C81D *FUN_0081dc10(G1271_C81D *src); };
extern void *PTR_FUN_00a80810;
#pragma code_seg(".text$0081DC10")
G1271_C81D *G1271_C81D::FUN_0081dc10(G1271_C81D *src)
{
    G1271_S81D *a = src;
    G1271_C81D *p = src;
    ((G1271_S81D *)((char *)this + 4))->Init_004089B0(a, 0, (unsigned)-1, &src);
    vt = &PTR_FUN_00a80810;
    f10 = 0;
    r = p->r;
    return this;
}
#pragma code_seg()

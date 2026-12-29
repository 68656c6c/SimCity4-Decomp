//@@block 0066EB30
#define FLD_0066EB30(t, o) (*(t *)((char *)this + (o)))
void *FUN_0090cf54_0066EB30(unsigned);
struct G357MapA_0066EB30 { int endn; void Find_00497520(int *out, int *key); int *Idx_00497A00(int *key); };
extern G357MapA_0066EB30 DAT_00b46924_0066EB30;
struct G357Sub_0066EB30 { void Init_005fde50(int); };
struct G357Node_0066EB30 { char color; int parent; G357Node_0066EB30 *left, *right; int k, v; };
struct G357Tree_0066EB30 {
    G357Node_0066EB30 *hdr; int cnt;
    __forceinline void Init() {
        hdr = 0;
        hdr = (G357Node_0066EB30 *)FUN_0090cf54_0066EB30(0x18);
        cnt = 0;
        hdr->color = 0;
        hdr->parent = 0;
        hdr->left = hdr;
        hdr->right = hdr;
    }
};
struct G357C_0066EB30 {
    void Base_0099d938_0066EB30();
    G357C_0066EB30 *Ctor(int a, int b);
    __forceinline void Z4_0066EB30() { FLD_0066EB30(int, 0xd8) = 0; FLD_0066EB30(int, 0xdc) = 0; FLD_0066EB30(int, 0xe0) = 0; FLD_0066EB30(int, 0xe4) = 0; }
};
#pragma code_seg(".text$0066EB30")
G357C_0066EB30 *G357C_0066EB30::Ctor(int a, int b)
{
    Base_0099d938_0066EB30();
    FLD_0066EB30(unsigned, 0) = 0xaae270;
    Z4_0066EB30();
    ((G357Tree_0066EB30 *)((char *)this + 0xe8))->Init();
    FLD_0066EB30(int, 0xf4) = 0;
    ((G357Sub_0066EB30 *)((char *)this + 0xf8))->Init_005fde50(0);
    FLD_0066EB30(int, 0x114) = a;
    DAT_00b46924_0066EB30.Find_00497520(&a, &b);
    if (a == DAT_00b46924_0066EB30.endn) {
        FLD_0066EB30(int, 0xd8) = -1;
        return this;
    }
    FLD_0066EB30(int, 0xd8) = *DAT_00b46924_0066EB30.Idx_00497A00(&b);
    return this;
}
#pragma code_seg()







// submitted: wave1-d; model claude-opus-5-5

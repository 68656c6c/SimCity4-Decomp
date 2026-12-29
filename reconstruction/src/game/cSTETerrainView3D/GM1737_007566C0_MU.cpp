//@@block 007566C0
struct G173_R_007566C0_007566C0 { int a, b, c, d; void Union(const G173_R_007566C0_007566C0 *x, const G173_R_007566C0_007566C0 *y); };
struct G173_I_007566C0_007566C0 {
    virtual void v0_007566C0();
    virtual void v1_007566C0();
    virtual void v2_007566C0();
    virtual void v3();
    virtual void v4();
    virtual void v5_007566C0();
    virtual void v6_007566C0();
    virtual void v7_007566C0();
    virtual void v8_007566C0();
    virtual void v9_007566C0();
    virtual void v10_007566C0();
    virtual void v11_007566C0();
    virtual void v12_007566C0();
    virtual void Set(int x);
};
extern int DAT_00b4c708, DAT_00b4c744, DAT_00b4c748_007566C0;
struct G173_007566C0_007566C0 {
    char pad_0xad0[0x0c];
    G173_I_007566C0_007566C0 sub;
    char pad_0x10[0x48 - 0x10];
    char flag;
    char pad_0xad2[3];
    G173_R_007566C0_007566C0 r;
    void Fn00751c80_007566C0(void *p);
    void Do(char *p);
};
#pragma code_seg(".text$007566C0")
void G173_007566C0_007566C0::Do(char *p)
{
    DAT_00b4c708 = *(int *)(p + 0x18);
    sub.Set(0);
    G173_R_007566C0_007566C0 q;
    q.a = 0; q.b = 0; q.c = DAT_00b4c744; q.d = DAT_00b4c748_007566C0;
    if (flag) {
        r = q;
        flag = 0;
    } else {
        r.Union(&r, &q);

    }
    Fn00751c80_007566C0(p);
}
#pragma code_seg()




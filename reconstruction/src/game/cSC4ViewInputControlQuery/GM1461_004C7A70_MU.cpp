//@@block 004C7A70
struct M304_004C7A70 {
    virtual void v0_004C7A70();
    virtual void v1_004C7A70();
    virtual void v2_004C7A70();
    virtual void v3();
    virtual void v4();
    virtual void v5_004C7A70();
    virtual void v6_004C7A70();
    virtual void v7_004C7A70();
    virtual void v8_004C7A70();
    virtual void v9_004C7A70();
    virtual void v10_004C7A70();
    virtual void v11_004C7A70();
    virtual void v12_004C7A70();
    virtual void v13_004C7A70();
    virtual void v14_004C7A70();
    virtual void v15_004C7A70();
    virtual void v16_004C7A70();
    virtual void v17_004C7A70();
    virtual void v18_004C7A70();
    virtual void E19(int, void*, void*, int);
    virtual void v20_004C7A70();
    virtual void v21_004C7A70();
    virtual void v22_004C7A70();
    virtual void v23_004C7A70();
    virtual void v24_004C7A70();
    virtual void v25_004C7A70();
    virtual char E26(int, void*);
    virtual void v27_004C7A70();
};
extern M304_004C7A70 *DAT_00b43da4_004C7A70;
void *__cdecl New304_004C7A70(unsigned n);   // 0x0090CF54
void __cdecl Del304_004C7A70(void *p);   // 0x0090CF63
void __cdecl Sub_004C3C50_004C7A70(int, int, int *);
void __cdecl Sub_004C6E30_004C7A70(int, int, int, int, int, int, int, int, void *, void *, int);
extern int G304_004C7A70[];   // 0x00B096DC
struct B304_004C7A70 {
    char *first, *last, *cap;
    B304_004C7A70() {
        first = 0; last = 0; cap = 0;
        first = (char *)New304_004C7A70(8);
        last = first;
        cap = first + 8;
        *first = 0;
    }
    ~B304_004C7A70() { if (first) Del304_004C7A70(first); }
};
struct O304_004C7A70 : B304_004C7A70 {
    virtual void vf_004C7A70();
    int f10;
    int pad14[5];
    int f28; float f2c; int f30;
    float f34;
    int f38, f3c;
    O304_004C7A70() {
        f10 = 0; f28 = 0; f2c = 0; f34 = 0;
    }
    ~O304_004C7A70() {}
};
extern const float DAT_00a90978_004C7A70;   // 12582912.0f
#pragma code_seg(".text$004C7A70")
char __cdecl G304_004C7A70_004C7A70(int a, int b, char flag, int id)
{
    O304_004C7A70 o;
    if (DAT_00b43da4_004C7A70->E26(id, &o))
    {
        if (flag != 0)
        {
            union { float f; int i; } u;
            u.f = o.f2c * 100.0f + DAT_00a90978_004C7A70;
            Sub_004C6E30_004C7A70(a, b, 1, 0, u.i - 0x4b400000, o.f30, 0, id, (void *)0x004C7A70, &G304_004C7A70[0], G304_004C7A70[4]);
            return 1;
        }
        else
        {
            {
                int t;
                Sub_004C3C50_004C7A70(a, b, &t);
                o.f2c = (float)t * 0.01f;
            }
            DAT_00b43da4_004C7A70->E19(id, &o.f2c, &o.f34, 1);
        }
        return 1;
    }
    return 0;
}
#pragma code_seg()














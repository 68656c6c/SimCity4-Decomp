//@@block 0052C0E0
struct G224A_I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual int Kind(); };
struct G224A_J { virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual bool Has(int); };
struct G224A_S {
    char pad_0xad0[0x9f4]; G224A_I *a; char pad_0x9f8[0xa48-0x9f8]; int cur; char pad_0xad2[4]; G224A_J *b; char pad_0xa54[0xae4-0xa54]; int m;
    bool F_52bbc0();
    void F_524c40(int);
    int F_52ad00(int);
    void F_528580(int);
    int H();
};
#pragma code_seg(".text$0052C0E0")
int G224A_S::H()
{
    int r = cur;
    if (m == -2) {
        switch (a->Kind()) {
        case 1: r = 2; break;
        case 3:
            if (!F_52bbc0()) r = 1;
        }
    } else {
        G224A_J* j = b;
        if (j && (j->Has(0x5005) || b->Has(0x5006))) {
            int x = F_52ad00(1);
            if (x == 0) F_528580(x);
        }
    }
    F_524c40(r);
    return r;
}
#pragma code_seg()






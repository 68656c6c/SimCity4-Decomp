#include <vector>
struct K78_Rect_0078CDB0 { int a, b, c, d; };
struct K78_Wc_0078CDB0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43();
    virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual K78_Rect_0078CDB0 *MC0();                   // +0xc0
};
struct K78_Win_0078CDB0 { virtual void d0(); virtual void d1(); virtual void d2();
    virtual K78_Win_0078CDB0 *M0C();                    // +0x0c
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13();
    virtual void M38(void *p);                 // +0x38
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33();
    virtual K78_Wc_0078CDB0 *M88(unsigned id);          // +0x88
};
struct K78_Wd_0078CDB0 {
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void d36(); virtual void d37(); virtual void d38(); virtual void d39();
    virtual void d40(); virtual void d41(); virtual void d42(); virtual void d43();
    virtual void d44(); virtual void d45(); virtual void d46(); virtual void d47();
    virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
    virtual void vfn_0xd0(); virtual void vfn_0xd4();
    virtual void MD8(K78_Rect_0078CDB0 *r);             // +0xd8
};
struct K78_Ctl_0078CDB0 {
    virtual void d0(); virtual void d1();
    virtual void Release();                    // +0x08
    virtual K78_Wd_0078CDB0 *M0C();                     // +0x0c
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13();
    virtual void M38(void *p);                 // +0x38
    virtual void d15(); virtual void d16(); virtual void d17(); virtual void d18();
    virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void M70(unsigned f);              // +0x70
};
struct K78_Com_0078CDB0 { virtual void d0(); virtual void d1(); virtual void d2();
    virtual bool GetClassObject(unsigned clsid, unsigned iid, void **out);   // +0x0c
};
K78_Com_0078CDB0 *k78_gzcom_0078CDB0();                          // 0x90DDF1
struct K78_G_0078CDB0 { char unknown_0x00[0x4a0]; unsigned key; };
extern K78_G_0078CDB0 *g78_3cd8_0078CDB0;                        // 0xB43CD8
extern bool g78_dfd0_0078CDB0;                          // 0xB4DFD0
struct K78_Tip_0078CDB0 { int a, b; unsigned c; };
struct K78_T_0078CDB0;
void __cdecl k78_load_0078CDB0(K78_T_0078CDB0 *t);               // 0x78CC70
struct K78_T_0078CDB0 {
    int f0, f4;
    std::vector<K78_Tip_0078CDB0> tips;
    unsigned idx;
    K78_Win_0078CDB0 *win;
    K78_Ctl_0078CDB0 *f1c;
    void GoTo_0078CDB0(K78_Tip_0078CDB0 *t);                     // 0x78CA40
    void InitDialog();
};
#pragma code_seg(".text$0078CDB0")
void K78_T_0078CDB0::InitDialog()
{
    if (!win)
        return;
    g78_dfd0_0078CDB0 = true;
    K78_Wc_0078CDB0 *w = win->M0C()->M88(0xaa3be17e);
    if (w) {
        K78_Com_0078CDB0 *com = k78_gzcom_0078CDB0();
        if (f1c) {
            K78_Ctl_0078CDB0 *t = f1c;
            f1c = 0;
            t->Release();
        }
        if (com->GetClassObject(0xaa12e5f5, 0x4a11fd4a, (void **)&f1c)) {
            K78_Rect_0078CDB0 r = *w->MC0();
            f1c->M0C()->MD8(&r);
            f1c->M70(0x40);
            f1c->M70(4);
            f1c->M70(8);
            K78_Ctl_0078CDB0 *c = f1c;
            win->M0C()->M38(c->M0C());
        }
    }
    k78_load_0078CDB0(this);
    K78_G_0078CDB0 *g = g78_3cd8_0078CDB0;
    if (!tips.empty()) {
        unsigned i = 0;
        unsigned n = tips.size();
        for (; i < n; i++) {
            if (tips[i].c == g->key) {
                idx = i;
                break;
            }
        }
    }
    if (!tips.empty()) {
        if (idx + 1 < tips.size())
            ++idx;
        else
            idx = 0;
        GoTo_0078CDB0(&tips[idx]);
    }
}
#pragma code_seg()

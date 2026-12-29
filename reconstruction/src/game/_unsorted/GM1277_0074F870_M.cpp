//@@block 0074F870
int FUN_0090cf63(...);

#pragma code_seg(".text$0074F870")
struct gm1277_Tag_74F870 {};
void __cdecl gm1277_Destr_74F870(void *first, void *last, gm1277_Tag_74F870 *t);
struct gm1277_M_74F870 { void *p; int a, b; };
struct gm1277_Val_74F870 {
    unsigned key; int pad[3]; gm1277_M_74F870 x; gm1277_M_74F870 v;
    ~gm1277_Val_74F870() {
        gm1277_Tag_74F870 t;
        gm1277_Destr_74F870(v.p, (void *)v.a, &t);
        if (v.p) FUN_0090cf63(v.p);
        if (x.p) FUN_0090cf63(x.p);
    }
};
struct gm1277_N_74F870 { int c; gm1277_N_74F870 *parent; gm1277_N_74F870 *left; gm1277_N_74F870 *right; gm1277_Val_74F870 v; };
gm1277_N_74F870 *gm1277_Reb_74F870(gm1277_N_74F870 *z, gm1277_N_74F870 **p, gm1277_N_74F870 **l, gm1277_N_74F870 **r);
inline void gm1277_Destroy_74F870(gm1277_Val_74F870 *p) { p->~gm1277_Val_74F870(); }
inline void gm1277_Put_74F870(gm1277_N_74F870 *p) { if (p) FUN_0090cf63(p); }
struct gm1277_T_74F870 {
    gm1277_N_74F870 *head; int size;
    void Clear(gm1277_N_74F870 *n);
    void Erase(gm1277_N_74F870 *first, gm1277_N_74F870 *last);
};
void gm1277_T_74F870::Erase(gm1277_N_74F870 *first, gm1277_N_74F870 *last)
{
    if (first == head->left && last == head) {
        if (size != 0) {
            Clear(head->parent);
            head->left = head;
            head->parent = 0;
            head->right = head;
            size = 0;
        }
        return;
    }
    while (first != last) {
        gm1277_N_74F870 *cur = first;
        if (first->right) {
            first = first->right;
            while (first->left) first = first->left;
        } else {
            gm1277_N_74F870 *y = first->parent;
            while (first == y->right) { first = y; y = y->parent; }
            if (first->right != y) first = y;
        }
        gm1277_N_74F870 *d = gm1277_Reb_74F870(cur, &head->parent, &head->left, &head->right);
        gm1277_Destroy_74F870(&d->v);
        gm1277_Put_74F870(d);
        --size;
    }
}
#pragma code_seg()





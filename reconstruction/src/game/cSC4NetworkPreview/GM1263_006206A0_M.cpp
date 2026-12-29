//@@block 006206A0

#pragma code_seg(".text$006206A0")
struct Tex_006206A0 { void Release(); };
struct Val_006206A0 { char pad_0xad[0x6c]; Tex_006206A0 *tex; ~Val_006206A0() { if (tex) tex->Release(); } };
struct N_006206A0 { int c; N_006206A0 *parent; N_006206A0 *left; N_006206A0 *right; Val_006206A0 v; };
N_006206A0 *Reb_006206A0(N_006206A0 *z, N_006206A0 **p, N_006206A0 **l, N_006206A0 **r);
void Free_006206A0(void *p);
inline void Destroy_006206A0(Val_006206A0 *p) { p->~Val_006206A0(); }
inline void Put_006206A0(N_006206A0 *p) { if (p) Free_006206A0(p); }
struct T_006206A0 {
    N_006206A0 *head; int size;
    void Clear(N_006206A0 *n);
    void Erase(N_006206A0 *first, N_006206A0 *last);
};
void T_006206A0::Erase(N_006206A0 *first, N_006206A0 *last)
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
        N_006206A0 *cur = first;
        if (first->right) {
            first = first->right;
            while (first->left) first = first->left;
        } else {
            N_006206A0 *y = first->parent;
            while (first == y->right) { first = y; y = y->parent; }
            if (first->right != y) first = y;
        }
        N_006206A0 *d = Reb_006206A0(cur, &head->parent, &head->left, &head->right);
        Destroy_006206A0(&d->v);
        Put_006206A0(d);
        --size;
    }
}
#pragma code_seg()









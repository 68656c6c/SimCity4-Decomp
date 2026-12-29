//@@block 006773F0
int FUN_0090cf63(...);

#pragma code_seg(".text$006773F0")
struct M_006773F0 { void *p; int a, b; };
struct Val_006773F0 { M_006773F0 x; M_006773F0 y; ~Val_006773F0() { if (y.p) FUN_0090cf63(y.p); if (x.p) FUN_0090cf63(x.p); } };
struct N_006773F0 { int c; N_006773F0 *parent; N_006773F0 *left; N_006773F0 *right; Val_006773F0 v; };
N_006773F0 *Reb_006773F0(N_006773F0 *z, N_006773F0 **p, N_006773F0 **l, N_006773F0 **r);
inline void Destroy_006773F0(Val_006773F0 *p) { p->~Val_006773F0(); }
inline void Put_006773F0(N_006773F0 *p) { if (p) FUN_0090cf63(p); }
struct T_006773F0 {
    N_006773F0 *head; int size;
    void Clear(N_006773F0 *n);
    void Erase(N_006773F0 *first, N_006773F0 *last);
};
void T_006773F0::Erase(N_006773F0 *first, N_006773F0 *last)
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
        N_006773F0 *cur = first;
        if (first->right) {
            first = first->right;
            while (first->left) first = first->left;
        } else {
            N_006773F0 *y = first->parent;
            while (first == y->right) { first = y; y = y->parent; }
            if (first->right != y) first = y;
        }
        N_006773F0 *d = Reb_006773F0(cur, &head->parent, &head->left, &head->right);
        Destroy_006773F0(&d->v);
        Put_006773F0(d);
        --size;
    }
}
#pragma code_seg()








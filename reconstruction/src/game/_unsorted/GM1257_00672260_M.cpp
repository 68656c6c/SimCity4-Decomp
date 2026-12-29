//@@block 00672260
int FUN_0090cf63(...);

struct N1257_00672260 { int c; N1257_00672260 *parent; N1257_00672260 *left; N1257_00672260 *right; };
struct M1257_00672260 { N1257_00672260 *head; int count; void Free_0066f6a0(N1257_00672260 *n); };
struct T1257_00672260 { int a; int b; T1257_00672260 *next; T1257_00672260 *sub; int pad[1]; M1257_00672260 m; };
struct O1257_00672260 { void F(T1257_00672260 *n); };
#pragma code_seg(".text$00672260")
void O1257_00672260::F(T1257_00672260 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T1257_00672260 *nx = n->next;
        M1257_00672260 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_0066f6a0(mp->head->parent);
            mp->head->left = mp->head;
            mp->head->parent = 0;
            mp->head->right = mp->head;
            mp->count = 0;
        }
        if (mp->head != 0)
        {
            FUN_0090cf63(mp->head);
        }
        FUN_0090cf63(n);
        n = nx;
    }
}
#pragma code_seg()



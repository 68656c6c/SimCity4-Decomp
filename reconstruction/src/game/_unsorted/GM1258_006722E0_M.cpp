//@@block 006722E0
int FUN_0090cf63(...);

#pragma code_seg(".text$006722E0")
struct N6722 { int c; N6722 *parent; N6722 *left; N6722 *right; };
struct M6722 { N6722 *head; int count; void Free_0066f6f0(N6722 *n); };
struct T6722 { int a; int b; T6722 *next; T6722 *sub; int pad[1]; M6722 m; };
struct O6722 { void F(T6722 *n); };
void O6722::F(T6722 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T6722 *nx = n->next;
        M6722 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_0066f6f0(mp->head->parent);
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





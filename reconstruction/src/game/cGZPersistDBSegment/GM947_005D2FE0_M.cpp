//@@block 005D2FE0
int FUN_0090cf63(...);

#pragma code_seg(".text$005D2FE0")
struct N5D2 { int c; N5D2 *parent; N5D2 *left; N5D2 *right; };
struct M5D2 { N5D2 *head; int count; void Free_005d2880(N5D2 *n); };
struct T5D2 { int a; int b; T5D2 *next; T5D2 *sub; int pad[3]; M5D2 m; };
struct O5D2 { void F(T5D2 *n); };
void O5D2::F(T5D2 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T5D2 *nx = n->next;
        M5D2 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_005d2880(mp->head->parent);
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





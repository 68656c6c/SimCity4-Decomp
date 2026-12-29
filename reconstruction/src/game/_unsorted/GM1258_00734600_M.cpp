//@@block 00734600
int FUN_0090cf63(...);

#pragma code_seg(".text$00734600")
struct N7346 { int c; N7346 *parent; N7346 *left; N7346 *right; };
struct M7346 { N7346 *head; int count; void Free_00734580(N7346 *n); };
struct T7346 { int a; int b; T7346 *next; T7346 *sub; int pad[1]; M7346 m; };
struct O7346 { void F(T7346 *n); };
void O7346::F(T7346 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T7346 *nx = n->next;
        M7346 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_00734580(mp->head->parent);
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





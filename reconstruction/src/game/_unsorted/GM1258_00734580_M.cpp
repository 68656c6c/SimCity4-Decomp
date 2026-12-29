//@@block 00734580
int FUN_0090cf63(...);

#pragma code_seg(".text$00734580")
struct N7345 { int c; N7345 *parent; N7345 *left; N7345 *right; };
struct M7345 { N7345 *head; int count; void Free_00732830(N7345 *n); };
struct T7345 { int a; int b; T7345 *next; T7345 *sub; int pad[1]; M7345 m; };
struct O7345 { void F(T7345 *n); };
void O7345::F(T7345 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T7345 *nx = n->next;
        M7345 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_00732830(mp->head->parent);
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





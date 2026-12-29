//@@block 0070C3F0
int FUN_0090cf63(...);

#pragma code_seg(".text$0070C3F0")
struct N70C3 { int c; N70C3 *parent; N70C3 *left; N70C3 *right; };
struct M70C3 { N70C3 *head; int count; void Free_0070be40(N70C3 *n); };
struct T70C3 { int a; int b; T70C3 *next; T70C3 *sub; int pad[1]; M70C3 m; };
struct O70C3 { void F(T70C3 *n); };
void O70C3::F(T70C3 *n)
{
    while (n != 0)
    {
        F(n->sub);
        T70C3 *nx = n->next;
        M70C3 *mp = &n->m;
        if (mp->count != 0)
        {
            mp->Free_0070be40(mp->head->parent);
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





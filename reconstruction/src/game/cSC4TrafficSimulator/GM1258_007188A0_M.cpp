//@@block 007188A0
int FUN_0090cf63(...);

#pragma code_seg(".text$007188A0")
struct N7188 { N7188 *next; unsigned key; int pad8[7]; void *data; };
struct T7188 { int pad0; N7188 **b; N7188 **e; int padc; unsigned count; void Erase(N7188 **pn); };
void T7188::Erase(N7188 **pn)
{
    N7188 *n = *pn;
    if (n)
    {
        N7188 ** c_89 = *(N7188 ** volatile*)&b;
        unsigned i = n->key % (unsigned)(e - c_89);
        N7188 *cur = b[i];
        N7188 * c_117 = n;
        if (cur == c_117)
        {
            b[i] = cur->next;
            if (cur->data)
            {
                FUN_0090cf63(cur->data);
            }
            FUN_0090cf63(cur);
            count--;
        }
        else
        {
            N7188 *nx;
            nx = cur->next;
            while (nx)
            {
                if (nx == n)
                {
                    cur->next = nx->next;
                    if (nx->data)
                    {
                        FUN_0090cf63(nx->data);
                    }
                    FUN_0090cf63(nx);
                    count--;
                    return;
                }
                cur = nx;
                nx = nx->next;
            }
        }
    }
}
#pragma code_seg()





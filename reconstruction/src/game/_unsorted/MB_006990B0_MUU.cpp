//@@block 006990B0
int FUN_0090cf63_006990B0_006990B0(...);

struct G699T_006990B0_006990B0 { int *head; int size; void F(int); };
struct G699C_006990B0_006990B0 { void Erase(int arg1); };
#pragma code_seg(".text$006990B0")
void G699C_006990B0_006990B0::Erase(int arg1)
{
    while (arg1 != 0)
    {
        Erase(*(int *)(arg1 + 0xc));
        int nx = *(int *)(arg1 + 8);
        G699T_006990B0_006990B0 *t = (G699T_006990B0_006990B0 *)(arg1 + 0x14);
        if (t->size != 0)
        {
            int e = t->head[1];
            while (e != 0)
            {
                t->F(*(int *)(e + 0xc));
                int x = *(int *)(e + 8);
                FUN_0090cf63_006990B0_006990B0(e);
                e = x;
            }
            t->head[2] = (int)t->head;
            t->head[1] = 0;
            t->head[3] = (int)t->head;
            t->size = 0;
        }
        if (t->head != 0)
        {
            FUN_0090cf63_006990B0_006990B0(t->head);
        }
        FUN_0090cf63_006990B0_006990B0(arg1);
        arg1 = nx;
    }
}
#pragma code_seg()







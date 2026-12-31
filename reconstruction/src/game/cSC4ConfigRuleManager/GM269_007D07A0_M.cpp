struct G269K_007D07A0 { int a; void *b; void *c; int d; };
void __cdecl F7CF620_269(void *, void *, char *);
void RZSTLFree(void *block);
#pragma code_seg(".text$007D07A0")
void __cdecl G269D_007D07A0(G269K_007D07A0 *first, G269K_007D07A0 *last)
{
    char t;
    for (; first != last; ++first) {
        F7CF620_269(first->b, first->c, &t);
        if (first->b) RZSTLFree(first->b);
    }
}
#pragma code_seg()

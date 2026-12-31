struct G33B { void D(); };
void RZSTLFree(void *block);
#pragma code_seg(".text$0075AE90")
void __cdecl G33Destroy(G33B **first, G33B **last)
{
    for (; first != last; ++first) {
        ((G33B*)first)->D();
        if (*first) RZSTLFree(*first);
    }
}
#pragma code_seg()

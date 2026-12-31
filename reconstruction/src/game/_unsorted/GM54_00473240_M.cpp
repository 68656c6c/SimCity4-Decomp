struct gm54E00473240_00473240 { char b[20]; };
void RZSTLFree(void *block);
struct gm54It00473240_00473240 { gm54E00473240_00473240 *cur, *first, *last; gm54E00473240_00473240 **node; void Inc00473240(); };
#pragma code_seg(".text$00473240")
void gm54It00473240_00473240::Inc00473240()
{
    if (cur != last - 1) { ++cur; return; }
    if (first) RZSTLFree(first);
    ++node;
    first = *node;
    last = first + (120 / 20);
    cur = first;
}
#pragma code_seg()

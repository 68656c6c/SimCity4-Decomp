struct G64_0058F3A0 { int a; void *p; void F(); void B_8EBA60(); };
void RZSTLFree(void *block);
#pragma code_seg(".text$0058F3A0")
void G64_0058F3A0::F()
{
    B_8EBA60();
    if (p) RZSTLFree(p);
}
#pragma code_seg()

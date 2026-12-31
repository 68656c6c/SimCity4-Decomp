void RZSTLFree(void *block);
struct G62A_005732D0 { void *p; void Clear_00570c50(); void Fn(); };
#pragma code_seg(".text$005732D0")
void G62A_005732D0::Fn()
{
    Clear_00570c50();
    if (p) RZSTLFree(p);
}
#pragma code_seg()

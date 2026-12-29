typedef unsigned int u32;
struct G97C_Rel_004F04D0 { virtual void v0(); virtual u32 AddRef(); virtual u32 Release(); void F4f0480(void *a); };
#pragma code_seg(".text$004F04D0")
bool G97C_004F04D0(void *a, G97C_Rel_004F04D0 *b)
{
    if (a && b) { b->AddRef(); b->F4f0480(a); b->Release(); return true; }
    return false;
}
#pragma code_seg()

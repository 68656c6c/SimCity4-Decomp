// flags: o1
extern void* PTR_FUN_00a80810_00A7F58A_00A7F58A[];
void RZSTLFree_00A7F58A_00A7F58A(void*);
struct RZStringStorage_00A7F58A_00A7F58A {
    void** vtable;
    char *first, *last, *limit;
    unsigned refCount;
    ~RZStringStorage_00A7F58A_00A7F58A()
    {
        vtable = PTR_FUN_00a80810_00A7F58A_00A7F58A;
        if (first)
            RZSTLFree_00A7F58A_00A7F58A(first);
    }
};
extern RZStringStorage_00A7F58A_00A7F58A DAT_00b63378_00A7F58A_00A7F58A;
#pragma code_seg(".text$00A7F58A")
void ReleaseAllowTextAsKey_00A7F58A_00A7F58A()
{
    DAT_00b63378_00A7F58A_00A7F58A.~RZStringStorage_00A7F58A_00A7F58A();
}

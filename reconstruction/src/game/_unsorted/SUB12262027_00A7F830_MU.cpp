struct Impl_00A7F840_00A7F830 {
    virtual void vfn_0x00_00A7F830();
    virtual void vfn_0x04_00A7F830();
    virtual void Release();
};
extern Impl_00A7F840_00A7F830* DAT_00b17dd4_00A7F830;
extern "C" int __cdecl atexit(void (__cdecl *)(void));
#pragma code_seg(".text$00A7F830")
void Term_00A7F830_00A7F830()
{
    DAT_00b17dd4_00A7F830->Release();
}
// submitted: noratheexplora; model GPT-6.3 Astra
// initialiser: only registers the exit call
#pragma code_seg(".text$00A79610")
void __cdecl Init_00A79610()
{
    atexit(Term_00A7F830_00A7F830);
}
#pragma code_seg()

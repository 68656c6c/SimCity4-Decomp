void RZSTLFree(void *block);
void __cdecl F459170(void *, void *, char *);
struct X32 { int a, b, c; void *first, *last; void F459220(); };
#pragma code_seg(".text$00459220")
void X32::F459220() { char t; F459170(first, last, &t); if (first) RZSTLFree(first); }
#pragma code_seg()

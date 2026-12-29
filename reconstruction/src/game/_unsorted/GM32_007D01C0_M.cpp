void __cdecl F90CF63(void *);
void __cdecl F7CF620(void *, void *, char *);
struct Y32 { int a; void *first, *last; void F7D01C0(); };
#pragma code_seg(".text$007D01C0")
void Y32::F7D01C0() { char t; F7CF620(first, last, &t); if (first) F90CF63(first); }
#pragma code_seg()

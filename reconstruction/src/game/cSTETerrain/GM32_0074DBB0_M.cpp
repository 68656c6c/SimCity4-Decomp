void RZSTLFree(void *block);
void __cdecl F749F50(void *, void *, char *);
struct Z32 { int a, b, c; void *p3; int d, e; void *first, *last; void F74DBB0(); };
#pragma code_seg(".text$0074DBB0")
void Z32::F74DBB0() { char t; F749F50(first, last, &t); if (first) RZSTLFree(first); if (p3) RZSTLFree(p3); }
#pragma code_seg()

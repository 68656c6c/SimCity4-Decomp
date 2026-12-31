void __cdecl FUN_00761710(int *, int *, char *);
void RZSTLFree(void *block);
struct G30N { int *b; int *e; void F(); };
#pragma code_seg(".text$00761760")
void G30N::F() { char c; FUN_00761710(b, e, &c); if (b) RZSTLFree(b); }
#pragma code_seg()

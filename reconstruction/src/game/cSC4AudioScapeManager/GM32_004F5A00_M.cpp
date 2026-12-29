void *__cdecl F90D54(unsigned);
struct N32 { N32 *next, *prev; };
struct L32 { N32 *h; L32 *F4F5A00(int); };
#pragma code_seg(".text$004F5A00")
L32 *L32::F4F5A00(int) { h = 0; N32 *n = (N32*)F90D54(12); n->next = n; n->prev = n; h = n; return this; }
#pragma code_seg()

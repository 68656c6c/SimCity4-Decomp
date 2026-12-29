void __cdecl Free90cf63(void*);
void Destroy749f50(void*, void*, char*);
struct F74DBF0 { char pad_u3[0x10]; void *a; char q[8]; void *first, *last; void V(); };
#pragma code_seg(".text$0074DBF0")
void F74DBF0::V() { char t; Destroy749f50(first, last, &t); if (first) Free90cf63(first); if (a) Free90cf63(a); }
#pragma code_seg()

void RZSTLFree(void *block);
void Destroy749f50(void*, void*, char*);
struct F74DBF0 { char pad_u3[0x10]; void *a; char q[8]; void *first, *last; void V(); };
#pragma code_seg(".text$0074DBF0")
void F74DBF0::V() { char t; Destroy749f50(first, last, &t); if (first) RZSTLFree(first); if (a) RZSTLFree(a); }
#pragma code_seg()

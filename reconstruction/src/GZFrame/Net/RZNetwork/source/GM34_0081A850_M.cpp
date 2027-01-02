void RZSTLFree(void *block);
void Destroy818450(void*, void*, char*);
struct E81A850 { void *first, *last; ~E81A850(); void V(); };
#pragma code_seg(".text$0081A850")
void E81A850::V() { char t; Destroy818450(first, last, &t); if (first) RZSTLFree(first); }
#pragma code_seg()

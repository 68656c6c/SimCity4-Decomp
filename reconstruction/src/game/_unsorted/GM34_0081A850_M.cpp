void __cdecl Free90cf63(void*);
void Destroy818450(void*, void*, char*);
struct E81A850 { void *first, *last; ~E81A850(); void V(); };
#pragma code_seg(".text$0081A850")
void E81A850::V() { char t; Destroy818450(first, last, &t); if (first) Free90cf63(first); }
#pragma code_seg()

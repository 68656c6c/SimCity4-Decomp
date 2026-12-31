void RZSTLFree(void *block);
struct M_00510450 { int x; void *p; void clear(); ~M_00510450(){ clear(); if(p) RZSTLFree(p);} };
struct O_00510450 { int a,b; M_00510450 m; };
#pragma code_seg(".text$00510450")
void __stdcall F_00510450(O_00510450* o){
    o->m.~M_00510450();
    if (o) RZSTLFree(o);
}
#pragma code_seg()

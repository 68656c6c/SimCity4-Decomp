void RZSTLFree(void *block);
struct M_0051B310 { void *p; void clear(); ~M_0051B310(){ clear(); if(p) RZSTLFree(p);} };
struct B_0051B310 { void dtor(); };
struct O_0051B310 : B_0051B310 { char pad_0x0[0x78-0]; void *q; int z; char pad_0x80[0x84-0x80]; M_0051B310 m; ~O_0051B310(){ m.~M_0051B310(); if(q) RZSTLFree(q); } };
#pragma code_seg(".text$0051B310")
void __fastcall F_0051B310(O_0051B310* o){
    o->m.~M_0051B310();
    if (o->q) RZSTLFree(o->q);
    o->dtor();
}
#pragma code_seg()

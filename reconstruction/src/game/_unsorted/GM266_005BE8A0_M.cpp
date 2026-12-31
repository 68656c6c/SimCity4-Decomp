struct C_005BE8A0 { unsigned n; void* p; int inl[1]; void* f_005BE8A0(unsigned k); };
#pragma code_seg(".text$005BE8A0")
void* C_005BE8A0::f_005BE8A0(unsigned k){
 if (n == (unsigned)-1) { n = k; if (k < 0x20) return inl; return p = operator new(k*4); }
 return operator new(k*4);
}
#pragma code_seg()

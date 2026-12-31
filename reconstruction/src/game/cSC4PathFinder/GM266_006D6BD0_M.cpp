void RZSTLFree(void *block);
struct V_006D6BD0 { void**b; void**e; unsigned size() const { return e - b; } void*& at(unsigned i) { return b[i]; } };
struct C_006D6BD0 { char unknown_0x00[0x3020]; V_006D6BD0 v; void f_006D6BD0(); };
#pragma code_seg(".text$006D6BD0")
void C_006D6BD0::f_006D6BD0(){
 for (unsigned i = 0; i < v.size(); i++) { if (v.at(i)) operator delete(v.at(i)); }
 if (v.b) RZSTLFree(v.b);
}
#pragma code_seg()

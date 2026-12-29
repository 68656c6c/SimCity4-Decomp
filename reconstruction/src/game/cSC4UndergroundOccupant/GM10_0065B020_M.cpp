struct B6 { void f(float* p); };
#pragma code_seg(".text$0065B020")
void B6::f(float* p) { p[0]=1.0f; p[1]=1.0f; p[2]=1.0f; }
#pragma code_seg()

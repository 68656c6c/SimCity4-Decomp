struct A1 { bool f(int a); };
#pragma code_seg(".text$004FC900")
bool A1::f(int a) { return true; }
#pragma code_seg()

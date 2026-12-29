extern char DAT_00b490a4;
struct D6B89F0 { char p[0xc]; char f; bool S(); };
#pragma code_seg(".text$006B89F0")
bool D6B89F0::S() { if (!f) { f = 1; if (!DAT_00b490a4) DAT_00b490a4 = 1; } return true; }
#pragma code_seg()

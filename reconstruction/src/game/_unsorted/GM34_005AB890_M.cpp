struct E6C { char p[0x6c]; void M(int); };
#pragma code_seg(".text$005AB890")
void F5AB890(E6C *b, E6C *e, int x) { for (; b != e; b++) b->M(x); }
#pragma code_seg()

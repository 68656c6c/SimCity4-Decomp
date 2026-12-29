struct E0C { char p[0xc]; void M(int); };
#pragma code_seg(".text$00611C00")
void F611C00(E0C *b, E0C *e, int x) { for (; b != e; b++) b->M(x); }
#pragma code_seg()

extern unsigned DAT_00b43cec;
#pragma code_seg(".text$00602100")
bool G19Clr(unsigned x) { if (x == DAT_00b43cec) DAT_00b43cec = 0; return true; }
#pragma code_seg()

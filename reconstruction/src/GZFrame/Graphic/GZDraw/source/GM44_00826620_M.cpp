struct G44F { char unknown_0x00[0x24]; int v; unsigned fl; bool GetTransparentColor(int* o); };
#pragma code_seg(".text$00826620")
bool G44F::GetTransparentColor(int* o) { if (fl & 2) { *o = v; return true; } return false; }
#pragma code_seg()

struct G46B_00751780 { bool M(int a, int b, int c); };
struct G46B_00752680 { char unknown_0x00[0x60]; G46B_00751780 *p; bool M(int a, int b, int c); };
#pragma code_seg(".text$00752680")
bool G46B_00752680::M(int a, int b, int c) {
  if (p) return p->M(a, b, c);
  return false;
}
#pragma code_seg()

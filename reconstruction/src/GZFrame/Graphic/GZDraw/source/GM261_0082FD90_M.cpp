struct R16_0082FD90 { int a, b, c, d; };
struct C0082FD90_0082FD90 { char unknown_0x00[0x14]; R16_0082FD90 r; void SetClipRect(const R16_0082FD90* p); };
#pragma code_seg(".text$0082FD90")
void C0082FD90_0082FD90::SetClipRect(const R16_0082FD90* p) { r = *p; }
#pragma code_seg()

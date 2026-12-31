struct G40E2 { char unknown_0x00[0x1c]; float f; char pad_0x20[0x28-0x20]; };
struct G40M { char unknown_0x00[0x24]; G40E2 *arr; void M(int i, float v); };
#pragma code_seg(".text$007DDEA0")
void G40M::M(int i, float v) { arr[i].f = v; }
#pragma code_seg()

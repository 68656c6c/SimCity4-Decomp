struct H3 { char unknown_0x00[0x20]; float d0, d1; void SetDelta(float a, float b); };
#pragma code_seg(".text$004F7BF0")
void H3::SetDelta(float a, float b) { d0 = a / 1000.0f; d1 = b / 1000.0f; }
#pragma code_seg()

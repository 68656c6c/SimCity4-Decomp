struct G58_005D4CC0 { char unknown_0x00[0x2c]; float mx; float cur; void SetActiveDemandMin(float x); };
#pragma code_seg(".text$005D4CC0")
void G58_005D4CC0::SetActiveDemandMin(float x) { cur = x; if (x > mx) cur = mx; }
#pragma code_seg()

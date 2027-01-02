struct G45A { char unknown_0x00[0x38]; float **rows; void SetTractValue(int a, int b, float v); };
#pragma code_seg(".text$0045F230")
void G45A::SetTractValue(int a, int b, float v) { rows[a * 3][b] = v; }
#pragma code_seg()

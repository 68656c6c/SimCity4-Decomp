struct C7BF_007BFBE0 { char unknown_0x00[8]; float a, b; bool SetZoomRangeMinMax(float x, float y); };
#pragma code_seg(".text$007BFBE0")
bool C7BF_007BFBE0::SetZoomRangeMinMax(float x, float y)
{
    a = x;
    if (x < 0.25f) a = 0.25f;
    b = y;
    if (y > 256.0f) b = 256.0f;
    return true;
}
#pragma code_seg()

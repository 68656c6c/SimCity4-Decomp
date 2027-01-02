struct G43F { char unknown_0x00[0x80]; float v; void Upd(); void SetTextHeight(float f); };
#pragma code_seg(".text$005F7B10")
void G43F::SetTextHeight(float f)
{
    if (f > 0.0f && f < 8.0f) {
        v = f;
        Upd();
    }
}
#pragma code_seg()

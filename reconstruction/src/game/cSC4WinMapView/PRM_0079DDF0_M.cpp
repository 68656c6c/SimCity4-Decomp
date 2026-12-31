extern const float kValueWithoutDivisor_0079DDF0;   // 0x00A81054
extern const float kScale_0079DDF0;                 // 0x00A80AA0

#pragma code_seg(".text$0079DDF0")
void ScaleAndDivide_0079DDF0(short *value, unsigned short divisor)
{
	*value = (short)(divisor == 0 ? kValueWithoutDivisor_0079DDF0 : (float)*value * kScale_0079DDF0 / (float)divisor);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

extern const float kValueWithoutDivisor;   // 0x00A81054
extern const float kScale;                 // 0x00A80AA0

#pragma code_seg(".text$0079DDF0")
void ScaleAndDivide_0079DDF0(short *value, unsigned short divisor)
{
	*value = (short)(divisor == 0 ? kValueWithoutDivisor : (float)*value * kScale / (float)divisor);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WinMapView/PRM_0079DDF0_M.cpp
// replaces-volatile: one assignment of a conditional expression

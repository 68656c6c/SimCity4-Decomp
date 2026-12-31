struct G20Part { char unknown_0x00[0x7c]; float a, b, c; bool SetFloatParams(int id, float *p, int x); };
#pragma code_seg(".text$00583990")
bool G20Part::SetFloatParams(int id, float *p, int x)
{
	if (id != 0xf)
		return false;
	a = p[0];
	b = p[1];
	c = p[2];
	return true;
}
#pragma code_seg()

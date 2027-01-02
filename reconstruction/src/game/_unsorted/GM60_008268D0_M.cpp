struct G60_V4_008268D0 { int a, b, c, d; };
struct G60_S_008268D0 { char unknown_0x00[0x14]; G60_V4_008268D0 v; void GetBufferArea(G60_V4_008268D0 *out); };
#pragma code_seg(".text$008268D0")
void G60_S_008268D0::GetBufferArea(G60_V4_008268D0 *out)
{
	*out = v;
}
#pragma code_seg()

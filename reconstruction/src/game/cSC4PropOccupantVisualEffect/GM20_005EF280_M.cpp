struct G20OriB { void F005ee800(); };
struct G20Ori { char unknown_0x00[0x61]; unsigned char f61; bool SetOrientation(int o); };
#pragma code_seg(".text$005EF280")
bool G20Ori::SetOrientation(int o)
{
	if (o < 0)
		o = 0;
	else if (o > 3)
		o = 3;
	f61 = o;
	((G20OriB *)((char *)this - 4))->F005ee800();
	return true;
}
#pragma code_seg()

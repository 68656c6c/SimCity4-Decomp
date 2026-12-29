// flags: vc6pp
extern short DAT_00b52a84_0086C390[];
#pragma code_seg(".text$0086C390")
unsigned SndContains_0086C390(int value, int count)
{
	int i = 0;
	if (0 < count) {
		do {
			if (DAT_00b52a84_0086C390[i] == value)
				return 1;
			i++;
		} while (i < count);
	}
	return 0;
}
#pragma code_seg()

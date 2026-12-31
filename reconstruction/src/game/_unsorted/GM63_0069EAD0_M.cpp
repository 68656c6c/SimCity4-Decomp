struct cSC4CommercialSimulator_0069EAD0 {
	char unknown_0x00[0x34]; int a; int b;
	int GetProximityMap(int id);
};
#pragma code_seg(".text$0069EAD0")
int cSC4CommercialSimulator_0069EAD0::GetProximityMap(int id)
{
	switch (id) {
	case 0x3320: return a;
	case 0x3330: return b;
	}
	return 0;
}
#pragma code_seg()

struct G76S_00633220 { int Find_00647A20(void *a); };
struct G76C_00633220 {
	char unknown_0x00[0x1c];
	G76S_00633220 sub;
	void Go_00633030(void *a);
	void GetCellInfo(void *a);
};
#pragma code_seg(".text$00633220")
void G76C_00633220::GetCellInfo(void *a)
{
	if (sub.Find_00647A20(a) == 0) Go_00633030(a);
}
#pragma code_seg()

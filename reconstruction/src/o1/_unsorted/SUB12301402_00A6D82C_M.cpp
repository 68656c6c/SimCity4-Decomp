// flags: o1
// Exported from the game as GetMemoryReport: hands out the pointer stored at 0x00BB88AC.
extern void *gMemoryReport_00BB88AC;
#pragma code_seg(".text$00A6D82C")
void *GetMemoryReport_00A6D82C()
{
	return gMemoryReport_00BB88AC;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

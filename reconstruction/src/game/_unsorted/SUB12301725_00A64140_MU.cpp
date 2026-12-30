// cGZDrawContextRenderToHardware (class name from the neighbour 00A660F0), slot 0x1c of vtable 0x00AEFDE0. The name is that
// of the integrated 0082FF70, SetColorTable of the sibling class in the same slot; the color is read into a local first, as there.
#include <stddef.h>

class cGZDrawContextRenderToHardware_00A64140
{
public:
	void SetColorTable(int first, int count, const unsigned int *colors);

	char pad_0x00[0xac];
	unsigned int colorTable[1];     // +0xac; the array's length is not visible here
};
typedef char CheckColorTableOffset[offsetof(cGZDrawContextRenderToHardware_00A64140, colorTable) == 0xac ? 1 : -1];

#pragma code_seg(".text$00A64140")
// Copies count colors into the table, starting at entry first.
void cGZDrawContextRenderToHardware_00A64140::SetColorTable(int first, int count, const unsigned int *colors)
{
	if (count)
	{
		unsigned int *target = &colorTable[first];
		do
		{
			unsigned int color = *colors++;
			*target++ = color;
		}
		while (--count);
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

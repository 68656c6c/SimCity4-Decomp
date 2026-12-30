// flags: o1
// cGZDrawContextRenderToHardware (class name from the neighbour 00A660F0), slot 0x1c of vtable 0x00AEFDE0.
#include <stddef.h>

class cGZDrawContextRenderToHardware
{
public:
	void SetValues(int first, int count, const int *values);

	char pad_0x00[0xac];
	int values_0xac[1];     // the array's length is not visible here
};
typedef char CheckValuesOffset[offsetof(cGZDrawContextRenderToHardware, values_0xac) == 0xac ? 1 : -1];

#pragma code_seg(".text$00A64140")
// Copies count values into the member array, starting at entry first.
void cGZDrawContextRenderToHardware::SetValues(int first, int count, const int *values)
{
	if (count)
	{
		int left = count;
		int *target = &values_0xac[first];
		do
		{
			int value = *values++;
			*target++ = value;
		}
		while (--left);
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

#include "cISC4LandfillDeveloper.h"
#include "cSC4PollutionSimulator.h"

extern cSC4ResponseCurve *gLandfillCurve_006E3820;   // 0x00B49BC0
extern int gMaxGarbageAbducted_006E3820;            // 0x00B49B70

// float to int through the bits of value + 1.5 * 2^23

inline int RoundToInt_006E3820(float value)
{
	float biased = value + 12582912.0f;
	return *(int *)&biased - 0x4b400000;
}
// codegen-only: __forceinline, the binary has it expanded in both places; plain inline tested, it stays a call
__forceinline int FloorToInt_006E3820(float value)
{
	float biased = value - 0.5f + 12582912.0f;
	int result = *(int *)&biased - 0x4b400000;
	int next = result + 1;
	if (value == (float)next)
		result = next;
	return result;
}
template <class T> inline const T &Min_006E3820(const T &a, const T &b) { return b < a ? b : a; }

#pragma code_seg(".text$006E3820")
// Takes garbage out of the city: first as far as the deals with neighbors allow an export, then into the waste to energy buildings and the incinerators,
// then into the landfills, and last it is abducted. Returns how much was taken.
float cSC4PollutionSimulator::eatGarbage(float amount, uint32_t &incineratorLeft, uint32_t &wasteToEnergyLeft)
{
	float eaten = 0.0f;
	if (amount <= 0.0f)
		return 0.0f;
	int room = garbageExportLimit - (int)garbageExported;
	if (amount > 0.0f)
	{
		if (room > 0)
		{
			float taken = (float)room;
			if (amount <= taken)
			{
				taken = amount;
				amount = 0.0f;
			}
			else
				amount -= taken;
			garbageExported += taken;
			eaten = taken;
		}
		if (amount > 0.0f)
		{
			if (wasteToEnergyLeft > 0)
			{
				float taken;
				if ((float)wasteToEnergyLeft > amount)
				{
					wasteToEnergyLeft -= FloorToInt_006E3820(amount);
					taken = amount;
					amount = 0.0f;
				}
				else
				{
					wasteToEnergyLeft = 0;
					taken = (float)wasteToEnergyLeft;
					amount -= taken;
				}
				garbageConvertedToEnergy += taken;
				eaten += taken;
			}
			if (amount > 0.0f)
			{
				if (incineratorLeft > 0)
				{
					float taken;
					if ((float)incineratorLeft > amount)
					{
						incineratorLeft -= FloorToInt_006E3820(amount);
						taken = amount;
						amount = 0.0f;
					}
					else
					{
						incineratorLeft = 0;
						taken = (float)incineratorLeft;
						amount -= taken;
					}
					garbageIncinerated += taken;
					eaten += taken;
				}
				if (amount > 0.0f)
				{
					uint32_t usage = 0;
					uint32_t capacity = 0;
					landfillDeveloper->GetLandfillUsage(usage, capacity);
					room = capacity - usage;
					float scale = efficiency;
					int limit = RoundToInt_006E3820(gLandfillCurve_006E3820->GetOutputValue((float)landfillDeveloper->GetLandfillTileCount()) * scale) - garbageSupply;
					room = Min_006E3820(room, limit);
					if (room > 0)
					{
						// The free capacity keeps its own slot and is subtracted from there; what was taken is a second value.
						float free = (float)room;
						float taken;
						if (amount <= free)
						{
							AddToGarbageSupply(RoundToInt_006E3820(amount));
							taken = amount;
							amount = 0.0f;
						}
						else
						{
							AddToGarbageSupply(room);
							taken = free;
							amount -= taken;
						}
						eaten += taken;
					}
					if (amount > 0.0f)
					{
						room = gMaxGarbageAbducted_006E3820 - garbageAbducted;
						if (room > 0)
						{
							float taken = (float)room;
							if (amount <= taken)
								taken = amount;
							garbageAbducted += taken;
							eaten += taken;
						}
					}
				}
			}
		}
	}
	return eaten;
}
#pragma code_seg()

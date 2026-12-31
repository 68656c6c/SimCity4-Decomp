#include <string.h>
#include <list>
#include <string>
#include "cRZString.h"
#include "cISC4Lot.h"
#include "cISC4TrafficSource.h"
#include "cSLString.h"

const int kTravelTypeCount = 9;
extern const uint32_t kTravelTypeNames_004CFB30[kTravelTypeCount];   // 0x00B09604, text instance IDs

#pragma code_seg(".text$004CFB30")
void __stdcall GetTravelVolumeText_004CFB30(cISC4Lot *occupant, cRZString &text)
{
	if (occupant)
	{
		cISC4TrafficSource *trafficSource = occupant->AsTrafficSource();
		if (trafficSource)
		{
			const std::list<cSC4TripData> &trips = *trafficSource->GetTripDataList();
			uint32_t volumes[kTravelTypeCount];
			memset(volumes, 0, sizeof(volumes));
			for (std::list<cSC4TripData>::const_iterator it = trips.begin(); it != trips.end(); ++it)
			{
				if ((it->flags & 8) && !(it->flags & 2))
				{
					uint32_t travelTypes = it->travelTypes;
					if (travelTypes & 0x1cc)
						travelTypes &= ~1;

					for (int i = 0; i < kTravelTypeCount; ++i)
					{
						if (travelTypes & (1 << i))
							volumes[i] += it->travellers;
					}
				}
			}

			for (int i = 0; i < kTravelTypeCount; ++i)
			{
				if (volumes[i] > 0)
				{
					cRZString line;
					if (!text.empty())
						text += "\n";
					line.Sprintf("%s: %d", cSLString(0xea5524eb, kTravelTypeNames_004CFB30[i], 1).Data(), volumes[i]);
					text += line;
				}
			}

			if (text.empty())
				text = cSLString(0xea5524eb, 0x2baab5c0, 1);
		}
	}
}
#pragma code_seg()

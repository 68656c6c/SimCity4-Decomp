// flags: o1
// cRZRadio::SetStation(name): plays the radio station with the given four letter call sign.
// Class and method names as in the integrated file RZRadio122.cpp.
#include <vector>
#include "gzcom.h"
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cRZUnknown.h"
#include "cIGZRadioStation.h"
#include "cRZRadio.h"

typedef unsigned int u32_008D490B;
class cIGZRadio;
class cIGZService0054B7D5;

struct sFadeOptions_008D490B
{
	u32_008D490B a, b;
};

#pragma code_seg(".text$008D490B")
bool cRZRadio::SetStation(const char *name, void *fade)
{
	cRZString wanted;
	cRZString callSign;
	if (fade)
	{
		sFadeOptions_008D490B *options = static_cast<sFadeOptions_008D490B *>(fade);
		b89 = true;
		NotifyStation(options->a, options->b);
	}
	if (stations.empty())
		SetupDiskStations();
	wanted.assign(name, 4);
	callSign.assign("????", 4);
	int count = stations.size();
	for (int i = 0; i < count; i++)
	{
		stations[i]->GetStationCallSign(const_cast<char *>(callSign.c_str()));
		if (wanted == callSign)
			return SetStation((u32_008D490B)i);
	}
	return false;
}
#pragma code_seg()

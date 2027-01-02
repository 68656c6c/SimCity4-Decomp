#include "gzcom.h"
#include <map>
#include "cRZDate.h"
#include "cRZTime.h"
#include "cGZDate.h"
#include "SC4MessageIDs.h"
class cRZString;
class cIGZString;
// cRZDate, cIGZDate and cGZDate as in the integrated GZDate.cpp

class cRZTimer_00702A80
{
public:
	uint32_t GetElapsedTime();                       // 0x890198
	char pad_0x00[0x18];
};
class cSpinTimer : public cRZTimer_00702A80
{
public:
	void Start();                                    // 0x89058F
	char pad_0x18[0x34 - 0x18];                      // TODO(layout)
};
class cISC4SimulatorClient_00702A80;
typedef std::map<cISC4SimulatorClient_00702A80 *, bool> tClientMap_00702A80;
enum                                                             // index of the per-period tables; 0, 1 and 8 to 10 are not named
{
	kMinute = 2, kHour = 3, kDay = 4, kWeek = 5, kMonth = 6, kYear = 7, kPeriodCount = 11
};
class cSC4Simulator_00702A80
{
public:
	void SimulateTimePassage();
	void SendMessage_00702A80(uint32_t type, uint32_t dayNumber, int, uint32_t period);   // 0x7020E0
	char pad_0x00[0x48];
	cSpinTimer timer;                                // +0x48
	int speed;                                       // +0x7C, the period that follows the timer
	uint32_t millisecondsPerTick;                    // +0x80
	char pad_0x84[0xb8 - 0x84];
	uint32_t minute, hour;                           // +0xB8
	uint32_t dayOfYear, week, month, year;           // +0xC0
	char pad_0xd0[0xdc - 0xd0];
	bool periodStarted[kPeriodCount];                // +0xDC
	char pad_0xe7;
	cGZDate date;                                    // +0xE8
	char pad_0xf8[0x114 - 0xf8];
	tClientMap_00702A80 clients[kPeriodCount];                // +0x114
	char pad_0x198[0x1b0 - 0x198];
	tClientMap_00702A80::iterator nextClient[kPeriodCount];   // +0x1B0
};
#pragma code_seg(".text$00702A80")
void cSC4Simulator_00702A80::SimulateTimePassage()
{
	for (int i = 0; i < kPeriodCount; ++i)
		periodStarted[i] = false;
	if (clients[1].size() == 0 && clients[0].size() == 0)
	{
		bool finished[kPeriodCount];
		bool starts[kPeriodCount];
		bool elapsed = timer.GetElapsedTime() >= millisecondsPerTick;
		for (int i = kMinute; i < kPeriodCount; ++i)
			finished[i] = nextClient[i] == clients[i].end();
		cGZDate tomorrow_00702A80(date.DayNumber() + 1);
		starts[kWeek] = tomorrow_00702A80.WeekDay() == 1;
		starts[kMonth] = tomorrow_00702A80.DayOfMonth() == 1;
		starts[kYear] = tomorrow_00702A80.DayOfYear() == 1;
		bool ready = speed == kMinute ? elapsed : true;
		if (finished[kMinute] && ready)
		{
			if (speed == kMinute)
				timer.Start();
			if (clients[kMinute].size() == 0)
				minute = 60;
			else
			{
				periodStarted[kMinute] = true;
				++minute;
			}
		}
		if (minute >= 60)
		{
			bool ready = speed == kHour ? elapsed : true;
			if (finished[kHour] && ready)
			{
				minute = 0;
				if (speed == kHour)
					timer.Start();
				if (clients[kHour].size() == 0)
					hour = 24;
				else
				{
					periodStarted[kHour] = true;
					++hour;
				}
			}
		}
		if (hour >= 24 && (speed != kDay || elapsed) && finished[kDay])
		{
			for (int i = kWeek; i <= kYear; ++i)
			{
				if (starts[i] && !finished[i])
					return;
			}
			hour = 0;
			if (speed == kDay)
				timer.Start();
			periodStarted[kDay] = true;
			++date;
			dayOfYear = date.DayOfYear();
			uint32_t dayNumber = date.DayNumber();
			SendMessage_00702A80(kSC4MessageSimNewDay, dayNumber, 0, dayOfYear);
			if (date.WeekDay() == 1)
			{
				periodStarted[kWeek] = true;
				week = (date.DayOfYear() - 1) / 7 + 1;
				SendMessage_00702A80(kSC4MessageSimNewWeek, dayNumber, 0, week);
			}
			if (date.DayOfMonth() == 1)
			{
				periodStarted[kMonth] = true;
				month = date.Month();
				SendMessage_00702A80(kSC4MessageSimNewMonth, dayNumber, 0, month);
			}
			if (date.DayOfYear() == 1)
			{
				periodStarted[kYear] = true;
				year = date.Year();
				SendMessage_00702A80(kSC4MessageSimNewYear, dayNumber, 0, year);
			}
		}
	}
}
#pragma code_seg()

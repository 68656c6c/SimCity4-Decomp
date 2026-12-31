#ifndef SC4_CISC424HOURCLOCK_H
#define SC4_CISC424HOURCLOCK_H
// cISC424HourClock: 30 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// Slots 7, 8 and 9 have the declaration of the Mac names: the share comes back by value, gzcom-dll has a float reference.
// Slots 11, 20 and 22 set no result (0x004457C0, 0x00445040, 0x00445090) and slot 21 returns true; gzcom-dll has uint32_t for all four.
#include "gzcom.h"
#include "SC4Percentage.h"

class cISC424HourClock : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual void SetVisualTimeMode(int32_t nTimeMode) = 0;
	virtual int32_t GetVisualTimeMode() const = 0;
	virtual SC4Percentage GetTimePercentage() const = 0;
	virtual void SetTimePercentage(const SC4Percentage &fPercentage) = 0;
	virtual SC4Percentage GetVisualTimePercentage() const = 0;
	virtual uint32_t GetHour() const = 0;   // slot 10
	virtual void SetHour(uint32_t dwHour) = 0;
	virtual uint32_t GetVisualHour() const = 0;
	virtual uint32_t GetMinute() const = 0;
	virtual void SetMinute(uint32_t dwMinute) = 0;
	virtual uint32_t GetVisualMinute() const = 0;
	virtual uint32_t GetSeconds() const = 0;
	virtual void SetSeconds(uint32_t dwSeconds) = 0;
	virtual uint32_t GetVisualSeconds() const = 0;
	virtual uint32_t GetEventHour(int32_t eventHour) const = 0;
	virtual void GetTimeMagnification(float &fMagnificationOut) const = 0;   // slot 20
	virtual bool SetTimeMagnification(float fMagnification) = 0;
	virtual void GetTimeMagnificationMinMax(float &fMinOut, float &fMaxOut) const = 0;
	virtual bool SetTimeMagnificationMinMax(float fMin, float fMax) = 0;
	virtual bool Pause(bool bUnknown) = 0;
	virtual bool IsPaused() const = 0;
	virtual bool HiddenPause(bool bUnknown) = 0;
	virtual bool IsHiddenPaused() const = 0;
	virtual bool IsNight() const = 0;
	virtual void EnableDayNightTransitionNotifications(bool bToggle) = 0;
};

#endif

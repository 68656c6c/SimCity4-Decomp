#ifndef SC4_CSC424HOURCLOCK_H
#define SC4_CSC424HOURCLOCK_H

#include "SC4Percentage.h"
#include "cIGZMessageTarget2.h"
#include "cIGZSerializable.h"
#include "cISC424HourClock.h"
#include "cRZString.h"
#include "cRZSystemService.h"
#include "cRZTimer.h"

class cIGZIStream;
class cIGZMessage2;
class cIGZOStream;

class cSC424HourClock : public cISC424HourClock, public cIGZMessageTarget2, public cIGZSerializable, public cRZSystemService
{
public:
	cSC424HourClock();
	virtual ~cSC424HourClock();
	void ReadSimulatorTunableValues();
	bool mInitialized;             // +0x28
	uint32_t mRefCount;            // +0x2C
	int32_t mPauseCount;           // +0x30
	int32_t mHiddenPauseCount;     // +0x34
	float mMagnification;          // +0x38
	float mMagMin;                 // +0x3C
	float mMagMax;                 // +0x40
	uint32_t mTime;                // +0x44 (seconds of the day)
	uint32_t mVisualTime;          // +0x48
	uint32_t m4C;
	cRZTimer mTimer;             // +0x50
	uint32_t mNightStart;          // +0x68
	uint32_t mNightEnd;            // +0x6C
	bool mNightEnabled;            // +0x70
	int32_t mVisualMode;           // +0x74
	cRZString mString;             // +0x78
	void *m8C;                     // +0x8C

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetVisualTimeMode(int32_t mode);
	virtual int32_t GetVisualTimeMode() const;
	virtual SC4Percentage GetTimePercentage() const;
	virtual void SetTimePercentage(const float &p);
	virtual SC4Percentage GetVisualTimePercentage() const;
	virtual uint32_t GetHour() const;
	virtual uint32_t SetHour(uint32_t h);
	virtual uint32_t GetVisualHour() const;
	virtual uint32_t GetMinute() const;
	virtual void SetMinute(uint32_t m);
	virtual uint32_t GetVisualMinute() const;
	virtual uint32_t GetSeconds() const;
	virtual void SetSeconds(uint32_t s);
	virtual uint32_t GetVisualSeconds() const;
	virtual uint32_t GetEventHour(int32_t which) const;
	virtual uint32_t GetTimeMagnification(float &out) const;
	virtual bool SetTimeMagnification(float f);
	virtual uint32_t GetTimeMagnificationMinMax(float &mn, float &mx) const;
	virtual bool SetTimeMagnificationMinMax(float mn, float mx);
	virtual bool Pause(bool b);
	virtual bool IsPaused() const;
	virtual bool HiddenPause(bool b);
	virtual bool IsHiddenPaused() const;
	virtual bool IsNight() const;
	virtual void EnableDayNightTransitionNotifications(bool b);
	virtual bool DoMessage(cIGZMessage2 *msg);
	virtual bool Write(cIGZOStream &s);
	virtual bool Read(cIGZIStream &s);
	virtual uint32_t GetGZCLSID();
	virtual bool OnIdle(uint32_t totalIdleFrames);

	bool IsNightHour(uint32_t hour);
	void PostMessageServerMessage(uint32_t type, uint32_t d1, uint32_t d2);
	void DoHourChanged(uint32_t a, uint32_t b);
	void ChangeVisualTime(uint32_t t);
};

#endif

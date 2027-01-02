#include <math.h>
#pragma intrinsic(sqrt)
#include "cS3DVector2.h"
#include "cIGZSerializable.h"
#include "cISC4WeatherSimulator.h"
#include "SC4MessageIDs.h"

class cIGZMessage2Standard_00729720
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual unsigned int GetType();                     // +0x10
	virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual unsigned int GetData1();                    // +0x24
	virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual int GetData3();                             // +0x4c
};
class cRZDate_00729720
{
public:
	cRZDate_00729720(unsigned int dayNumber) : date(dayNumber) {}
	virtual void vfn_0x00_00729720();
	int Month();                                        // 0x91286F
	int DayOfMonth();                                   // 0x912BEB
	int Year();                                         // 0x9128A3
	unsigned int date;
};
struct cWind_00729720
{
	float speed;
	cS3DVector2 direction;
	// codegen-only: forceinline, plain form tested (cl then calls Normalize out of line; the original has it inlined)
	__forceinline void Normalize()
	{
		speed = direction.Length();
		if (speed > 0.0f)
		{
			float scale = 1.0f / speed;
			direction.x *= scale;
			direction.y *= scale;
		}
	}
};
class cIGZMessageTarget2_00729720 { public: virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool DoMessage(cIGZMessage2Standard_00729720 *message); };
class cSC4WeatherSimulator_00729720 : public cISC4WeatherSimulator, public cIGZSerializable, public cIGZMessageTarget2_00729720
{
public:
	virtual bool DoMessage(cIGZMessage2Standard_00729720 *message);
	bool DoWeeklySimulation_00729720(int week, int year);        // 0x728A40
	void DoMonthlySimulation_00729720(int month, int year);      // 0x729630
	char pad_0x0c[0x124 - 0xc];
	cWind_00729720 wind;                                         // +0x124
	cWind_00729720 monthStartWind;                               // +0x130
	cWind_00729720 monthEndWind;                                 // +0x13c
	char pad_0x148[0x160 - 0x148];
	int windMonth;                                      // +0x160
};
#pragma code_seg(".text$00729720")
bool cSC4WeatherSimulator_00729720::DoMessage(cIGZMessage2Standard_00729720 *message)
{
	unsigned int type = message->GetType();
	if (type == kSC4MessageSimNewDay)
	{
		cRZDate_00729720 date(message->GetData1());
		if (date.Month() == windMonth)
		{
			float progress = static_cast<float>(date.DayOfMonth() - 1) * (1.0 / 30);
			cS3DVector2 end = monthEndWind.direction * monthEndWind.speed;
			cS3DVector2 start = monthStartWind.direction * monthStartWind.speed;
			wind.direction = (end - start) * progress + start;
			wind.Normalize();
			float startSpeed = monthStartWind.speed;
			wind.speed = (monthEndWind.speed - startSpeed) * progress + startSpeed;
			return true;
		}
	}
	else if (type == kSC4MessageSimNewWeek)
	{
		cRZDate_00729720 date(message->GetData1());
		int week = message->GetData3();
		DoWeeklySimulation_00729720(week, date.Year());
		return true;
	}
	else if (type == kSC4MessageSimNewMonth)
	{
		cRZDate_00729720 date(message->GetData1());
		int month = message->GetData3();
		DoMonthlySimulation_00729720(month, date.Year());
		return true;
	}
	else if (type == kSC4MessagePostCityInit)
		DoPostCityInit();
	return true;
}
#pragma code_seg()

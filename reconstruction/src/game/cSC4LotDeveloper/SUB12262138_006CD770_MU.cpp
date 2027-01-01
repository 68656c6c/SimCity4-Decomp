#include <list>
#include "cISC4LotManager.h"
#include "cISC4Simulator.h"
#include "cSC4LotDeveloper.h"

__int64 ReadTimeStamp_006CD770();	// rdtsc, expanded in the binary
extern float DAT_00b0a83c_006CD770;	// processor ticks per millisecond

// Deadline in processor clock ticks.
// codegen-only: noinline copies of 0x68BF50 and 0x68BF80 (not byte-verified: the originals read the time stamp counter
// in line), visible so cl knows that the time slice does not escape: the binary keeps the step count in ebp across the
// calls (0x6CD8A0-0x6CD8B2). The destructor 0x68B960 is visible for the same reason (cl calls it by itself).
class cTickTimer_006CD770
{
public:
	__declspec(noinline) void Start(int milliseconds)
	{
		__int64 now = ReadTimeStamp_006CD770();
		deadline = now + (__int64)(milliseconds * DAT_00b0a83c_006CD770);
	}
	__declspec(noinline) bool Expired() { return deadline - ReadTimeStamp_006CD770() < 0; }
private:
	__int64 deadline;
};

// How many steps are counted per unit of work; adjusted so that one time slice needs 5 to 20 clock checks.
struct cSliceRate_006CD770
{
	cSliceRate_006CD770() : step(0x400), adjust(0) {}
	uint32_t step;
	int adjust;
};

class cTimeSlice_006CD770
{
public:
	cTimeSlice_006CD770(int milliseconds, cSliceRate_006CD770 *sliceRate)
	{
		timer.Start(milliseconds);
		count = 0;
		step = sliceRate->step;
		expired = false;
		rate = sliceRate;
	}
	~cTimeSlice_006CD770()	// 0x68B960
	{
		int checks = count >> 10;
		if (checks != 0)
		{
			if (checks > 20)
			{
				if (++rate->adjust >= 16)
				{
					rate->adjust = 0;
					if (rate->step > 1)
						rate->step >>= 1;
				}
			}
			else if (checks < 5)
			{
				if (--rate->adjust <= -4)
				{
					rate->adjust = 0;
					if (rate->step < 0x400)
						rate->step *= 2;
				}
			}
		}
	}
	bool IsExpired()
	{
		count += step;
		if ((count & 0x3ff) == 0 && timer.Expired())
		{
			expired = true;
			return true;
		}
		return false;
	}
	cTickTimer_006CD770 timer;
	uint32_t count;
	uint32_t step;
	bool expired;
	cSliceRate_006CD770 *rate;
};

// Position in a list of lots. Next() is one method: the binary loads mCursor once (0x6CD8BB) for the list test, the end
// test, the advance and the read of the lot. With separate HasMore() and Next() calls cl keeps another copy of the position.
struct cLotCursor
{
	bool Next(cISC4Lot *&lot)
	{
		if (lots == 0 || position == lots->end())
			return false;
		lot = *position++;
		return true;
	}
	std::list<cISC4Lot *>::iterator position;
	std::list<cISC4Lot *> *lots;
};


extern cISC4Simulator *DAT_00b43d5c_006CD770;
extern bool DAT_00b49ae9_006CD770;

#pragma code_seg(".text$006CD770")
bool cSC4LotDeveloper::DoDailySimulation()
{
	switch (mDailyPass.state)
	{
	case DailyPass::kStart:
	case DailyPass::kFinished:
		if (mDailyPass.cursor == 0)
			mDailyPass.cursor = static_cast<cLotCursor *>(mLotManager->GetSafeLotIterator());
		else if (mDailyPass.cursor->lots != 0)
			mDailyPass.cursor->position = mDailyPass.cursor->lots->begin();
		if (mLotManager->GetLotCount() <= 0)
			break;
		mDailyPass.lotsUpdated = 0;
		mDailyPass.field_0x0C = mFlag_0x5D;
		mDailyPass.field_0x0D = mFlag_0x5E;
		mFlag_0x5E = false;
		mFlag_0x5D = false;
		mDailyPass.field_0x0E = DAT_00b43d5c_006CD770->GetSimDateNumber() > field_0x60;
		mDailyPass.state = DailyPass::kRunning;
		// fall through
	case DailyPass::kRunning:
	{
		static cSliceRate_006CD770 rate;
		cTimeSlice_006CD770 slice(5, &rate);
		int lotCount = mLotManager->GetLotCount();
		if (lotCount <= 0)
		{
			mDailyPass.state = DailyPass::kFinished;
			break;
		}
		int lotsPerDay = lotCount / 28 + 1;
		while (mDailyPass.lotsUpdated < lotsPerDay)
		{
			if (slice.IsExpired())
				break;
			cISC4Lot *lot;
			if (!mDailyPass.cursor->Next(lot))
			{
				mDailyPass.state = DailyPass::kFinished;
				DAT_00b49ae9_006CD770 = false;
				break;
			}
			UpdateLot(lot);
			++mDailyPass.lotsUpdated;
		}
		if (mDailyPass.lotsUpdated >= lotsPerDay)
		{
			mDailyPass.lotsUpdated = 0;
			return true;
		}
		return false;
	}
	}
	return true;
}
#pragma code_seg()

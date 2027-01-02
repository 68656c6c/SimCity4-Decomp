#include <string>
#include "cISCLua.h"
#include "cSC4MySim.h"

// cTablePropertyReader, reads the fields of a Lua table; no shared header yet
class cTablePropertyReader_00428970
{
public:
	cTablePropertyReader_00428970(cISCLua *lua, const char *table, int32_t unknown);   // 0x004084E0
	~cTablePropertyReader_00428970()
	{
		if (mRestoreTop)
			mLua->SetTop(mTop);
	}
	int32_t GetNumber(const char *field);       // 0x004079A0
	bool HasField(const char *field);           // 0x00424A40

	int32_t mTop;
	char pad_0x04[0x08 - 0x04];
	cISCLua *mLua;
	bool mRestoreTop;
	int32_t mField_0x10;
	std::string mText;
	char pad_0x20[0x24 - 0x20];
};

extern const char *DAT_00b07d58;   // "MYSIM_BALLOON_FADE_DURATION"
extern const char *DAT_00b07d5c;   // "MYSIM_BALLOON_SHOWN_DURATION"
extern const char *DAT_00b07d60;   // "MYSIM_BALLOON_HIDDEN_DURATION"
extern const char *DAT_00b07d64;   // "MYSIM_TRIP_MIN_TIME_AT_LOCATION"
extern const char *DAT_00b07d68;   // "MYSIM_TRIP_MIN_TIME_AT_TRANSIT_SWITCH"
extern const char *DAT_00b07d6c;   // "MYSIM_TRIP_MIN_TIME_IDLE"
extern const char *DAT_00b07d70;   // "MYSIM_TRIP_LOCAL_AREA_SIZE"
extern const char *DAT_00b07d74;   // "MYSIM_TRIP_DESTINATION_PROXIMITY_MIN"
extern const char *DAT_00b07d78;   // "MYSIM_TRIP_APPROACH_DISTANCE"
extern const char *DAT_00b07d7c;   // "MYSIM_TRIP_DEFAULT_CAR_MODEL"

#pragma code_seg(".text$00428970")
bool cSC4MySim::InitFromTuning()
{
	cTablePropertyReader_00428970 reader(mLua, "tuning_constants", 0);
	if (reader.HasField(DAT_00b07d58))
		mBalloonWinProc->SetFadeDuration(reader.GetNumber(DAT_00b07d58));
	else
		mBalloonWinProc->SetFadeDuration(300);
	if (reader.HasField(DAT_00b07d5c))
		mBalloonWinProc->SetShownDuration(reader.GetNumber(DAT_00b07d5c));
	else
		mBalloonWinProc->SetShownDuration(1500);
	if (reader.HasField(DAT_00b07d60))
		mBalloonWinProc->SetHiddenDuration(reader.GetNumber(DAT_00b07d60));
	else
		mBalloonWinProc->SetHiddenDuration(300);
	if (reader.HasField(DAT_00b07d64))
		mDispatch->mMinTimeAtLocation = reader.GetNumber(DAT_00b07d64);
	else
		mDispatch->mMinTimeAtLocation = 1;
	if (reader.HasField(DAT_00b07d68))
		mDispatch->mMinTimeAtTransitSwitch = reader.GetNumber(DAT_00b07d68);
	else
		mDispatch->mMinTimeAtTransitSwitch = 1;
	if (reader.HasField(DAT_00b07d6c))
		mDispatch->mMinIdleTime = reader.GetNumber(DAT_00b07d6c);
	else
		mDispatch->mMinIdleTime = 1;
	if (reader.HasField(DAT_00b07d74))
		mDispatch->mDestinationProximity = reader.GetNumber(DAT_00b07d74);
	else
		mDispatch->mDestinationProximity = 10;
	if (reader.HasField(DAT_00b07d70))
		mLocalAreaSize = reader.GetNumber(DAT_00b07d70);
	else
		mLocalAreaSize = 10;
	if (reader.HasField(DAT_00b07d78))
		mDispatch->mApproachDistance = reader.GetNumber(DAT_00b07d78);
	else
		mDispatch->mApproachDistance = 10;
	if (reader.HasField(DAT_00b07d7c))
		mDefaultCarModel = reader.GetNumber(DAT_00b07d7c);
	else
		mDefaultCarModel = 0;
	return true;
}
#pragma code_seg()

#include "cIGZMessage2.h"
#include "SC4MessageIDs.h"

struct cSimClock_004E1680 {
    char unknown_0x00[0xc];
    int mSpeed;
};
extern cSimClock_004E1680* gSimClock_004E1680;

struct cSoundRamp_004E1680 {
    float Update(float target);
};

extern const float kVolumeScale_004E1680;
void SetMasterVolume_004E1680(int volume);

class cSC4SoundPlayer_004E1680 {
public:
    bool HandleSpeedChange(cIGZMessage2* msg);

    char unknown_0x00[0x108];
    float mBaseGain;
    char pad_0x10c[0x114 - 0x10c];
    cSoundRamp_004E1680 mRamp;
    char pad_0x115[0x134 - 0x115];
    float mUserVolume;
    float mSpeedGain;
    float* mSpeedGains;
};

#pragma code_seg(".text$004E1680")
bool cSC4SoundPlayer_004E1680::HandleSpeedChange(cIGZMessage2* msg)
{
    if (msg->GetType() != kSC4MessageViewZRChange3)
        return false;
    float gain = mSpeedGains[gSimClock_004E1680->mSpeed];
    mSpeedGain = gain;
    SetMasterVolume_004E1680((int)(mRamp.Update(mUserVolume * mBaseGain * gain) * kVolumeScale_004E1680));
    return true;
}
#pragma code_seg()

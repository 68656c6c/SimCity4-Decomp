#include <list>
struct tAudioInstance_004F6050
{
    int field_0x0_004F6050;
    int field_0x4_004F6050;
    int field_0x8_004F6050;
    int field_0xc;
    bool field_0x10;
    float field_0x14_004F6050;
    tAudioInstance_004F6050() : field_0x0_004F6050(1), field_0x4_004F6050(0x7fffffff), field_0x8_004F6050(0), field_0xc(0), field_0x10(false), field_0x14_004F6050(50.0f) {}
};
// one group of the audio scape manager; SetVolume 004F56B0 writes volumes[index] and returns volume
struct tGroup_004F6050
{
    enum { kVolumeCount = 2 };

    char pad_0x00[0x28];
    std::list<tAudioInstance_004F6050 *> instances; // +0x28
    char pad_0x2c[0x34 - 0x28 - sizeof(std::list<tAudioInstance_004F6050 *>)];
    int instanceCount;                     // +0x34
    int volumes[kVolumeCount];             // +0x38, 1024 = full volume
    int targetVolumes[kVolumeCount];       // +0x40, OnTick 004F67C0 moves volumes towards them
    int volume;                            // +0x48

    bool Contains(const tAudioInstance_004F6050 *instance) const;                                      // 004F5970
    static bool StartInstance_004F6050(int id, tAudioInstance_004F6050 *instance, bool field_0x10, int volume); // 004F5610
    int UpdateVolume_004F6050()
    {
        volume = volumes[0];
        for (int i = 1; i < kVolumeCount; ++i)
            volume *= volumes[i];
        volume /= 1024;
        return volume;
    }
    bool AddInstance(const tAudioInstance_004F6050 *instance);
};
#pragma code_seg(".text$004F6050")
bool tGroup_004F6050::AddInstance(const tAudioInstance_004F6050 *instance)
{
    if (!instance)
        return false;
    if (!Contains(instance)) {
        tAudioInstance_004F6050 *copy = new tAudioInstance_004F6050;
        *copy = *instance;
        instances.push_back(copy);
        ++instanceCount;
        StartInstance_004F6050(copy->field_0xc, copy, copy->field_0x10, UpdateVolume_004F6050());
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

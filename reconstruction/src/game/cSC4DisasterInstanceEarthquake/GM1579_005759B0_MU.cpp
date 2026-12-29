//@@block 005759B0

extern unsigned G_b0a1a8_005759B0;
struct Quake_59B0_005759B0
{
    char pad_0xad[0x24];
    float strength;
    char p28[0x3c - 0x28];
    unsigned elapsed;
    void CreateParticleEffect_005759B0(const char *, void *, int, unsigned *);
    void DoMouseDownUpdate(unsigned dt);
};
extern const float DAT_00a9e050_005759B0;
extern const float DAT_00a9e060_005759B0;
#pragma code_seg(".text$005759B0")
void Quake_59B0_005759B0::DoMouseDownUpdate(unsigned dt)
{
    if (!(strength >= DAT_00a9e050_005759B0))
    {
        strength += (float)dt * DAT_00a9e060_005759B0;
        if (strength > DAT_00a9e050_005759B0)
        {
            strength = 1.0f;
        }
    }
    elapsed += dt;
    if (elapsed >= G_b0a1a8_005759B0)
    {
        unsigned effectId;
        CreateParticleEffect_005759B0("QuakerShaker", p28, 0, &effectId);
        elapsed = 0;
    }
}
#pragma code_seg()



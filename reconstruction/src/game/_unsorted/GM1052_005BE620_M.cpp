struct Desc5BE { char unknown_0x00[0x14]; float f14; float f18; };
struct Snd5BE {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Play(unsigned id, int a, int x, int y, int z); };
struct Eff5BE {
    virtual void vfn_0x00(); virtual void Done(int a);
    char unknown_0x04[8]; Desc5BE* desc; float f10; float f14; float f18; int pad1c; int f20; float f24; float f28; Snd5BE* snd;
    void ApplyEffect(float dt);
};
#pragma code_seg(".text$005BE620")
void Eff5BE::ApplyEffect(float dt)
{
    dt = dt + f24;
    *(int*)&f24 = *(int*)&dt;
    Desc5BE* d = desc;
    if (d->f14 > 0.0f && dt > f28) {
        f28 = dt + d->f14;
        if (snd) snd->Play(0xca45190f, f20, (int)f10, (int)f14, (int)f18);
    }
    d = desc;
    if (d->f18 > 0.0f && f24 > d->f18) Done(1);
}
#pragma code_seg()



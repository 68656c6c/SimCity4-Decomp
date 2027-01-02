struct G122O_005BD4D0_005BD4D0 { char unknown_0x00[0xc]; unsigned flags; bool B() const { return ((flags >> 3) & 1) != 0; } char pad_0x10[0x4c - 0x10]; float f; };
extern const float DAT_00a81054_005BD4D0;
struct G122_005BD4D0_005BD4D0 {
	virtual void v0_005BD4D0(); virtual void Stop_005BD4D0(int a);
	char unknown_0x04[8]; G122O_005BD4D0_005BD4D0 *o; char pad_0x10[0x24 - 0x10]; char b24, b25; short pad3; float t; int cnt;
	void F_005BD3C0_005BD4D0();
	void ApplyEffect(float dt);
};
#pragma code_seg(".text$005BD4D0")
void G122_005BD4D0_005BD4D0::ApplyEffect(float dt)
{
    if (o->B())
    {
        F_005BD3C0_005BD4D0();
        b25 = 0;
        return;
    }
    t += dt;
    if (o->f > DAT_00a81054_005BD4D0 && o->f < t)
    {
        Stop_005BD4D0(0);
        return;
    }
    if (b24)
    {
        F_005BD3C0_005BD4D0();
        cnt++;
        b24 = 0;
    }
}
#pragma code_seg()




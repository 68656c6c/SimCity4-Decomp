// flags: o1
// 0x00933A0C: a stdcall helper that asks an object (slot 12, 0x30) for an int
// and returns whether it is negative.

struct cAdSlot12 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
	virtual int Slot12(int a, int b) = 0;
};

#pragma code_seg(".text$00933A0C")
bool __stdcall h2IsNegative(cAdSlot12 *obj, int x)
{
	return obj->Slot12(x, 0) < 0;
}

#pragma code_seg()

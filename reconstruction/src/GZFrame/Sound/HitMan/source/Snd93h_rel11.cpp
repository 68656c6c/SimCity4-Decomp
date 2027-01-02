// flags: o1
// Reference count release at +4 (inferred name cAdRel11): decrements the
// count while it is above 1, else calls slot 11 (delete) with 1 and returns 0.
// Method 0x00939279 (no vtable of its own was placed; slot 11 from the call).
typedef unsigned int uint32_t;

class cAdRel11 { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0;
	virtual void Slot11(int) = 0;
	uint32_t Release();   // 0x00939279
	uint32_t refCount;    // +4
};

#pragma code_seg(".text$00939279")
uint32_t cAdRel11::Release()
{
	if (refCount <= 1)
	{
		Slot11(1);
		return 0;
	}
	return --refCount;
}

#pragma code_seg()

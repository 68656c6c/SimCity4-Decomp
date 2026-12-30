class cIStream_007C3180
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void ReadUint16(unsigned short &value);   // +0x1c
	virtual void ReadUint32(void *value);             // +0x20
	virtual void ReadFloat(float &value);             // +0x24
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual bool HasError();                          // +0x48
};

bool ReadObject_007C3180(cIStream_007C3180 &stream, unsigned int id, void *object, int flags);   // 0x005D9730

class cSC43DRender_007C3180
{
public:
	bool Read(cIStream_007C3180 &stream);

private:
	char pad_0x00[0x60];
	int field_0x60, field_0x64;
	int field_0x68[4];
	int field_0x78[3];
	int object;                      // +0x84
	float field_0x88, field_0x8c;
	char pad_0x90[0x44];
	int field_0xd4;
};

#pragma code_seg(".text$007C3180")
bool cSC43DRender_007C3180::Read(cIStream_007C3180 &stream)
{
	unsigned short version;
	stream.ReadUint16(version);
	if (version != 2)
		return false;
	stream.ReadUint32(&field_0x60);
	stream.ReadUint32(&field_0x64);
	for (int i = 0; i < 4; ++i)
		stream.ReadUint32(&field_0x68[i]);
	ReadObject_007C3180(stream, 0xc9c628ec, &object, 0);
	stream.ReadFloat(field_0x88);
	stream.ReadFloat(field_0x8c);
	stream.ReadUint32(&field_0xd4);
	return !stream.HasError();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC43DRender/GM197_007C3180_M.cpp
// replaces-volatile: local version in the reused parameter slot

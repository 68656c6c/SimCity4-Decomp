class cIStream_00702340
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void ReadUint8(unsigned char &value);     // +0x14
	virtual void vfn_0x18();
	virtual void ReadUint16(unsigned short &value);   // +0x1c
	virtual void ReadUint32(unsigned int &value);     // +0x20
	virtual void ReadFloat(void *value);              // +0x24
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

class cOldBlock_00702340
{
public:
	cOldBlock_00702340(int size);   // 0x0088FEDF
	~cOldBlock_00702340();          // 0x00A6D837

private:
	int fields[6];
};

void ReadFlag_00702340(cIStream_00702340 &stream, void *flag);              // 0x005D9FA0
void ReadOldBlock_00702340(cIStream_00702340 &stream, cOldBlock_00702340 &block);  // 0x005DA1C0
void ReadDate_00702340(cIStream_00702340 &stream, void *date);              // 0x005DA170

class cSC4Simulator_00702340
{
public:
	bool Read(cIStream_00702340 &stream);

private:
	char pad_0x00[0x29];
	unsigned char field_0x29, field_0x2a, field_0x2b;
	unsigned int field_0x2c;
	char pad_0x30[8];
	unsigned int field_0x38, field_0x3c;
	char pad_0x40[0x34];
	char field_0x74[0x38];
	unsigned int field_0xac[11];
	unsigned char field_0xd8[11];
	int field_0xe4;
};

#pragma code_seg(".text$00702340")
bool cSC4Simulator_00702340::Read(cIStream_00702340 &stream)
{
	unsigned short version;
	stream.ReadUint16(version);
	if (version > 4)
		return false;
	stream.ReadUint8(field_0x29);
	stream.ReadUint8(field_0x2a);
	stream.ReadUint32(field_0x2c);
	stream.ReadUint32(field_0x38);
	stream.ReadUint32(field_0x3c);
	stream.ReadFloat(field_0x74);
	for (int i = 0; i < 11; i++)
	{
		stream.ReadFloat(&field_0xac[i]);
		ReadFlag_00702340(stream, &field_0xd8[i]);
	}
	if (version < 4)
	{
		cOldBlock_00702340 oldBlock(4);
		ReadOldBlock_00702340(stream, oldBlock);
	}
	ReadDate_00702340(stream, &field_0xe4);
	return !stream.HasError();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4Simulator/GM205_00702340_M.cpp
// replaces-volatile: local version in the reused parameter slot

class cIStream_006AFFE0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual bool GetUint8(void *value);    // +0x14
	virtual void vfn_0x18();
	virtual bool GetUint16(short *value);  // +0x1c
	virtual bool GetSint32(void *value);   // +0x20
	virtual bool GetUint32(void *value);   // +0x24
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual bool GetFloat32(void *value);  // +0x30
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual char GetError();               // +0x48
};

void ReadByte_006AFFE0(cIStream_006AFFE0 *stream, unsigned char *value);
void ReadBlock1_006AFFE0(cIStream_006AFFE0 *stream, int *block);
void ReadBlock2_006AFFE0(cIStream_006AFFE0 *stream, int *block);
void ReadBlock3_006AFFE0(cIStream_006AFFE0 *stream, int *block);

class cObject_006AFFE0
{
public:
	bool Read(cIStream_006AFFE0 *stream);

private:
	char pad_0x00[0x24];
	unsigned char f24, f25, f26, f27;
	int f28, f2c, f30, f34, f38, f3c, f40, f44;
	unsigned char f48;
	int f4c;
	char pad_0x50[0x30];
	int f80;
	char pad_0x84[0x18];
	int f9c, fa0, fa4;
};

#pragma code_seg(".text$006AFFE0")
bool cObject_006AFFE0::Read(cIStream_006AFFE0 *stream)
{
	short version;
	stream->GetUint16(&version);
	if (version != 2)
		return false;

	ReadByte_006AFFE0(stream, &f24);
	ReadByte_006AFFE0(stream, &f25);
	ReadByte_006AFFE0(stream, &f26);
	ReadByte_006AFFE0(stream, &f27);
	stream->GetFloat32(&f28);
	stream->GetFloat32(&f2c);
	stream->GetSint32(&f30);
	stream->GetSint32(&f34);
	stream->GetUint32(&f38);
	stream->GetUint32(&f3c);
	stream->GetUint32(&f40);
	stream->GetUint32(&f44);
	stream->GetUint8(&f48);
	ReadBlock1_006AFFE0(stream, &f4c);
	ReadBlock2_006AFFE0(stream, &f80);
	ReadBlock3_006AFFE0(stream, &f9c);
	stream->GetFloat32(&fa0);
	stream->GetFloat32(&fa4);
	return stream->GetError() == 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4FloraSimulator/PRM_006AFFE0_M.cpp
// replaces-volatile: stream interface with separate calls and a bool result

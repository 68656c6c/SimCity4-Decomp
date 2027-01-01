// flags: o1
// Tiny accessors of the framework window classes in 0x993600-0x997620 (names inferred,
// except AddRef, Release, the three ...WinEnabled and SetDoubleClickTimeMilliseconds). The
// fields are addressed by offset: each function belongs to a different class.
typedef unsigned int uint32_t;
typedef unsigned char uint8_t;

class SubIf3
{
public:
	virtual void S0(); virtual void S1(); virtual void S2();
	virtual void Slot3(bool arg);
};

class Tiny
{
public:
	virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
	virtual void Slot4();
	uint32_t AddRef();
	void Refresh99364C();
	uint8_t Get993660();
	void SetCompositionWinEnabled(uint8_t v);
	uint8_t GetCandidateListWinEnabled();
	void SetCandidateListWinEnabled(uint8_t v);
	uint32_t Get993785();
	uint32_t Get993797();
	bool IsCompositionFlagSet(uint32_t mask);
	uint32_t Get99386B();
	bool IsCandidateListFlagSet(uint32_t mask);
	uint32_t Get993946();
	uint32_t Release9939AC();
	void Refresh9935B6();
	uint32_t Release();
	uint32_t Get9944F2();
	uint32_t GetFont();
	int Width994A39();
	uint32_t GetMaximumTextToAllow();
	void Set994E71(uint32_t v);
	uint32_t GetFirstVisibleLine();
	uint32_t Get994E85();
	void *GetCaption();
	void SetMaxUndoLevelCount(uint32_t v);
	uint32_t Get994EE4();
	int GetLineCount();
	uint8_t Get995E67();
	void SetDoubleClickTimeMilliseconds(uint32_t v);
	char unknown_0x04[0x4]; int field_0x08; int field_0x0c; char unknown_0x10[0x10]; uint32_t field_0x20; uint32_t field_0x24;
	char unknown_0x28[0x1]; uint8_t field_0x29; char unknown_0x2a[0x6]; int field_0x30; int field_0x34; char unknown_0x38[0x18];
	uint8_t field_0x50; char unknown_0x51[0xb]; uint8_t field_0x5c; char unknown_0x5d[0x1b]; uint32_t field_0x78; char unknown_0x7c[0x18];
	uint32_t field_0x94; char unknown_0x98[0x14]; uint32_t field_0xac; char unknown_0xb0[0x38]; uint32_t field_0xe8; char unknown_0xec[0x8];
	uint32_t field_0xf4; uint32_t field_0xf8; char unknown_0xfc[0x30]; uint32_t field_0x12c; char unknown_0x130[0x20]; uint32_t field_0x150;
	char unknown_0x154[0xc]; uint32_t field_0x160; uint32_t field_0x164; char unknown_0x168[0x130]; uint32_t field_0x298;
};

#pragma code_seg(".text$00993645")
uint32_t Tiny::AddRef() { return ++field_0x24; }
#pragma code_seg(".text$0099364C")
void Tiny::Refresh99364C()
{
	Slot4();
	((SubIf3 *)((char *)this + 0xc))->Slot3(true);
}
#pragma code_seg(".text$00993660")
uint8_t Tiny::Get993660() { return field_0x50; }
#pragma code_seg(".text$00993664")
void Tiny::SetCompositionWinEnabled(uint8_t v)
{
	if (field_0x50 != v)
		field_0x50 = v;
}
#pragma code_seg(".text$00993673")
uint8_t Tiny::GetCandidateListWinEnabled() { return field_0x5c; }
#pragma code_seg(".text$00993677")
void Tiny::SetCandidateListWinEnabled(uint8_t v)
{
	if (field_0x5c != v)
		field_0x5c = v;
}
#pragma code_seg(".text$00993785")
uint32_t Tiny::Get993785() { return field_0x160; }
#pragma code_seg(".text$00993797")
uint32_t Tiny::Get993797() { return field_0x164; }
#pragma code_seg(".text$00993858")
bool Tiny::IsCompositionFlagSet(uint32_t mask) { return (field_0x298 & mask) != 0; }
#pragma code_seg(".text$0099386B")
uint32_t Tiny::Get99386B() { return field_0x298; }
#pragma code_seg(".text$00993933")
bool Tiny::IsCandidateListFlagSet(uint32_t mask) { return (field_0x12c & mask) != 0; }
#pragma code_seg(".text$00993946")
uint32_t Tiny::Get993946() { return field_0x12c; }
#pragma code_seg(".text$009939AC")
uint32_t Tiny::Release9939AC()
{
	if (field_0x20 > 1)
		return --field_0x20;
	Refresh9935B6();
	return 0;
}
#pragma code_seg(".text$00993B0C")
uint32_t Tiny::Release()
{
	if (field_0x24 > 1)
		return --field_0x24;
	Refresh99364C();
	return 0;
}
#pragma code_seg(".text$009944F2")
uint32_t Tiny::Get9944F2() { return field_0xe8; }
#pragma code_seg(".text$009949E4")
uint32_t Tiny::GetFont() { return field_0x150; }
#pragma code_seg(".text$00994A39")
int Tiny::Width994A39() { return field_0x0c - field_0x08; }
#pragma code_seg(".text$00994E6A")
uint32_t Tiny::GetMaximumTextToAllow() { return field_0xf8; }
#pragma code_seg(".text$00994E71")
void Tiny::Set994E71(uint32_t v) { field_0xf8 = v; }
#pragma code_seg(".text$00994E7E")
uint32_t Tiny::GetFirstVisibleLine() { return field_0x94; }
#pragma code_seg(".text$00994E85")
uint32_t Tiny::Get994E85() { return field_0xf4; }
#pragma code_seg(".text$00994EB9")
void *Tiny::GetCaption() { return (char *)this + 0xdc; }
#pragma code_seg(".text$00994ED7")
void Tiny::SetMaxUndoLevelCount(uint32_t v) { field_0xac = v; }
#pragma code_seg(".text$00994EE4")
uint32_t Tiny::Get994EE4() { return field_0xac; }
#pragma code_seg(".text$00994FF2")
int Tiny::GetLineCount() { return (field_0x34 - field_0x30) >> 2; }
#pragma code_seg(".text$00995E67")
uint8_t Tiny::Get995E67() { return field_0x29; }
#pragma code_seg(".text$00996D48")
void Tiny::SetDoubleClickTimeMilliseconds(uint32_t v) { field_0x78 = v; }
#pragma code_seg()

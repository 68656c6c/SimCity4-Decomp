// flags: o1
// Small accessors of a framework class around 0x993579 (names inferred)
typedef unsigned int uint32_t;

class SubIf8
{
public:
	virtual void S0(); virtual void S1(); virtual void S2();
	virtual void Slot3(bool arg);
};

class cRZSystemService
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
};

class GZCls99 : public cRZSystemService
{
public:
	virtual void S2(); virtual void S3();
	virtual void Slot4();
	virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
	virtual void Slot10();
	virtual void S11(); virtual void S12(); virtual void S13();
	virtual void Slot14();
	uint32_t GetTextGutterX();
	uint32_t Get84();
	void Refresh9935B6();
	void SetEnabled(bool b);
	bool SetCompositionActive(int unused);
	void *GetCompositionStringData();
	bool GetCandidateListActive();
	bool SetCandidateListActive(int unused);
	void *GetCandidateListData();
	char pad_0x4[8 - 4];
	SubIf8 sub8;
	char pad_0xc[0x29 - 0xc];
	bool flag29;
	char pad_0x2a[0x80 - 0x2a];
	uint32_t v80, v84;
	char pad_0x88[0x8c - 0x88];
	bool b8c;
};

#pragma code_seg(".text$0099357F")
uint32_t GZCls99::GetTextGutterX() { return v80; }
#pragma code_seg(".text$00993586")
uint32_t GZCls99::Get84() { return v84; }
#pragma code_seg(".text$009935B6")
void GZCls99::Refresh9935B6()
{
	Slot4();
	sub8.Slot3(true);
}
#pragma code_seg(".text$009935CA")
void GZCls99::SetEnabled(bool b)
{
	if (flag29 != b)
		flag29 = b;
}
#pragma code_seg(".text$009935D9")
bool GZCls99::SetCompositionActive(int unused)
{
	Slot10();
	return true;
}
#pragma code_seg(".text$009935E3")
void *GZCls99::GetCompositionStringData() { return (char *)this + 0x34; }
#pragma code_seg(".text$009935E7")
bool GZCls99::GetCandidateListActive() { return b8c; }
#pragma code_seg(".text$009935EE")
bool GZCls99::SetCandidateListActive(int unused)
{
	Slot14();
	return true;
}
#pragma code_seg(".text$009935F8")
void *GZCls99::GetCandidateListData() { return (char *)this + 0x64; }
#pragma code_seg()

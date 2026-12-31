// flags: o1
// HTML parser state-machine glue (class name and member names inferred from the
// "ParseAREA"/"ParseIMG" strings; state at +0xE8, dirty flag at +0x28).
#include <string>
#include <set>
#include "cRZString.h"

class cHtmlItem
{
public:
	virtual ~cHtmlItem();
	char body[0x24];
};
class cHtmlSink
{
public:
	virtual ~cHtmlSink();
	virtual void Add(cHtmlItem *item);
};
extern std::set<int> gTagSet00B6250C;
extern std::set<int> gTagSet00B624E8;
bool IsInTagSet(int tag, const std::set<int> &set);  // 0x008FEE4A (cdecl)

#define FLD(T, off) (*(T *)((char *)this + (off)))

class cHtmlParserView
{
public:
	char pad_0xad0[0x28];
	bool dirty;           // +0x28
	char pad_0x29[0xe8 - 0x29];
	int state;            // +0xE8

	void Step(int flag);                   // 0x00905CF0
	bool Process(int arg);                 // 0x009064B0
	bool Token(int c);                     // 0x009065C5
	bool TokenEx(int arg, int c, int flag);  // 0x009065FD
	bool StateA(int arg);                  // 0x00906AFF
	bool StateB(int arg);                  // 0x0090689F
	bool StateC(int arg);                  // 0x00907D6B
	bool StateD(int arg);                  // 0x008FF82E

	bool AddChild(cHtmlItem *item);        // 0x00907CCA (F907CCA)
	void Assign(void *dst, cHtmlItem *item);  // 0x008FE6E2
	bool SkipA(cHtmlSink *sink);
	bool ListA(cHtmlSink *sink);
	bool ListB(cHtmlSink *sink);
	bool ItemC(cHtmlSink *sink);
	bool ParseX();
	bool AddChild2(cHtmlItem *item);  // 0x00907135 (F907135)
	bool ParseV(cHtmlSink *sink);
	bool ParseBlock(cHtmlSink *sink);
	bool ParseBlock2(cHtmlItem *item);
	bool ParseTable(cHtmlSink *sink);
	bool ParseSpan(cHtmlSink *sink);
	bool ParseList2(cHtmlSink *sink);
	bool TokenEq();
	bool DispatchC(int arg);
	bool ParseAnchor(cHtmlSink *sink);
	bool F900A58(int arg);
	bool F8FF725(int arg);
	bool F9075FD(int arg);
	bool ParseMap(cHtmlSink *sink);
	void EndTagX(const char *a, const char *b);   // 0x008FF7FD
	bool Fn90083A(cHtmlItem *item);   // 0x0090083A
	bool ParseU(cHtmlSink *sink);
	bool ParseY(cHtmlItem *item);
	bool ParseZ(cHtmlSink *sink);
	bool ParseW(int arg);
	bool TryAttr(const char *name, cRZString *out, int flag);  // 0x0090072C
	bool SkipTo(int c);
	bool Reload();
	void Reset();   // 0x00902D28
	void Update();  // 0x00900E5F
	bool IsEqualsToken();
	bool EndTagA(int arg);
	bool EndTagB(int arg);
	bool EndTagC(int arg);
	bool TokenAny(int arg);
	bool DispatchA(int arg);
	bool DispatchB(int arg);
};

struct cPtrVecX { int *b; int *e; bool Has() const { return (unsigned)(e - b) > 0; } };
class cHtmlContainer : public cHtmlItem
{
public:
	cHtmlContainer(int id);   // 0x008FECBD
	int Count() { return *(int **)((char *)this + 0x20) - *(int **)((char *)this + 0x1c); }
	bool Has() { return (unsigned)Count() > 0; }
	cPtrVecX &Vec() { return *(cPtrVecX *)((char *)this + 0x1c); }
};

struct cStrTmp
{
	cStrTmp();   // 0x00578390
	void *vt;
	std::string str;
	unsigned rc;
};

class cHtmlItem02 : public cHtmlContainer
{
public:
	cHtmlItem02();   // 0x008FED70
	char pad_0xad[4];
};

#pragma code_seg(".text$00906754")
bool cHtmlParserView::ParseTable(cHtmlSink *sink)
{
	static const int tab1[6] = { 9, 9, 9, 9, 9, 9 };
	static const int tab2[6] = { 0x28, 0x20, 0x1c, 0x18, 0x14, 0x10 };
	static const int tab3[6] = { 1, 1, 1, 1, 1, 1 };
	cStrTmp tmp;
	int k;
	switch (state)
	{
	case 0x59: k = 0; break;
	case 0x5b: k = 1; break;
	case 0x5d: k = 2; break;
	case 0x5f: k = 3; break;
	case 0x61: k = 4; break;
	case 0x63: k = 5; break;
	default:
		return false;
	}
	int next = state + 1;
	cHtmlItem02 *item = new cHtmlItem02;
	Reset();
	FLD(int, 0x144) = tab1[k];
	FLD(int, 0x148) = tab2[k];
	FLD(int, 0x150) = tab3[k];
	for (;;)
	{
		Step(0);
		int t = state;
		if (IsInTagSet(t, gTagSet00B624E8))
		{
			AddChild(item);
			continue;
		}
		if (IsInTagSet(t, gTagSet00B6250C))
		{
			AddChild2(item);
			continue;
		}
		break;
	}
	if (state != next)
		Token(next);
	Update();
	if (item->Vec().Has())
		sink->Add(item);
	else if (item)
		delete item;
	return true;
}

#pragma code_seg()

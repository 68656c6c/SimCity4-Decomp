// Selects the script source of the current stack level: asks the debugger for its names, reads its text and adds it to
// the list of open sources, then refreshes the view.
#include <list>
#include "cRZString.h"
#include "cRZAutoRefCount.h"

class cIGZLuaSourceText_008B4720 : public cIGZUnknown {};
class cIGZLuaDebugObject_008B4720 : public cIGZUnknown {};
struct sScriptSource_008B4720
{
	sScriptSource_008B4720();                               // 0x008B0600
	sScriptSource_008B4720(const sScriptSource_008B4720 &other);     // 0x008B1840
	~sScriptSource_008B4720();                              // 0x008B0CD0
	cRZString name;                                // +0x00
	cRZString title;                               // +0x14
	cRZString path;                                // +0x28
	cRZAutoRefCount<cIGZLuaSourceText_008B4720> text;       // +0x3c
	int field_0x40;
};
#define V4_008B4720(n) virtual void vfn_0x##n##0() = 0; virtual void vfn_0x##n##4() = 0; virtual void vfn_0x##n##8() = 0; virtual void vfn_0x##n##c() = 0;
class cIGZLuaDebugger_008B4720 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_008B4720() = 0;
	V4_008B4720(1) V4_008B4720(2) V4_008B4720(3) V4_008B4720(4)
	virtual bool GetSourceInfo(int level, void **object, cRZString *path, cRZString *name, int *line, int *, int *) = 0;   // +0x50
};
#undef V4
void ShortenSourceName_008B4720(cRZString *name);           // 0x008B28B0

class cGZWinLuaScriptView_008B4720
{
public:
	void SelectCurrentSource();
	void ShowLine_008B4720(int line);                                                          // 0x008B0C40
	void ReadSourceText_008B4720(cRZAutoRefCount<cIGZLuaSourceText_008B4720> *text, cRZString *path);   // 0x008B2E70
	void UpdateTitle_008B4720();                                                               // 0x008B30B0
	void UpdateButtons_008B4720();                                                             // 0x008AFED0
private:
	char pad_0x000[0x12c];
	cRZAutoRefCount<cIGZLuaDebugger_008B4720> mDebugger;                 // +0x12c
	char pad_0x130[8];
	int mLevel;                                      // +0x138
	cRZAutoRefCount<cIGZLuaDebugObject_008B4720> mObject;     // +0x13c
	char pad_0x140[0x10];
	std::list<sScriptSource_008B4720> mSources;               // +0x150
	int mLine;                                       // +0x154
};

#pragma code_seg(".text$008B4720")
void cGZWinLuaScriptView_008B4720::SelectCurrentSource()
{
	if (mLevel != -1)
	{
		sScriptSource_008B4720 source;
		if (mDebugger->GetSourceInfo(mLevel, mObject.AsPPVoid(), &source.path, &source.name, &mLine, 0, 0))
		{
			source.title = source.name;
			ShortenSourceName_008B4720(&source.title);
			source.text.AsPPVoid();
			ReadSourceText_008B4720(&source.text, &source.path);
			mSources.push_back(source);
			ShowLine_008B4720(mLine);
		}
	}
	UpdateTitle_008B4720();
	UpdateButtons_008B4720();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

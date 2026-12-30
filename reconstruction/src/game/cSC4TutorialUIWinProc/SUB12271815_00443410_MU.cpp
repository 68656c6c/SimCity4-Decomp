#include <string>
#include <vector>
// codegen-only: novtable on both interface bases: the string constructors at 0x00443544 and 0x004435D9
// store only the cRZString vtable, no interface vtable before it.
#define GZ_UNKNOWN_NOVTABLE
#include "gzcom.h"
#include "cRZString.h"
#include "cRZVariant.h"

uint32_t __cdecl RZHexToULong_00443410(const char *text);   // 0x0090FCEF

class cIGZWin : public cIGZUnknown
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
	virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
	virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
	virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
	virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
	virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88();
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // +0x8c
	virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
	virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
	virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
	virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
	virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
	virtual void vfn_0xe0(); virtual void vfn_0xe4(); virtual void vfn_0xe8(); virtual void vfn_0xec();
	virtual void vfn_0xf0(); virtual void vfn_0xf4(); virtual void vfn_0xf8(); virtual void vfn_0xfc();
	virtual void vfn_0x100(); virtual void vfn_0x104(); virtual void vfn_0x108(); virtual void vfn_0x10c();
	virtual uint32_t SetFlag(uint32_t flag, bool on);   // +0x110
	virtual void vfn_0x114(); virtual void vfn_0x118(); virtual void vfn_0x11c();
	virtual void vfn_0x120(); virtual void vfn_0x124(); virtual void vfn_0x128(); virtual void vfn_0x12c();
	virtual void vfn_0x130(); virtual void vfn_0x134(); virtual void vfn_0x138(); virtual void vfn_0x13c();
	virtual void vfn_0x140(); virtual void vfn_0x144(); virtual void vfn_0x148(); virtual void vfn_0x14c();
	virtual void vfn_0x150(); virtual void vfn_0x154(); virtual void vfn_0x158(); virtual void vfn_0x15c();
	virtual void vfn_0x160(); virtual void vfn_0x164(); virtual void vfn_0x168(); virtual void vfn_0x16c();
	virtual void vfn_0x170(); virtual void vfn_0x174(); virtual void vfn_0x178(); virtual void vfn_0x17c();
	virtual void vfn_0x180(); virtual void vfn_0x184(); virtual void vfn_0x188(); virtual void vfn_0x18c();
	virtual void vfn_0x190(); virtual void vfn_0x194(); virtual void vfn_0x198(); virtual void vfn_0x19c();
	virtual void vfn_0x1a0(); virtual void vfn_0x1a4(); virtual void vfn_0x1a8(); virtual void vfn_0x1ac();
	virtual void vfn_0x1b0(); virtual void vfn_0x1b4(); virtual void vfn_0x1b8(); virtual void vfn_0x1bc();
	virtual void vfn_0x1c0(); virtual void vfn_0x1c4();
	virtual bool SetParam(uint32_t id, cIGZVariant *value);   // +0x1c8
};

class cIGZWinGen_00443410 : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();   // +0xc
};

// Smart pointer that releases a GZCOM interface when it goes out of scope.
template <class T> class cRZAutoRefCount
{
public:
	cRZAutoRefCount() : p(0) {}
	cRZAutoRefCount(T *q) : p(q)
	{
		if (p)
			p->AddRef();
	}
	~cRZAutoRefCount()
	{
		if (p)
			p->Release();
	}
	cRZAutoRefCount &operator=(T *q)
	{
		if (q != p)
		{
			T *old = p;
			if (q)
				q->AddRef();
			p = q;
			if (old)
				old->Release();
		}
		return *this;
	}
	T *operator->() const { return p; }
	operator T *() const { return p; }

	T *p;
};
class cSC4TutorialUIWinProc_00443410
{
public:
	void DoSpecialDocumentProcessing(cRZString &doc);
private:
	char pad_0x00[0x10];
	cRZAutoRefCount<cIGZWinGen_00443410> mpWindow;   // +0x10
};

#pragma code_seg(".text$00443410")
// Runs the commands in the comments of a tutorial text: <!-- legacy id=.. winflag_visible=.. winflag_enabled=.. href=".." -->
// (*(s.end() - 1) for the last character as in the matched 0x008F7966 and 0x00914C70)
void cSC4TutorialUIWinProc_00443410::DoSpecialDocumentProcessing(cRZString &doc)
{
	if (!mpWindow)
		return;
	uint32_t start = doc.find("<!--");
	uint32_t end = 0;
	while (start != std::string::npos && end != std::string::npos)
	{
		end = doc.find("-->");
		if (end != std::string::npos)
		{
			cRZAutoRefCount<cIGZWin> win;
			cRZString comment(doc, start, end - 1);
			cRZString token;
			int count = 0;
			comment.Trim();
			while (comment.SplitTokenSeparated(' ', token))
			{
				cRZString key;
				if (token == "<!--" || token == "-->")
					continue;
				if (count == 0)
				{
					token.MakeLower();
					if (!(token == "legacy"))   // != gives 4 other rows
						break;
					count++;
				}
				else if (token.SplitTokenSeparated('=', key))
				{
					key.Trim();
					key.MakeLower();
					token.Trim();
					token.MakeLower();
					if (key == "id")
					{
						uint32_t id = RZHexToULong_00443410(token.c_str());
						win = mpWindow->AsIGZWin()->GetChildWindowFromIDRecursive(id);
					}
					else if (key == "winflag_visible")
					{
						if (win)
							win->SetFlag(1, token == "yes");
					}
					else if (key == "winflag_enabled")
					{
						if (win)
							win->SetFlag(2, token == "yes");
					}
					else if (key == "href")
					{
						if (win)
						{
							if (token.size() != 0 && token[0] == '"')
								token.erase(0, 1);
							if (token.size() != 0 && *(token.end() - 1) == '"')
								token.resize(token.size() - 1, '\0');
							if (token.size() != 0)
							{
								cRZAutoRefCount<cIGZVariant> value(new cRZVariant(token));
								win->SetParam(0x0a8fe6cb, value);   // the link text, read by DoMessage (0x00444160)
							}
						}
					}
					count++;
				}
			}
			start = doc.find("<!--", end);
		}
	}
}
#pragma code_seg()

// submitted: noratheexplora; model Claude Opus 5.6

// flags: o1
// cGZFontSys_00895A1C (vtable 0x00AC5488 slot 10): finds a loaded font resource by path, type and flags, or creates, sets up and
// registers a new one. Names inferred.
#include <string.h>
#include <string>
#include <list>
#include <map>
#include <set>
#include "cIGZString.h"
#include "cRZString.h"

extern "C" __declspec(dllimport) unsigned int __stdcall GetWindowsDirectoryA_00895A1C(char *buffer, unsigned int size);
bool FileExists(const cRZString &path);   // 0x00919E96
bool IsPathSeparator_00895A1C(char c);   // 0x005F8FE0

// a font resource (0x15C bytes, constructor 0x00899AAB)
class cGZFontRes_00895A1C
{
public:
	cGZFontRes_00895A1C();                                         // 0x00899AAB
	static void *operator new(size_t size);                  // 0x005E55E0
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();                            // +0x04
	virtual uint32_t Release();                           // +0x08
	virtual bool Init();                                  // +0x0C
	virtual bool Shutdown();                              // +0x10
	virtual void GetName(cIGZString &name);               // +0x14
	virtual void vfn_0x18_00895A1C();
	virtual uint32_t GetStyle();                          // +0x1C
	virtual void SetFlags(uint32_t flags, bool b);        // +0x20
	virtual uint32_t GetKind();                           // +0x24
	virtual uint32_t GetType();                           // +0x28
	virtual void SetType(uint32_t type);                  // +0x2C
	virtual void vfn_0x30_00895A1C();
	virtual void vfn_0x34_00895A1C();
	virtual void vfn_0x38_00895A1C();
	virtual void vfn_0x3c_00895A1C();
	virtual void SetAntialias(uint32_t v);                // +0x40
	virtual void vfn_0x44_00895A1C();
	virtual void vfn_0x48_00895A1C();
	virtual void vfn_0x4c_00895A1C();
	virtual void vfn_0x50_00895A1C();
	virtual void vfn_0x54_00895A1C();
	virtual void SetPath(const cIGZString &path);         // +0x58
	virtual void vfn_0x5c_00895A1C();
	virtual void SetValue60(uint32_t v);                  // +0x60
	virtual void vfn_0x64_00895A1C(); virtual void vfn_0x68_00895A1C(); virtual void vfn_0x6c_00895A1C(); virtual void vfn_0x70_00895A1C();
	virtual void vfn_0x74_00895A1C(); virtual void vfn_0x78_00895A1C(); virtual void vfn_0x7c_00895A1C(); virtual void vfn_0x80_00895A1C();
	virtual void vfn_0x84_00895A1C(); virtual void vfn_0x88_00895A1C(); virtual void vfn_0x8c_00895A1C(); virtual void vfn_0x90_00895A1C();
	virtual void vfn_0x94_00895A1C(); virtual void vfn_0x98_00895A1C(); virtual void vfn_0x9c_00895A1C(); virtual void vfn_0xa0_00895A1C();
	virtual void vfn_0xa4_00895A1C(); virtual void vfn_0xa8_00895A1C(); virtual void vfn_0xac_00895A1C(); virtual void vfn_0xb0_00895A1C();
	virtual void vfn_0xb4_00895A1C(); virtual void vfn_0xb8_00895A1C(); virtual void vfn_0xbc_00895A1C(); virtual void vfn_0xc0_00895A1C();
	virtual void vfn_0xc4_00895A1C(); virtual void vfn_0xc8_00895A1C(); virtual void vfn_0xcc_00895A1C(); virtual void vfn_0xd0_00895A1C();
	virtual void vfn_0xd4_00895A1C();
	virtual void SetValueD8(uint32_t v);                  // +0xD8
	char pad_0x04[0x15c - 4];
};

class cIGZFrameWork_00895A1C
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool GetSystemService(uint32_t clsid, uint32_t iid, void **out);   // +0x0C
};
cIGZFrameWork_00895A1C *RZGetFramework();   // 0x0090DDF1

typedef std::pair<cGZFontRes_00895A1C *, uint32_t> tFontRef_00895A1C;   // resource, flags
typedef std::list<tFontRef_00895A1C> tFontRefList_00895A1C;

struct cFontEntry_00895A1C
{
	tFontRefList_00895A1C refs;
	cRZString family;
	uint32_t style;
	uint32_t kind;
	uint32_t fileType;
};

struct cTypeRange_00895A1C
{
	uint32_t first;
	uint32_t last;
};

typedef std::map<cRZString, cFontEntry_00895A1C> tFontMap_00895A1C;
typedef std::map<cRZString, cTypeRange_00895A1C> tRangeMap_00895A1C;
typedef std::set<cRZString> tNameSet_00895A1C;

class cGZFontSys_00895A1C
{
public:
	cGZFontRes_00895A1C *Make(const cIGZString &path, uint32_t type, uint32_t flags, bool keep);

	char pad_0x00[0x14];
	uint32_t defaultAntialias;
	cTypeRange_00895A1C antialiasRange;
	uint32_t field_0x20;
	uint32_t field_0x24;
	tNameSet_00895A1C families;
	char pad_0x34[0xc];
	tFontMap_00895A1C fonts;
	char pad_0x4c[0x18];
	tRangeMap_00895A1C antialiasRanges;
};

#pragma code_seg(".text$00895A1C")
cGZFontRes_00895A1C *cGZFontSys_00895A1C::Make(const cIGZString &path, uint32_t type, uint32_t flags, bool keep)
{
	cGZFontRes_00895A1C *font = 0;
	cRZString fullPath_00895A1C(path);
	if (!FileExists(fullPath_00895A1C))
	{
		cRZString relativePath_00895A1C(fullPath_00895A1C);
		char directory[0x200];
		unsigned int length = GetWindowsDirectoryA_00895A1C(directory, sizeof(directory));
		if (length > 0 && length <= sizeof(directory))
		{
			fullPath_00895A1C = directory;
			if (!IsPathSeparator_00895A1C(fullPath_00895A1C.end()[-1]))
				fullPath_00895A1C.push_back('\\');
			fullPath_00895A1C.append("Fonts");
			fullPath_00895A1C.push_back('\\');
			fullPath_00895A1C.append(relativePath_00895A1C);
		}
	}
	if (type == 0)
		return 0;
	if (keep)
	{
		tFontMap_00895A1C::iterator end = fonts.end();
		for (tFontMap_00895A1C::iterator entry = fonts.begin(); entry != end; ++entry)
		{
			if (entry->first.IsEqual(&fullPath_00895A1C, true))
			{
				tFontRefList_00895A1C::iterator last = entry->second.refs.end();
				for (tFontRefList_00895A1C::iterator ref = entry->second.refs.begin(); ref != last; ++ref)
				{
					cGZFontRes_00895A1C *known = ref->first;
					if (known->GetType() == type && ref->second == flags)
					{
						font = known;
						break;
					}
				}
			}
		}
	}
	if (!font)
	{
		if (!RZGetFramework()->GetSystemService(0x1aa404ac, 0x10673960, (void **)&font))
		{
			font = new cGZFontRes_00895A1C;
			font->AddRef();
		}
		font->SetPath(fullPath_00895A1C);
		font->SetType(type);
		font->SetFlags(flags, true);
		font->SetValue60(field_0x20);
		font->SetValueD8(field_0x24);
		uint32_t antialias = defaultAntialias;
		if (antialiasRange.first <= type && type <= antialiasRange.last)
			antialias = 1;
		else
		{
			cRZString name;
			font->GetName(name);
			tRangeMap_00895A1C::iterator range = antialiasRanges.find(name);
			if (range != antialiasRanges.end() && range->second.first <= type && type <= range->second.last)
				antialias = 1;
		}
		font->SetAntialias(antialias);
		if (font->Init())
		{
			if (keep)
			{
				tFontMap_00895A1C::iterator entry = fonts.find(cRZString(fullPath_00895A1C));
				tFontRef_00895A1C ref(font, flags);
				if (entry == fonts.end())
				{
					tFontMap_00895A1C::value_type value(fullPath_00895A1C, cFontEntry_00895A1C());
					font->GetName(value.second.family);
					value.second.style = font->GetStyle();
					value.second.kind = font->GetKind();
					value.second.refs.insert(value.second.refs.end(), ref);
					fonts.insert(value);
					value.second.family.MakeLower();
					families.insert(value.second.family);
				}
				else
					entry->second.refs.push_back(ref);
			}
		}
		else
		{
			font->Release();
			font = 0;
		}
	}
	if (font)
	{
		font->AddRef();
		if (!keep)
			font->Release();
	}
	return font;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

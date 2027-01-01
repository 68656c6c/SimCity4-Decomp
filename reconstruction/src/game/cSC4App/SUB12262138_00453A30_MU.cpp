// codegen-only: novtable on both interface bases, because the string constructors store only the cRZString
// vtable; tested in this file: both plain 0.119, only cIGZString 0.119, only cIGZUnknown 0.119.
#define GZ_UNKNOWN_NOVTABLE
#include <string>
#include <vector>
#include "cSC4App.h"

class cIGZPieFontSvc_00453A30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00453A30();
	virtual void vfn_0x10_00453A30();
	virtual void vfn_0x14_00453A30();
	virtual void vfn_0x18_00453A30();
	virtual void vfn_0x1c_00453A30();
	virtual void vfn_0x20_00453A30();
	virtual void vfn_0x24_00453A30();
	virtual void vfn_0x28_00453A30();
	virtual void vfn_0x2c_00453A30();
	virtual void vfn_0x30_00453A30();
	virtual void vfn_0x34_00453A30();
	virtual bool AddFontFile(const cIGZString &path);          // +0x38
	virtual bool AddFontDirectory(const cIGZString &path);     // +0x3c
	virtual void vfn_0x40_00453A30();
	virtual bool AddPreferredFont(const cIGZString &name);     // +0x44
	virtual uint32_t GetSystemFontNames(char (*names)[0x88], uint32_t maxCount);   // +0x48
};
cIGZPieFontSvc_00453A30 *RZGetPieFontSvc_00453A30();   // 0x00913D22

class cIGZLanguageSvc_00453A30
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00453A30();
	virtual void vfn_0x10_00453A30();
	virtual void vfn_0x14_00453A30();
	virtual void vfn_0x18_00453A30();
	virtual uint32_t GetCurrentLanguage();   // +0x1c
};
cIGZLanguageSvc_00453A30 *RZGetLanguageSvc_00453A30();   // 0x00913D7A

bool RZFileExists_00453A30(const cRZString &path);   // 0x00919E96
bool SC4GetSystemFontDirectory_00453A30(cRZString &path);   // 0x005FA8E0

#pragma code_seg(".text$00453A30")
void cSC4App::SetupFontSet()
{
	cIGZPieFontSvc_00453A30 *fontSvc = RZGetPieFontSvc_00453A30();
	if (!fontSvc)
		return;
	cRZString dir;
	GetPluginDirectory(dir);
	fontSvc->AddFontDirectory(dir);
	dir = mDataDir + "Fonts" + '\\';
	fontSvc->AddFontDirectory(dir);
	uint32_t language = RZGetLanguageSvc_00453A30()->GetCurrentLanguage();
	if (language == 0xf || language == 0x11 || language == 0x12 || language == 0x14 || language == 0x13)
	{
		std::vector<cRZString> fonts;
		fonts.push_back(cRZString("arial mt"));
		fonts.push_back(cRZString("arta"));
		fonts.push_back(cRZString("courier ld"));
		fonts.push_back(cRZString("stoclet"));
		switch (language)
		{
		case 0xf:
			fonts.push_back(cRZString("mhei gb "));
			fonts.push_back(cRZString("mhei b5"));
			fonts.push_back(cRZString("hy round gothic"));
			fonts.push_back(cRZString("cordiaupc"));
			break;
		case 0x11:
			fonts.push_back(cRZString("hg-gothic"));
			fonts.push_back(cRZString("mhei b5"));
			fonts.push_back(cRZString("hy round gothic"));
			fonts.push_back(cRZString("cordiaupc"));
			break;
		case 0x12:
			fonts.push_back(cRZString("hg-gothic"));
			fonts.push_back(cRZString("mhei gb"));
			fonts.push_back(cRZString("hy round gothic"));
			fonts.push_back(cRZString("cordiaupc"));
			break;
		case 0x14:
		{
			fonts.push_back(cRZString("hg-gothic"));
			fonts.push_back(cRZString("mhei gb"));
			fonts.push_back(cRZString("mhei b5"));
			fonts.push_back(cRZString("cordiaupc"));
			cRZString path;
			if (SC4GetSystemFontDirectory_00453A30(path))
			{
				path.append("Gulim.ttc");
				if (RZFileExists_00453A30(path) && fontSvc->AddFontFile(path))
					fonts.push_back(cRZString("hy round gothic"));
			}
			break;
		}
		case 0x13:
		{
			fonts.push_back(cRZString("hg-gothic"));
			fonts.push_back(cRZString("mhei gb"));
			fonts.push_back(cRZString("mhei b5"));
			fonts.push_back(cRZString("hy round gothic"));
			cRZString path;
			if (SC4GetSystemFontDirectory_00453A30(path))
			{
				path.append("micross.ttf");
				if (RZFileExists_00453A30(path) && fontSvc->AddFontFile(path))
					fonts.push_back(cRZString("cordiaupc"));
			}
			break;
		}
		}
		cRZString name;
		char names[0x40][0x88];
		uint32_t count = fontSvc->GetSystemFontNames(names, 0x40);
		for (uint32_t i = 0; i < count; i++)
		{
			name = names[i];
			name.MakeLower();
			for (uint32_t j = 0; j < fonts.size(); j++)
			{
				if (name.find(fonts[j]) != std::string::npos)
					fontSvc->AddPreferredFont(name);
			}
		}
	}
}
#pragma code_seg()

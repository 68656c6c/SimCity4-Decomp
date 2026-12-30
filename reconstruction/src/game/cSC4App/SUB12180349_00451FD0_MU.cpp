#include <string>
#include <vector>
#include "cRZString.h"
// The game's STLport copies char* ranges with a __copy byte loop, not memmove.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

class cIGZLanguageManager_00451FD0
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual void vfn_0x0c_00451FD0();
	virtual void vfn_0x10_00451FD0();
	virtual void AddAvailableLanguage(int language);   // +0x14
	virtual void vfn_0x18_00451FD0();
	virtual void vfn_0x1c_00451FD0();
	virtual void vfn_0x20_00451FD0();
	virtual void vfn_0x24_00451FD0();
	virtual void vfn_0x28_00451FD0();
	virtual void vfn_0x2c_00451FD0();
	virtual void vfn_0x30_00451FD0();
	virtual void vfn_0x34_00451FD0();
	virtual void vfn_0x38_00451FD0();
	virtual bool GetLanguageDirectoryName(cIGZString &out, int language);   // +0x3c
};
cIGZLanguageManager_00451FD0 *RZGetLanguageManager_00451FD0();   // 0x00913D7A

bool RZDirectoryExists_00451FD0(const cRZString &path);   // 0x0091B312 (takes a wildcard pattern here)

class cSC4App_00451FD0
{
public:
	virtual void vfn_0x00_00451FD0();
	char pad_0x4[0x9c];
	cRZString dataDirectory;   // +0xa0
	void FindAndRegisterAllAvailableLanguages();
};

#pragma code_seg(".text$00451FD0")
void cSC4App_00451FD0::FindAndRegisterAllAvailableLanguages()
{
	cIGZLanguageManager_00451FD0 *languageManager = RZGetLanguageManager_00451FD0();
	cRZString languagePath;
	cRZString pattern;
	cRZString directoryName;
	for (int language = 1; language < 0x2d; language++)
	{
		if (languageManager->GetLanguageDirectoryName(directoryName, language))
		{
			languagePath = cRZString(dataDirectory + directoryName + '\\');
			pattern = cRZString(languagePath + "*.str*");
			if (RZDirectoryExists_00451FD0(pattern))
				languageManager->AddAvailableLanguage(language);
			else
			{
				pattern = cRZString(languagePath + "*.dat");
				if (RZDirectoryExists_00451FD0(pattern))
					languageManager->AddAvailableLanguage(language);
			}
		}
	}
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5

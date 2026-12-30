// cSC4View3DWin_007EF820::ReadTunableValues: camera values from the view's exemplar, the
// render properties from the game's ini file and from the command line.
// codegen-only: the root interface has no vtable stores in this object (see gzcom.h); plain form tested: 0.327.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

class cIGZCmdLine_007EF820 : public cIGZUnknown
{
public:
	virtual int argc() const = 0;
	virtual const char *argv_007EF820(int index) const = 0;
	virtual bool GetCommandLineText_007EF820(cIGZString &out) const = 0;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual int FindSubString_007EF820(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual bool IsSwitchPresent(char option, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_007EF820(char option, int startIndex) const = 0;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm) const = 0;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_007EF820(const cIGZString &searchTerm, int startIndex) const = 0;
	virtual bool InsertArgument_007EF820(const cIGZString &arg, int index) = 0;
	virtual bool EraseArgument(int index) = 0;
};
class cRZCmdLine_007EF820 : public cIGZCmdLine_007EF820
{
public:
	cRZCmdLine_007EF820(const cIGZCmdLine_007EF820 &cmdLine);   // 0x00914A30
	virtual ~cRZCmdLine_007EF820();   // 0x00419490

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual int argc() const;   // 0x00913E8A
	virtual const char *argv_007EF820(int index) const;
	virtual bool GetCommandLineText_007EF820(cIGZString &out) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int FindSubString_007EF820(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual bool IsSwitchPresent(char option, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch_007EF820(char option, int startIndex) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm) const;
	virtual bool IsSwitchPresent(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const;   // 0x009143CB
	virtual int GetIndexOfSwitch_007EF820(const cIGZString &searchTerm, int startIndex) const;
	virtual bool InsertArgument_007EF820(const cIGZString &arg, int index);
	virtual bool EraseArgument(int index);   // 0x00914C25
	virtual const cRZString &operator[](int index) const;

protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};
class cIGZFramework : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007EF820(); virtual void vfn_0x10_007EF820(); virtual void vfn_0x14_007EF820(); virtual void vfn_0x18_007EF820();
	virtual void vfn_0x1c_007EF820(); virtual void vfn_0x20_007EF820(); virtual void vfn_0x24_007EF820(); virtual void vfn_0x28_007EF820();
	virtual void vfn_0x2c_007EF820(); virtual void vfn_0x30_007EF820(); virtual void vfn_0x34_007EF820(); virtual void vfn_0x38_007EF820();
	virtual void vfn_0x3c_007EF820(); virtual void vfn_0x40_007EF820(); virtual void vfn_0x44_007EF820(); virtual void vfn_0x48_007EF820();
	virtual void vfn_0x4c_007EF820(); virtual void vfn_0x50_007EF820();
	virtual cIGZCmdLine_007EF820 *CommandLine();   // +0x54
};
cIGZFramework *RZGetFramework();   // 0x008793EC

// an ini file; EnumEntries() hands every key and value of a section to the callback
class cRZIniFile_007EF820
{
public:
	cRZIniFile_007EF820(const cRZString &path);   // 0x0091CEE3
	virtual ~cRZIniFile_007EF820();   // 0x0091CDE3
	bool EnumEntries(const cRZString &section, void (*callback)(const cRZString *key, const cRZString *value, void *context), void *context);   // 0x0091D91C

private:
	uint8_t pad_0x04[0x3c - 0x04];
};

struct cGZPersistResourceKey
{
	cGZPersistResourceKey(uint32_t t, uint32_t g, uint32_t i) : type(t), group(g), instance(i) {}
	uint32_t type, group, instance;
};
class cISCPropertyHolder_007EF820;
class cISCResExemplar_007EF820 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007EF820(); virtual void vfn_0x10_007EF820(); virtual void vfn_0x14_007EF820(); virtual void vfn_0x18_007EF820();
	virtual cISCPropertyHolder_007EF820 *AsISCPropertyHolder();   // +0x1c
};
class cIGZPersistResourceManager_007EF820 : public cIGZUnknown
{
public:
	virtual bool GetResource(const cGZPersistResourceKey &key, uint32_t riid, cISCResExemplar_007EF820 **resource, uint32_t flags, void *filter);   // +0x0c
};
class cISC4App_007EF820 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_007EF820(); virtual void vfn_0x10_007EF820(); virtual void vfn_0x14_007EF820(); virtual void vfn_0x18_007EF820();
	virtual void vfn_0x1c_007EF820(); virtual void vfn_0x20_007EF820(); virtual void vfn_0x24_007EF820(); virtual void vfn_0x28_007EF820();
	virtual void vfn_0x2c_007EF820(); virtual void vfn_0x30_007EF820(); virtual void vfn_0x34_007EF820(); virtual void vfn_0x38_007EF820();
	virtual void vfn_0x3c_007EF820(); virtual void vfn_0x40_007EF820(); virtual void vfn_0x44_007EF820(); virtual void vfn_0x48_007EF820();
	virtual void vfn_0x4c_007EF820(); virtual void vfn_0x50_007EF820(); virtual void vfn_0x54_007EF820(); virtual void vfn_0x58_007EF820();
	virtual void vfn_0x5c_007EF820(); virtual void vfn_0x60_007EF820(); virtual void vfn_0x64_007EF820(); virtual void vfn_0x68_007EF820();
	virtual void vfn_0x6c_007EF820(); virtual void vfn_0x70_007EF820();
	virtual void GetAppIniFilePath(cIGZString &path);   // +0x74
};
extern cIGZPersistResourceManager_007EF820 *gResourceManager_007EF820;   // 0x00B43CA8
extern cISC4App_007EF820 *gSC4App_007EF820;   // 0x00B43C94

bool GetPropertyValue_007EF820(cISCPropertyHolder_007EF820 *properties, uint32_t property, float *value);   // 0x005FD4F0
bool GetPropertyValue_007EF820(cISCPropertyHolder_007EF820 *properties, uint32_t property, bool *value);   // 0x005FD390
bool RZSplitString_007EF820(const char *text, uint32_t length, char separator, cRZString *parts, uint32_t *count);   // 0x00910BD3
void SetRenderPropertyCallback_007EF820(const cRZString *key, const cRZString *value, void *context);   // 0x007EDE30

class cSC4View3DWin_007EF820
{
public:
	void ReadTunableValues();
	bool SetRenderProperty_007EF820(const cIGZString *name, const cIGZString *value);   // 0x007ECDA0

private:
	uint8_t pad_0x000[0x334];
	float field_0x334;
	bool field_0x338;
	uint8_t pad_0x339[0x340 - 0x339];
	float field_0x340;
	float field_0x344;
};

#pragma code_seg(".text$007EF820")
void cSC4View3DWin_007EF820::ReadTunableValues()
{
	// (the key keeps a stack slot of its own)
	cGZPersistResourceKey key(0x6534284a, 0x690f693f, 0xe90f6c84);
	cISCResExemplar_007EF820 *exemplar;
	if (gResourceManager_007EF820->GetResource(key, 0xa52160f5, &exemplar, 0, 0))
	{
		cISCPropertyHolder_007EF820 *properties = exemplar->AsISCPropertyHolder();
		GetPropertyValue_007EF820(properties, 0x4975dd20, &field_0x334);
		GetPropertyValue_007EF820(properties, 0x4975dd25, &field_0x338);
		GetPropertyValue_007EF820(properties, 0x49e5522f, &field_0x340);
		GetPropertyValue_007EF820(properties, 0xa9e581fb, &field_0x344);
		exemplar->Release();
	}

	cRZString path;
	gSC4App_007EF820->GetAppIniFilePath(path);
	cRZIniFile_007EF820 iniFile_007EF820(path);
	iniFile_007EF820.EnumEntries(cRZString("Render Properties"), SetRenderPropertyCallback_007EF820, this);

	// each -RenderProp:name,value of the command line; a used one is taken out of the copy
	cRZCmdLine_007EF820 commandLine_007EF820(*RZGetFramework()->CommandLine());
	cRZString switchName_007EF820("RenderProp");
	cRZString value;
	cRZString parts[2];
	while (commandLine_007EF820.IsSwitchPresent(switchName_007EF820, value, true))
	{
		uint32_t count = 2;
		if (RZSplitString_007EF820(value.c_str(), value.size(), ',', parts, &count) && count == 2)
			SetRenderProperty_007EF820(&parts[0], &parts[1]);
		else
		{
			count = 2;
			if (RZSplitString_007EF820(value.c_str(), value.size(), ' ', parts, &count) && count == 2)
				SetRenderProperty_007EF820(&parts[0], &parts[1]);
		}
		for (int i = 0, argumentCount = commandLine_007EF820.argc(); i < argumentCount; i++)
		{
			if (commandLine_007EF820[i].Find(switchName_007EF820.c_str(), 0, true) == 1)
			{
				commandLine_007EF820.EraseArgument(i);
				break;
			}
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

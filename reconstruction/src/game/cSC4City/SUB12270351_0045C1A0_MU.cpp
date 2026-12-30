#include <string>
#include <vector>
#include "gzcom.h"
#include "cRZString.h"

class cIGZCmdLine_0045C1A0 : public cIGZUnknown
{
public:
	virtual int argc() const = 0;
	virtual const char *argv_0045C1A0(int index) const = 0;
	virtual bool GetCommandLineText_0045C1A0(cIGZString &out) const = 0;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual int FindSubString_0045C1A0(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual bool IsSwitchPresent_0045C1A0(char option, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_0045C1A0(char option, int startIndex) const = 0;
	virtual bool IsSwitchPresent_0045C1A0(const cIGZString &searchTerm) const = 0;
	virtual bool IsSwitchPresent_0045C1A0(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_0045C1A0(const cIGZString &searchTerm, int startIndex) const = 0;
	virtual bool InsertArgument_0045C1A0(const cIGZString &arg, int index) = 0;
	virtual bool EraseArgument_0045C1A0(int index) = 0;
};
class cRZCmdLine_0045C1A0 : public cIGZCmdLine_0045C1A0
{
public:
	cRZCmdLine_0045C1A0(const char *commandLine_0045C1A0);   // 0x914E14
	virtual ~cRZCmdLine_0045C1A0();                 // 0x419490
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual int argc() const;              // 0x913E8A
	virtual const char *argv_0045C1A0(int index) const;
	virtual bool GetCommandLineText_0045C1A0(cIGZString &out) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int FindSubString_0045C1A0(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual bool IsSwitchPresent_0045C1A0(char option, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch_0045C1A0(char option, int startIndex) const;
	virtual bool IsSwitchPresent_0045C1A0(const cIGZString &searchTerm) const;
	virtual bool IsSwitchPresent_0045C1A0(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch_0045C1A0(const cIGZString &searchTerm, int startIndex) const;
	virtual bool InsertArgument_0045C1A0(const cIGZString &arg, int index);
	virtual bool EraseArgument_0045C1A0(int index);
	virtual const cRZString &operator[](int index) const;   // +0x40
protected:
	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};
class cRZVariant_0045C1A0_0045C1A0   // 0x14 bytes
{
public:
	cRZVariant_0045C1A0_0045C1A0(const cIGZString &value);   // 0x915CDE
	cRZVariant_0045C1A0_0045C1A0(uint32_t value);            // 0x915D94
	cRZVariant_0045C1A0_0045C1A0(bool value);                // 0x915E8E
	~cRZVariant_0045C1A0_0045C1A0();                         // 0x915EB5
	char pad_0x00[0x14];
};
class cIGZVariant_0045C1A0_0045C1A0
{
public:
	virtual void vfn_0x00_0045C1A0(); virtual void vfn_0x04_0045C1A0(); virtual void vfn_0x08_0045C1A0(); virtual void vfn_0x0c_0045C1A0(); virtual void vfn_0x10_0045C1A0(); virtual void vfn_0x14_0045C1A0(); virtual void vfn_0x18_0045C1A0(); virtual void vfn_0x1c_0045C1A0(); virtual void vfn_0x20_0045C1A0();
	virtual bool GetValBool();                      // +0x24
	virtual void vfn_0x28_0045C1A0(); virtual void vfn_0x2c_0045C1A0(); virtual void vfn_0x30_0045C1A0(); virtual void vfn_0x34_0045C1A0(); virtual void vfn_0x38_0045C1A0(); virtual void vfn_0x3c_0045C1A0(); virtual void vfn_0x40_0045C1A0(); virtual void vfn_0x44_0045C1A0(); virtual void vfn_0x48_0045C1A0(); virtual void vfn_0x4c_0045C1A0(); virtual void vfn_0x50_0045C1A0(); virtual void vfn_0x54_0045C1A0(); virtual void vfn_0x58_0045C1A0(); virtual void vfn_0x5c_0045C1A0(); virtual void vfn_0x60_0045C1A0(); virtual void vfn_0x64_0045C1A0(); virtual void vfn_0x68_0045C1A0(); virtual void vfn_0x6c_0045C1A0(); virtual void vfn_0x70_0045C1A0(); virtual void vfn_0x74_0045C1A0(); virtual void vfn_0x78_0045C1A0(); virtual void vfn_0x7c_0045C1A0(); virtual void vfn_0x80_0045C1A0(); virtual void vfn_0x84_0045C1A0(); virtual void vfn_0x88_0045C1A0(); virtual void vfn_0x8c_0045C1A0(); virtual void vfn_0x90_0045C1A0(); virtual void vfn_0x94_0045C1A0(); virtual void vfn_0x98_0045C1A0(); virtual void vfn_0x9c_0045C1A0(); virtual void vfn_0xa0_0045C1A0(); virtual void vfn_0xa4_0045C1A0(); virtual void vfn_0xa8_0045C1A0(); virtual void vfn_0xac_0045C1A0(); virtual void vfn_0xb0_0045C1A0(); virtual void vfn_0xb4_0045C1A0(); virtual void vfn_0xb8_0045C1A0(); virtual void vfn_0xbc_0045C1A0(); virtual void vfn_0xc0_0045C1A0(); virtual void vfn_0xc4_0045C1A0(); virtual void vfn_0xc8_0045C1A0(); virtual void vfn_0xcc_0045C1A0(); virtual void vfn_0xd0_0045C1A0(); virtual void vfn_0xd4_0045C1A0(); virtual void vfn_0xd8_0045C1A0();
	virtual void GetValString(cIGZString &value);   // +0xdc
};
class cIGZCommandParameterSet_0045C1A0_0045C1A0
{
public:
	virtual void vfn_0x00_0045C1A0(); virtual void vfn_0x04_0045C1A0(); virtual void vfn_0x08_0045C1A0(); virtual void vfn_0x0c_0045C1A0(); virtual void vfn_0x10_0045C1A0();
	virtual cIGZVariant_0045C1A0_0045C1A0 *GetParameter(int index);        // +0x14
	virtual cIGZVariant_0045C1A0_0045C1A0 *GetParameter_2(int index);       // +0x18
	virtual void SetParameter(int index, const cRZVariant_0045C1A0_0045C1A0 &value);   // +0x1c
	virtual void vfn_0x20_0045C1A0(); virtual void vfn_0x24_0045C1A0();
	virtual void SetStatusParameterValue(int result);                           // +0x28
};
class cIGZMessage2_0045C1A0_0045C1A0
{
public:
	virtual void vfn_0x00_0045C1A0(); virtual void vfn_0x04_0045C1A0(); virtual void vfn_0x08_0045C1A0(); virtual void vfn_0x0c_0045C1A0();
	virtual uint32_t GetType();     // +0x10
	virtual void vfn_0x14_0045C1A0(); virtual void vfn_0x18_0045C1A0(); virtual void vfn_0x1c_0045C1A0(); virtual void vfn_0x20_0045C1A0();
	virtual uint32_t GetData1();    // +0x24
	virtual void *GetVoid1();       // +0x28
	virtual void vfn_0x2c_0045C1A0(); virtual void vfn_0x30_0045C1A0(); virtual void vfn_0x34_0045C1A0(); virtual void vfn_0x38_0045C1A0();
	virtual void *GetVoid2();       // +0x3c
	virtual void vfn_0x40_0045C1A0(); virtual void vfn_0x44_0045C1A0(); virtual void vfn_0x48_0045C1A0(); virtual void vfn_0x4c_0045C1A0();
	virtual void *GetVoid3();       // +0x50
	virtual void vfn_0x54_0045C1A0(); virtual void vfn_0x58_0045C1A0(); virtual void vfn_0x5c_0045C1A0();
	virtual int GetData4();         // +0x60
};
class cISC4City_0045C1A0_0045C1A0
{
public:
	virtual void vfn_0x00_0045C1A0(); virtual void vfn_0x04_0045C1A0(); virtual void vfn_0x08_0045C1A0(); virtual void vfn_0x0c_0045C1A0(); virtual void vfn_0x10_0045C1A0(); virtual void vfn_0x14_0045C1A0(); virtual void vfn_0x18_0045C1A0(); virtual void vfn_0x1c_0045C1A0(); virtual void vfn_0x20_0045C1A0(); virtual void vfn_0x24_0045C1A0(); virtual void vfn_0x28_0045C1A0(); virtual void vfn_0x2c_0045C1A0(); virtual void vfn_0x30_0045C1A0();
	virtual void SetCityName_0045C1A0(const cIGZString &name);     // +0x34
	virtual void vfn_0x38_0045C1A0(); virtual void vfn_0x3c_0045C1A0(); virtual void vfn_0x40_0045C1A0();
	virtual void SetMayorName_0045C1A0(const cIGZString &name);    // +0x44
	virtual void vfn_0x48_0045C1A0(); virtual void vfn_0x4c_0045C1A0(); virtual void vfn_0x50_0045C1A0(); virtual void vfn_0x54_0045C1A0();
	virtual bool GetEstablished_0045C1A0();                        // +0x58
	virtual void SetEstablished_0045C1A0(bool established);        // +0x5c
};
class cIGZMessageTarget2_0045C1A0_0045C1A0 { public: virtual bool DoMessage(cIGZMessage2_0045C1A0_0045C1A0 *message); };
class cSC4City_0045C1A0_0045C1A0 : public cISC4City_0045C1A0_0045C1A0, public cIGZMessageTarget2_0045C1A0_0045C1A0
{
public:
	virtual bool DoMessage(cIGZMessage2_0045C1A0_0045C1A0 *message);
	bool WriteRegionViewThumbnail_0045C1A0(const char *path, void *image, bool force);   // 0x459B20
	char pad_0x08[0x74 - 0x08];
	cRZString cityName;       // +0x74
	char pad_0x88[0x9c - 0x88];
	cRZString mayorName;      // +0x9c
	char pad_0xb0[0x118 - 0xb0];
	uint32_t cityLanguage;    // +0x118
	uint32_t cityCountry;     // +0x11c
};
#pragma code_seg(".text$0045C1A0")
bool cSC4City_0045C1A0_0045C1A0::DoMessage(cIGZMessage2_0045C1A0_0045C1A0 *message)
{
	uint32_t type = message->GetType();
	cIGZCommandParameterSet_0045C1A0_0045C1A0 *input = (cIGZCommandParameterSet_0045C1A0_0045C1A0 *)message->GetVoid1();
	cIGZCommandParameterSet_0045C1A0_0045C1A0 *output = (cIGZCommandParameterSet_0045C1A0_0045C1A0 *)message->GetVoid2();
	switch (type)
	{
	case 0x26c63343:
	{
		const char *path = (const char *)message->GetVoid1();
		void *image = message->GetVoid3();
		bool force = message->GetData4() != 0;
		WriteRegionViewThumbnail_0045C1A0(path, image, force);
		break;
	}
	case 0x230e27ac:
	{
		cRZCmdLine_0045C1A0 commandLine_0045C1A0(((cIGZString *)message->GetVoid2())->ToChar());
		switch (message->GetData1())
		{
		case 0xea73fcc2:
			if (commandLine_0045C1A0.argc() >= 2)
				SetCityName_0045C1A0(commandLine_0045C1A0[1]);
			break;
		case 0xea73fcd8:
			if (commandLine_0045C1A0.argc() >= 2)
				SetMayorName_0045C1A0(commandLine_0045C1A0[1]);
			break;
		}
		break;
	}
	case 0x6bac4b40:
	{
		cRZString name;
		input->GetParameter(0)->GetValString(name);
		if (name.size())
			SetCityName_0045C1A0(name);
		break;
	}
	case 0xebac4b42:
	{
		cRZString name;
		input->GetParameter(0)->GetValString(name);
		if (name.size())
			SetMayorName_0045C1A0(name);
		break;
	}
	case 0xabb5eaeb:
	{
		cIGZVariant_0045C1A0_0045C1A0 *parameter = input->GetParameter_2(0);
		bool established = true;
		if (parameter && !parameter->GetValBool())
			established = false;
		if (established)
			SetEstablished_0045C1A0(true);
		else
			output->SetStatusParameterValue(2);
		break;
	}
	case 0xcbac4b3f:
		output->SetParameter(0, cRZVariant_0045C1A0_0045C1A0(cityName));
		break;
	case 0xebac4b41:
		output->SetParameter(0, cRZVariant_0045C1A0_0045C1A0(mayorName));
		break;
	case 0x8bb5eae9:
		output->SetParameter(0, cRZVariant_0045C1A0_0045C1A0(GetEstablished_0045C1A0()));
		break;
	case 0xabac4a22:
		output->SetParameter(0, cRZVariant_0045C1A0_0045C1A0(cityLanguage));
		output->SetParameter(1, cRZVariant_0045C1A0_0045C1A0(cityCountry));
		break;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

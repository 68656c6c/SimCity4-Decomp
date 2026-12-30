// flags: o1
// cRZCmdLine_00914174::ConvertStringArrayToString: joins the arguments with blanks and puts those that contain white space in quotes.
#include <vector>
#include <string.h>
#include <string>
#include "cRZString.h"

class cIGZCmdLine_00914174 : public cIGZUnknown
{
public:
	virtual int argc_00914174() const = 0;
	virtual const char *argv_00914174(int index) const = 0;
	virtual bool GetCommandLineText_00914174(cIGZString &out) const = 0;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual int FindSubString_00914174(const cIGZString &searchTerm, bool caseSensitive) const = 0;
	virtual bool IsSwitchPresent_00914174(char option, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_00914174(char option, int startIndex) const = 0;
	virtual bool IsSwitchPresent_00914174(const cIGZString &searchTerm) const = 0;
	virtual bool IsSwitchPresent_00914174(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const = 0;
	virtual int GetIndexOfSwitch_00914174(const cIGZString &searchTerm, int startIndex) const = 0;
	virtual bool InsertArgument_00914174(const cIGZString &arg, int index) = 0;
	virtual bool EraseArgument_00914174(int index) = 0;
};

class cRZCmdLine_00914174 : public cIGZCmdLine_00914174
{
public:
	cRZCmdLine_00914174(const char *cmdLine);
	cRZCmdLine_00914174(const cIGZCmdLine_00914174 &cmdLine);
	virtual ~cRZCmdLine_00914174();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual int argc_00914174() const;
	virtual const char *argv_00914174(int index) const;
	virtual bool GetCommandLineText_00914174(cIGZString &out) const;
	virtual int Find(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual int FindSubString_00914174(const cIGZString &searchTerm, bool caseSensitive) const;
	virtual bool IsSwitchPresent_00914174(char option, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch_00914174(char option, int startIndex) const;
	virtual bool IsSwitchPresent_00914174(const cIGZString &searchTerm) const;
	virtual bool IsSwitchPresent_00914174(const cIGZString &searchTerm, cIGZString &valueOut, bool unknown) const;
	virtual int GetIndexOfSwitch_00914174(const cIGZString &searchTerm, int startIndex) const;
	virtual bool InsertArgument_00914174(const cIGZString &arg, int index);
	virtual bool EraseArgument_00914174(int index);
	virtual const cRZString &operator[](int index) const;

protected:
	void ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str);

	uint32_t refCount;
	std::vector<cRZString> arguments;
	cRZString fullText;
	cRZString emptyStr;
};

// codegen-only: __forceinline. The same helper as in the integrated ConvertStringToStringArray (0x00914C70), where it is needed
// too: with plain inline /O1 calls it, and 179 rows differ there and 85 here.
__forceinline bool IsSpace_00914174(char c) { return c == '\n' || c == '\t' || c == ' '; }
#pragma code_seg(".text$00914174")
void cRZCmdLine_00914174::ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str)
{
	str.erase();
	for (uint32_t i = 0, count = array.size(); i < count; i++)
	{
		bool quoted = false;
		for (uint32_t j = 0, length = array[i].length(); j < length; j++)
		{
			if (IsSpace_00914174(array[i][j]))
			{
				quoted = true;
				break;
			}
		}
		if (quoted)
		{
			str.push_back('"');
		}
		str.append(array[i]);
		if (quoted)
		{
			str.push_back('"');
		}
		if (i + 1 < count)
		{
			str.push_back(' ');
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

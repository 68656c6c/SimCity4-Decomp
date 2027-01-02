// flags: o1
// A command handler that first checks its command name, then reads key/value option pairs.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

extern const char *gOptName1D5;   // 0x00B16E7C
extern const char *gOptName2D5;   // 0x00B16E80
extern const char *gDefName;   // 0x00B16E88
bool StrEq(const std::string &a, const std::string &b);   // 0x0043AB70

// the primary object of the command (class in f101_cmd.cpp)
struct cCmdHelper
{
	void SetDefaultName(cRZString *name, void *unused);
};

struct cCmdD5
{
	char pad_0x0[0xc];
	bool nameChecked;       // +0xC
	cRZString option1;      // +0x10
	cRZString option2;      // +0x24
	char pad_0x38[4];
	char *textBegin;        // +0x3C
	char *textEnd;          // +0x40

	// TODO(layout): this method belongs to a base class at +4 of the full object
	cCmdHelper *Base() { return reinterpret_cast<cCmdHelper *>(reinterpret_cast<char *>(this) - 4); }
	bool HandleOptions(const char *name, const char **options, int, int);
};

// Assigns the global default string to a string; the object is not used. It stands here because its visible body tells cl that &name does
// not escape in HandleOptions.
#pragma code_seg(".text$00942D50")
void cCmdHelper::SetDefaultName(cRZString *name, void *)
{
	*name = cRZString(gDefName);
}

#pragma code_seg(".text$00942D87")
bool cCmdD5::HandleOptions(const char *name, const char **options, int, int)
{
	if (!nameChecked)
	{
		cRZString expected;
		Base()->SetDefaultName(&expected, &name);
		if (!StrEq(expected, cRZString(name)))
			return false;
		nameChecked = true;
		return true;
	}
	const char **option = options;
	while (option && *option)
	{
		cRZString key(*option);
		option++;
		cRZString value(*option);
		option++;
		// codegen-only: continue after both Copy calls; with else if two stack slots are exchanged. Inferred, the jumps are the same.
		if (cRZString(gOptName1D5).IsEqual(key, true))
		{
			option1.Copy(value);
			continue;
		}
		if (cRZString(gOptName2D5).IsEqual(key, true))
		{
			option2.Copy(value);
			continue;
		}
	}
	if (textBegin != textEnd)
	{
		*textBegin = 0;
		textEnd = textBegin;
	}
	return true;
}
#pragma code_seg()

#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
// codegen-only: the string copy constructor stays out of line (0x00408A20) in this whole unit: its only callers
// are 0x0059DB00-0x005A1920; written as in the integrated sibling 0x005A0D40 (not byte-verified here)
namespace std
{
	template <> inline __declspec(noinline)
	basic_string<char, char_traits<char>, allocator<char> >::basic_string(const basic_string<char, char_traits<char>, allocator<char> > &source)
		: _String_base<char, allocator<char> >(source.get_allocator())
	{
		_M_range_initialize(source._M_start, source._M_finish);
	}
}
#include "cRZString.h"

#include <vector>
#include "cRZAutoRefCount.h"

class cIGZExceptionBase
{
public:
	cIGZExceptionBase(const cIGZExceptionBase &other);   // 0x00596740
	virtual const char *What() const;                    // 0x00517F70
};
namespace nSCRes
{
class cParseError : public cIGZExceptionBase             // vtable 0x00AA0328
{
public:
	cParseError(const char *format, ...);                // 0x0067A250
	cParseError(const cParseError &other);               // 0x0059BD70
	~cParseError();                                      // 0x005998C0
	int code;                                            // +0x04
	cRZString message;                                   // +0x08
};
}
using nSCRes::cParseError;

typedef std::vector<cRZString> ArgumentList;   // not const, as in the integrated sibling 0x005A0D40

struct cScriptBase1 { virtual void vfn_0x00(); };
struct cScriptBase2 { virtual void vfn_0x00(); };

struct cShakeDescription                                 // 0x28 bytes; member names not known
{
	float value_0x00;
	float value_0x04;
	std::vector<float> values_0x08;
	std::vector<float> values_0x14;
	float value_0x20;
	float value_0x24;

	cShakeDescription &operator=(const cShakeDescription &other);   // 0x00588080
};

class cEffectLibrary
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
	virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
	virtual void vfn_0x30(); virtual void vfn_0x34();
	virtual bool GetShake(const char *name, cShakeDescription &shake);   // +0x38
};

// The effect script loader (as in 0x0059E600): the shake being defined is kept here between commands.
class cEffectScriptLoader : public virtual cScriptBase1, public virtual cScriptBase2
{
public:
	virtual void vfn_loader_0x00();
	char pad_0x08[0x90 - 0x08];
	cEffectLibrary *library;                            // +0x90
	char pad_0x94[0x3c4 - 0x94];
	cRZString shakeName;                                // +0x3c4
	cShakeDescription shake;                            // +0x3d8
};

class cShakeCommand
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void BeginBlock(cScriptBase2 *commands);    // +0x0c
	void Execute(ArgumentList &args, cEffectScriptLoader *loader);
};

#pragma code_seg(".text$0059DFE0")
void cShakeCommand::Execute(ArgumentList &args, cEffectScriptLoader *loader)
{
	if (args.size() <= 1)
		throw cParseError("No name specified!");
	// char * iterators (the range constructor then calls 0x00408420, not the const char * copy 0x00407FA0); one
	// reference: the base conversion is tested once for both ends
	std::string &argument = args[1];
	std::string name(argument.begin(), argument.end());
	loader->shakeName = name;
	loader->shake = cShakeDescription();
	loader->shake.value_0x00 = 5.0f;
	loader->shake.value_0x04 = 1.0f;
	loader->shake.value_0x20 = 1.0f;
	loader->shake.value_0x24 = 0.0f;
	loader->shake.values_0x08.push_back(1.0f);
	loader->shake.values_0x14.push_back(60.0f);
	if (args.size() > 2 && !(args[2] == ":"))
		throw cParseError("Expecting ':'");
	if (args.size() > 3)
	{
		if (loader->library && !loader->library->GetShake(args[3].c_str(), loader->shake))
			throw cParseError("Unknown shake definition: %s", args[3].c_str());
	}
	BeginBlock(loader);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

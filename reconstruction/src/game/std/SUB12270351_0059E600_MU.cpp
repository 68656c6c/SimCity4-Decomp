//@@block 0059E600
// The root interface has no vtable stores in this object (see gzcom.h).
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

// Effect sequence built by the "sequence" script command (0x1c bytes).
class cEffectSequence_0059E600
{
public:
	cEffectSequence_0059E600();   // 0x005BDF10
	static void *operator new(size_t size);   // 0x005E55E0
	virtual void vfn_0x00_0059E600();
	virtual void vfn_0x04_0059E600();
	virtual void vfn_0x08_0059E600();
	virtual void vfn_0x0c_0059E600();
	virtual void AddRef();
	virtual void Release();

	enum { kLoop = 1, kNoOverlap = 2, kHardStart = 4 };

	char pad_0x04[0x14];
	uint32_t flags;   // +0x18
};

struct cScriptBase1_0059E600 { virtual void vfn_0x00_0059E600(); };
struct cScriptBase2_0059E600 { virtual void vfn_0x00_0059E600(); };

// The effect script loader: the sequence being defined is kept here between commands.
class cEffectScriptLoader_0059E600 : public virtual cScriptBase1_0059E600, public virtual cScriptBase2_0059E600
{
public:
	virtual void vfn_loader_0x00_0059E600();
	char pad_0x08[0x474];
	cRZString name;                              // +0x47c
	cRZAutoRefCount<cEffectSequence_0059E600> sequence;   // +0x490
};

typedef std::vector<cRZString> ArgumentList_0059E600;   // not const, as in the integrated sibling 0x005A0D40

extern std::vector<int> gArgumentIndices_0059E600;   // 0x00B22D2C
void FindNonSwitchIndices_0059E600(std::vector<int> *indices, ArgumentList_0059E600 &args, int count);   // 0x0067A660
bool HasSwitch_0059E600(std::vector<int> *indices, ArgumentList_0059E600 &args, const char *name, int parameters);   // 0x0067A7D0

class cSequenceCommand_0059E600
{
public:
	virtual void vfn_0x00_0059E600();
	virtual void vfn_0x04_0059E600();
	virtual void vfn_0x08_0059E600();
	virtual void BeginBlock_0059E600(cScriptBase2_0059E600 *commands);
	virtual void vfn_0x10_0059E600();
	virtual void Execute(ArgumentList_0059E600 &args, cEffectScriptLoader_0059E600 *loader);
};

#pragma code_seg(".text$0059E600")
void cSequenceCommand_0059E600::Execute(ArgumentList_0059E600 &args, cEffectScriptLoader_0059E600 *loader)
{
	FindNonSwitchIndices_0059E600(&gArgumentIndices_0059E600, args, 1);
	// char * iterators (the range constructor then calls 0x00408420, not the const char * copy 0x00407FA0); one reference: the index is evaluated and the base conversion tested once for both ends
	std::string &argument = args[gArgumentIndices_0059E600[0]];
	std::string name(argument.begin(), argument.end());
	loader->name = name;
	loader->sequence = new cEffectSequence_0059E600;
	if (HasSwitch_0059E600(&gArgumentIndices_0059E600, args, "loop", 0))
		loader->sequence->flags |= cEffectSequence_0059E600::kLoop;
	if (HasSwitch_0059E600(&gArgumentIndices_0059E600, args, "noOverlap", 0))
		loader->sequence->flags |= cEffectSequence_0059E600::kNoOverlap;
	if (HasSwitch_0059E600(&gArgumentIndices_0059E600, args, "hardStart", 0))
		loader->sequence->flags |= cEffectSequence_0059E600::kHardStart;
	BeginBlock_0059E600(loader);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

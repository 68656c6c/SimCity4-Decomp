#include "cRZString.h"
#include <vector>

namespace std { template <> void basic_string<char, char_traits<char>, allocator<char> >::clear(); }   // 0x0043AF10

typedef std::vector<cRZString> ArgumentList_007E4800;

void FindNonSwitchIndices_007E4800(std::vector<int> *indices, ArgumentList_007E4800 &args, int count);   // 0x0067A660
uint32_t ParseID_007E4800(const cRZString &text);                                               // 0x0067BC70

struct cScriptBase1_007E4800 { virtual void vfn_0x00_007E4800(); };
struct cScriptBase2_007E4800 { virtual void vfn_0x00_007E4800(); };

// The script loader the command works on (two virtual bases, as the effect script loader of 0x0059E600);
// member names are inferred.
class cScriptLoader_007E4800 : public virtual cScriptBase1_007E4800, public virtual cScriptBase2_007E4800
{
public:
	virtual void vfn_loader_0x00_007E4800();
	char pad_0x08[0xB8];
	uint32_t wantedID;       // +0xC0
	int pad_0xc4;
	bool skipping;           // +0xC8
	cRZString name;          // +0xCC
};

class cScriptCommand_007E4800
{
public:
	virtual void vfn_0x00_007E4800();
	virtual void vfn_0x04_007E4800();
	virtual void vfn_0x08_007E4800();
	virtual void Begin_007E4800(cScriptBase2_007E4800 *loader);                       // +0x0C
	virtual void vfn_0x10_007E4800();
	virtual void Parse(ArgumentList_007E4800 &args, cScriptLoader_007E4800 *loader);   // +0x14
};

// arguments: a name, then ids; the name is kept when one of the ids is the wanted one
#pragma code_seg(".text$007E4800")
void cScriptCommand_007E4800::Parse(ArgumentList_007E4800 &args, cScriptLoader_007E4800 *loader)
{
	Begin_007E4800(loader);
	std::vector<int> indices;
	FindNonSwitchIndices_007E4800(&indices, args, 2);
	if (loader->skipping)
		return;
	loader->name.clear();
	for (uint32_t i = 1; i < indices.size(); ++i)
	{
		if (ParseID_007E4800(args[indices[i]]) == loader->wantedID)
			loader->name = args[indices[0]];
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6

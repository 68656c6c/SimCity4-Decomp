#include <set>

extern bool DAT_00b21624;
extern int DAT_00b21628;
extern std::set<unsigned long> DAT_00b2162c;

#pragma code_seg(".text$0046FA20")
bool G106_StaticShutdown_0046FA20()
{
	if (DAT_00b21624) {
		DAT_00b21624 = false;
		DAT_00b21628 = 0;
		DAT_00b2162c.clear();
	}
	return true;
}
#pragma code_seg()

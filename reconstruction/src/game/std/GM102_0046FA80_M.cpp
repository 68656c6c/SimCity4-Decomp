#include <set>

extern std::set<unsigned long> DAT_00b2162c;

struct G102U_0046FA80 { bool IsFeatureEnabled(unsigned long id); };

#pragma code_seg(".text$0046FA80")
bool G102U_0046FA80::IsFeatureEnabled(unsigned long id)
{
	return DAT_00b2162c.find(id) != DAT_00b2162c.end();
}
#pragma code_seg()

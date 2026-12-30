// @place 00693D30 ?_M_erase@?$_Rb_tree@HU?$pair@$$CBHUtValue_00693D30@@@_STL@@U?$_Select1st@U?$pair@$$CBHUtValue_00693D30@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUtValue_00693D30@@@_STL@@@2@@_STL@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBHUtValue_00693D30@@@_STL@@@2@@Z
// STLport's _Rb_tree<>::_M_erase(), instantiated from the library headers.
#include <string>
#include "cRZString.h"
#include <map>
#include <set>

struct tValue_00693D30
{
	int field_0x00, field_0x04;
	cRZString name;
	int field_0x1c[4];
	std::set<unsigned long> ids;
};

typedef std::pair<const int, tValue_00693D30> tPair_00693D30;
typedef std::_Rb_tree<int, tPair_00693D30, std::_Select1st<tPair_00693D30>, std::less<int>, std::allocator<tPair_00693D30> > tTree_00693D30;

template void tTree_00693D30::_M_erase(std::_Rb_tree_node<tPair_00693D30> *);
// submitted: 68656c6c; model claude-opus-5-6

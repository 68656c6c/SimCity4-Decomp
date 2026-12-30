// @place 00589710 ??$_M_range_insert@PAUtElement_00589710@@@?$vector@UtElement_00589710@@V?$allocator@UtElement_00589710@@@_STL@@@_STL@@QAEXPAUtElement_00589710@@00ABUforward_iterator_tag@1@@Z
// STLport's vector<T>::_M_range_insert(), instantiated from the library headers. The members of the element come from its destructor in 0x00587EE0.
#include <vector>

struct tElement_00589710   // 0x28 bytes
{
	tElement_00589710(const tElement_00589710 &other);
	tElement_00589710 &operator=(const tElement_00589710 &other);

	int unknown[2];
	std::vector<int> field_0x08, field_0x14;
	int field_0x20[2];
};

#pragma code_seg(".text$00589710")
template void std::vector<tElement_00589710>::_M_range_insert<tElement_00589710 *>(tElement_00589710 *, tElement_00589710 *, tElement_00589710 *, const std::forward_iterator_tag &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

// @place 00589520 ??$_M_range_insert@PAUtElement_00589520@@@?$vector@UtElement_00589520@@V?$allocator@UtElement_00589520@@@_STL@@@_STL@@QAEXPAUtElement_00589520@@00ABUforward_iterator_tag@1@@Z
// STLport's vector<T>::_M_range_insert(), instantiated from the library headers. The members of the element come from its destructor in 0x00588760.
#include <vector>

struct tElement_00589520   // 0x64 bytes
{
	tElement_00589520(const tElement_00589520 &other);
	tElement_00589520 &operator=(const tElement_00589520 &other);

	int unknown[4];
	std::vector<int> field_0x10, field_0x1c, field_0x28, field_0x34, field_0x40;
	int field_0x4c[6];
};

#pragma code_seg(".text$00589520")
template void std::vector<tElement_00589520>::_M_range_insert<tElement_00589520 *>(tElement_00589520 *, tElement_00589520 *, tElement_00589520 *, const std::forward_iterator_tag &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

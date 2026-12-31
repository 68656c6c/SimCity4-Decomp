// @place 00589900 ??$_M_range_insert@PAUtElement_00589900@@@?$vector@UtElement_00589900@@V?$allocator@UtElement_00589900@@@_STL@@@_STL@@QAEXPAUtElement_00589900@@00ABUforward_iterator_tag@1@@Z
// STLport's vector<T>::_M_range_insert(), instantiated from the library headers. The members of the element come from its destructor in 0x005887D0.
#include <vector>

struct tElement_00589900   // 0x1c bytes
{
	tElement_00589900(const tElement_00589900 &other);
	tElement_00589900 &operator=(const tElement_00589900 &other);

	std::vector<int> field_0x00, field_0x0c;
	int field_0x18;
};

#pragma code_seg(".text$00589900")
template void std::vector<tElement_00589900>::_M_range_insert<tElement_00589900 *>(tElement_00589900 *, tElement_00589900 *, tElement_00589900 *, const std::forward_iterator_tag &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

// @place 0058BC70 ??$_M_range_insert@PAUtElement_0058BC70@@@?$vector@UtElement_0058BC70@@V?$allocator@UtElement_0058BC70@@@_STL@@@_STL@@QAEXPAUtElement_0058BC70@@00ABUforward_iterator_tag@1@@Z
// STLport's vector<T>::_M_range_insert(), instantiated from the library headers. The members of the element are not known.
#include <vector>

struct tElement_0058BC70   // 0x14 bytes
{
	tElement_0058BC70(const tElement_0058BC70 &other);
	tElement_0058BC70 &operator=(const tElement_0058BC70 &other);

	int data[5];
	~tElement_0058BC70();
};

#pragma code_seg(".text$0058BC70")
template void std::vector<tElement_0058BC70>::_M_range_insert<tElement_0058BC70 *>(tElement_0058BC70 *, tElement_0058BC70 *, tElement_0058BC70 *, const std::forward_iterator_tag &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

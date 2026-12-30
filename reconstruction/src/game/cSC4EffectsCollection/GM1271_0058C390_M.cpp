// @place 0058C390 ??$_M_range_insert@PAUtElement_0058C390@@@?$vector@UtElement_0058C390@@V?$allocator@UtElement_0058C390@@@_STL@@@_STL@@QAEXPAUtElement_0058C390@@00ABUforward_iterator_tag@1@@Z
// STLport's vector<T>::_M_range_insert(), instantiated from the library headers. The members of the element come from its destructor in 0x0058BE50.
#include <vector>

struct tFirst_0058C390   // 0x6c bytes
{
	std::vector<int> field_0x00;
	int field_0x0c[24];
};

struct tSecond_0058C390   // 0x18 bytes
{
	int field_0x00;
	std::vector<int> field_0x04;
	int field_0x10[2];
};

struct tElement_0058C390   // 0x38 bytes
{
	tElement_0058C390(const tElement_0058C390 &other);
	tElement_0058C390 &operator=(const tElement_0058C390 &other);

	int unknown[2];
	std::vector<tFirst_0058C390> field_0x08;
	std::vector<tSecond_0058C390> field_0x14;
	int field_0x20[3];
	std::vector<int> field_0x2c;
};

#pragma code_seg(".text$0058C390")
template void std::vector<tElement_0058C390>::_M_range_insert<tElement_0058C390 *>(tElement_0058C390 *, tElement_0058C390 *, tElement_0058C390 *, const std::forward_iterator_tag &);
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

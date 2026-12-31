#include <vector>
#include "cRZString.h"

struct Entry_007E52A0   // 0x18 bytes
{
	uint32_t id;
	cRZString name;

	__forceinline Entry_007E52A0(const Entry_007E52A0 &other) : id(other.id), name(other.name) {}
};
namespace _STL { template <> void _Construct<Entry_007E52A0, Entry_007E52A0>(Entry_007E52A0 *p, const Entry_007E52A0 &value); }   // 0x007CF670

// vector<Entry>::_M_insert_overflow as in the game's later STLport: one element is constructed in place (as in the integrated 0x007E4C40)
struct EntryVector_007E52A0 : std::vector<Entry_007E52A0>
{
	void InsertOverflow(Entry_007E52A0 *position, const Entry_007E52A0 &x, const std::__false_type &, size_t fillLength, bool atEnd);
};
#pragma code_seg(".text$007E52A0")
void EntryVector_007E52A0::InsertOverflow(Entry_007E52A0 *position, const Entry_007E52A0 &x, const std::__false_type &, size_t fillLength, bool atEnd)
{
	const size_type oldSize = size();
	const size_type length = oldSize + (std::max)(oldSize, fillLength);
	pointer newStart = this->_M_end_of_storage.allocate(length);
	pointer newFinish = newStart;
	newFinish = std::__uninitialized_copy(this->_M_start, position, newStart, std::__false_type());
	if (fillLength == 1)
	{
		new (newFinish) Entry_007E52A0(x);
		++newFinish;
	}
	else
		newFinish = std::__uninitialized_fill_n(newFinish, fillLength, x, std::__false_type());
	if (!atEnd)
		newFinish = std::__uninitialized_copy(position, this->_M_finish, newFinish, std::__false_type());
	_M_clear();
	_M_set(newStart, newFinish, newStart + length);
}
#pragma code_seg()

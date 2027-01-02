#include <algorithm>
#include <new>
#include "cSTEOverlayManager.h"

// std::vector<cOverlay>::_M_insert_overflow(), in a class of our own: cl treats a specialisation of the member as inline and leaves it out.
struct cOverlayVector : public std::vector<cSTEOverlayManager::cOverlay>
{
	void InsertOverflow(cSTEOverlayManager::cOverlay *position, const cSTEOverlayManager::cOverlay &value, const std::__false_type &, unsigned int count, bool atEnd);
};

#pragma code_seg(".text$0073A070")
// The vector moves to new memory, for at least twice as many overlays.
void cOverlayVector::InsertOverflow(cSTEOverlayManager::cOverlay *position, const cSTEOverlayManager::cOverlay &value, const std::__false_type &, unsigned int count, bool atEnd)
{
	const unsigned int oldSize = size();
	const unsigned int newCapacity = oldSize + std::max(oldSize, count);
	cSTEOverlayManager::cOverlay *newStart = _M_end_of_storage.allocate(newCapacity);
	cSTEOverlayManager::cOverlay *newFinish = std::__uninitialized_copy(_M_start, position, newStart, std::__false_type());
	if (count == 1)
	{
		new (newFinish) cSTEOverlayManager::cOverlay(value);
		++newFinish;
	}
	else
		newFinish = std::__uninitialized_fill_n(newFinish, count, value, std::__false_type());
	if (!atEnd)
		newFinish = std::__uninitialized_copy(position, _M_finish, newFinish, std::__false_type());
	std::__destroy_aux(_M_start, _M_finish, std::__false_type());
	_M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
	_M_start = newStart;
	_M_finish = newFinish;
	_M_end_of_storage._M_data = newStart + newCapacity;
}
#pragma code_seg()

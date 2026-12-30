#include <vector>
#include <algorithm>

struct tElement_0058C390   // 0x38 bytes
{
	tElement_0058C390(const tElement_0058C390 &other);
	tElement_0058C390 &operator=(const tElement_0058C390 &other);
	~tElement_0058C390();

	int data[14];
};

struct tNotPOD_0058C390 { tNotPOD_0058C390() {} };
void DestroyRange_0058C390(tElement_0058C390 *first, tElement_0058C390 *last, const tNotPOD_0058C390 &);

// STLport's std::vector<T>::_M_range_insert(), forward iterator overload
class cVector_0058C390 : public std::vector<tElement_0058C390>
{
public:
	void InsertRange(tElement_0058C390 *position, const tElement_0058C390 *first, const tElement_0058C390 *last, const std::forward_iterator_tag &);

private:
	__forceinline void ClearStorage()
	{
		DestroyRange_0058C390(_M_start, _M_finish, tNotPOD_0058C390());
		_M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
	}
};

#pragma code_seg(".text$0058C390")
void cVector_0058C390::InsertRange(tElement_0058C390 *position, const tElement_0058C390 *first, const tElement_0058C390 *last, const std::forward_iterator_tag &)
{
	if (first != last)
	{
		size_type count = std::distance(first, last);
		if (size_type(_M_end_of_storage._M_data - _M_finish) >= count)
		{
			const size_type elementsAfter = _M_finish - position;
			pointer oldFinish = _M_finish;
			if (elementsAfter > count)
			{
				std::__uninitialized_copy(_M_finish - count, _M_finish, _M_finish, _IsPODType());
				_M_finish += count;
				std::__copy_backward_ptrs(position, oldFinish - count, oldFinish, _TrivialAss());
				std::copy(first, last, position);
			}
			else
			{
				const tElement_0058C390 *middle = first;
				std::advance(middle, elementsAfter);
				std::__uninitialized_copy(middle, last, _M_finish, _IsPODType());
				_M_finish += count - elementsAfter;
				std::__uninitialized_copy(position, oldFinish, _M_finish, _IsPODType());
				_M_finish += elementsAfter;
				std::copy(first, middle, position);
			}
		}
		else
		{
			const size_type oldSize = size();
			const size_type newCapacity = oldSize + (std::max)(oldSize, count);
			pointer newStart = _M_end_of_storage.allocate(newCapacity);
			pointer newFinish = newStart;
			newFinish = std::__uninitialized_copy(_M_start, position, newStart, _IsPODType());
			newFinish = std::__uninitialized_copy(first, last, newFinish, _IsPODType());
			newFinish = std::__uninitialized_copy(position, _M_finish, newFinish, _IsPODType());
			ClearStorage();
			_M_set(newStart, newFinish, newStart + newCapacity);
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4EffectsCollection/GM1271_0058C390_M.cpp
// replaces-volatile: STLport's own range insert body on a std::vector instead of volatile member access

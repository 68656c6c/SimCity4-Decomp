#include <vector>
#include <algorithm>

struct tElement_00589900   // 0x1c bytes
{
	tElement_00589900(const tElement_00589900 &other);
	tElement_00589900 &operator=(const tElement_00589900 &other);
	~tElement_00589900();

	int data[7];
};

struct tNotPOD_00589900 { tNotPOD_00589900() {} };
void DestroyRange_00589900(tElement_00589900 *first, tElement_00589900 *last, const tNotPOD_00589900 &);

// STLport's std::vector<T>::_M_range_insert(), forward iterator overload
class cVector_00589900 : public std::vector<tElement_00589900>
{
public:
	void InsertRange(tElement_00589900 *position, const tElement_00589900 *first, const tElement_00589900 *last, const std::forward_iterator_tag &);

private:
	__forceinline void ClearStorage()
	{
		DestroyRange_00589900(_M_start, _M_finish, tNotPOD_00589900());
		_M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
	}
};

#pragma code_seg(".text$00589900")
void cVector_00589900::InsertRange(tElement_00589900 *position, const tElement_00589900 *first, const tElement_00589900 *last, const std::forward_iterator_tag &)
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
				const tElement_00589900 *middle = first;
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
// replaces: src/game/_unsorted/GM1270_00589900_M.cpp
// replaces-volatile: STLport's own range insert body on a std::vector instead of volatile member access

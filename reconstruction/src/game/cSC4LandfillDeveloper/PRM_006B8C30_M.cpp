#include <list>

typedef std::list<int>::iterator tIntListIterator;

#pragma code_seg(".text$006B8C30")
// std::remove_copy over a list: copies every element that differs from value.
tIntListIterator RemoveCopy_006B8C30(tIntListIterator first, tIntListIterator last, tIntListIterator result, const int &value)
{
	for (; first != last; ++first)
	{
		if (!(*first == value))
		{
			*result = *first;
			++result;
		}
	}
	return result;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6

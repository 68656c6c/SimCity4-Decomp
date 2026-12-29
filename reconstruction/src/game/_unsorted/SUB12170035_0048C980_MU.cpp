// vector<tFloat>::reserve, with the element copy loop of STLport's __copy: the body of the copy stands in this file,
// so cl knows that it does not use its last two arguments.
#include <vector>
void *__cdecl AllocateMemory_0082CF40(unsigned size);      // 0x0090CF54
void __cdecl FreeMemory_0082CF40(void *memory);            // 0x0090CF63
struct tFloat_0082CF40
{
	float value;
	tFloat_0082CF40 &operator=(const tFloat_0082CF40 &other) { value = other.value; return *this; }
};
#pragma code_seg(".text$0048C980")
tFloat_0082CF40 *__cdecl CopyFloats_0082CF40(tFloat_0082CF40 *first, tFloat_0082CF40 *last, tFloat_0082CF40 *result, const std::random_access_iterator_tag &, int *)
{
	for (int n = last - first; n > 0; --n)
	{
		*result = *first;
		++first;
		++result;
	}
	return result;
}
#pragma code_seg()
class cFloatVector_0082CF40
{
public:
	void reserve(unsigned count);
private:
	static tFloat_0082CF40 *Allocate(unsigned count) { return count ? (tFloat_0082CF40 *)AllocateMemory_0082CF40(count * sizeof(tFloat_0082CF40)) : 0; }
	static tFloat_0082CF40 *AllocateAndCopy(unsigned count, tFloat_0082CF40 *first, tFloat_0082CF40 *last)
	{
		tFloat_0082CF40 *result = Allocate(count);
		CopyFloats_0082CF40(first, last, result, std::random_access_iterator_tag(), (int *)0);
		return result;
	}
	tFloat_0082CF40 *start, *finish, *endOfStorage;
};
#pragma code_seg(".text$0082CF40")
void cFloatVector_0082CF40::reserve(unsigned count)
{
	if ((unsigned)(endOfStorage - start) < count)
	{
		const unsigned oldSize = finish - start;
		tFloat_0082CF40 *memory;
		if (start)
		{
			memory = AllocateAndCopy(count, start, finish);
			if (start)
				FreeMemory_0082CF40(start);
		}
		else
			memory = Allocate(count);
		start = memory;
		finish = memory + oldSize;
		endOfStorage = memory + count;
	}
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5

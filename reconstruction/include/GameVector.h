#ifndef SC4_GAMEVECTOR_H
#define SC4_GAMEVECTOR_H

// Two functions of std::vector as the game code has them, for the calls that show them. Type and function names are ours; the type adds
// nothing to the vector.
#include <vector>

template <class T> struct tGameVector : std::vector<T>
{
	// The game code's own copy of the copy constructor; the library code has another one, to which std::vector's name is bound.
	tGameVector(const std::vector<T> &values);

	// The program's STLport takes the new value by reference (as 4.5.3 does), the installed one by value.
	void resize(size_t count, const T &value);
};

template <class T> inline void ResizeVector(std::vector<T> &values, size_t count, const T &value)
{
	static_cast<tGameVector<T> &>(values).resize(count, value);
}

// The same call with the body of resize in sight. 0x005DB9B0 and 0x005DBAE0 need it: cl then sees that resize leaves the value alone, and does
// not free the empty vector that they pass. tGameVector only declares the function, so its callers have no copy of it.
template <class T> struct tGameVectorWithBody : std::vector<T>
{
	void resize(size_t count, const T &value)
	{
		if (count < size())
			erase(begin() + count, end());
		else
			insert(end(), count - size(), value);
	}
};

template <class T> inline void ResizeVectorWithBody(std::vector<T> &values, size_t count, const T &value)
{
	static_cast<tGameVectorWithBody<T> &>(values).resize(count, value);
}

#endif

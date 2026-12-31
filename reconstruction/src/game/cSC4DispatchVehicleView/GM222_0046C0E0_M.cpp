#include <set>

typedef std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long> > tTree;
// The program passes x to the first _M_insert, as STLport 4.5.3 does; the installed 4.6.0 passes y.
#pragma code_seg(".text$0046C0E0")
template <> std::pair<tTree::iterator, bool> tTree::insert_unique(const long &value)
{
	_Link_type y = _M_header._M_data;
	_Link_type x = _M_root();
	bool less = true;
	while (x != 0)
	{
		y = x;
		less = _M_key_compare(std::_Identity<long>()(value), _S_key(x));
		x = less ? _S_left(x) : _S_right(x);
	}
	iterator at(y);
	if (less)
	{
		if (at == begin())
			return std::pair<iterator, bool>(_M_insert(x, y, value), true);
		--at;
	}
	if (_M_key_compare(_S_key(at._M_node), std::_Identity<long>()(value)))
		return std::pair<iterator, bool>(_M_insert(x, y, value), true);
	return std::pair<iterator, bool>(at, false);
}
#pragma code_seg()

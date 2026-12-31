#include <set>

typedef std::_Rb_tree<unsigned short, unsigned short, std::_Identity<unsigned short>, std::less<unsigned short>, std::allocator<unsigned short> > tTree;
// The program passes x to the first _M_insert, as STLport 4.5.3 does; the installed 4.6.0 passes y.
#pragma code_seg(".text$007109B0")
template <> std::pair<tTree::iterator, bool> tTree::insert_unique(const unsigned short &value)
{
	_Link_type y = _M_header._M_data;
	_Link_type x = _M_root();
	bool less = true;
	while (x != 0)
	{
		y = x;
		less = _M_key_compare(std::_Identity<unsigned short>()(value), _S_key(x));
		x = less ? _S_left(x) : _S_right(x);
	}
	iterator at(y);
	if (less)
	{
		if (at == begin())
			return std::pair<iterator, bool>(_M_insert(x, y, value), true);
		--at;
	}
	if (_M_key_compare(_S_key(at._M_node), std::_Identity<unsigned short>()(value)))
		return std::pair<iterator, bool>(_M_insert(x, y, value), true);
	return std::pair<iterator, bool>(at, false);
}
#pragma code_seg()

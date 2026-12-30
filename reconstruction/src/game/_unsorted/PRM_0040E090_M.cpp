// @place 0040E090 ?_M_insert@?$_Rb_tree@UtKey_0040E090@@U?$pair@$$CBUtKey_0040E090@@H@_STL@@U?$_Select1st@U?$pair@$$CBUtKey_0040E090@@H@_STL@@@3@UtKeyLess_0040E090@@V?$allocator@U?$pair@$$CBUtKey_0040E090@@H@_STL@@@3@@_STL@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBUtKey_0040E090@@H@_STL@@U?$_Nonconst_traits@U?$pair@$$CBUtKey_0040E090@@H@_STL@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBUtKey_0040E090@@H@2@0@Z
// STLport's _Rb_tree<>::_M_insert(), instantiated from the library headers.
#include <map>

class cIUnknown_0040E090
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
};

struct tKey_0040E090
{
	tKey_0040E090(const tKey_0040E090 &other) : object(other.object) { if (object) object->AddRef(); }
	~tKey_0040E090() { if (object) object->Release(); }

	cIUnknown_0040E090 *object;
};

struct tKeyLess_0040E090
{
	bool operator()(const tKey_0040E090 &a, const tKey_0040E090 &b) const;
};

typedef std::pair<const tKey_0040E090, int> tPair_0040E090;
typedef std::_Rb_tree<tKey_0040E090, tPair_0040E090, std::_Select1st<tPair_0040E090>, tKeyLess_0040E090, std::allocator<tPair_0040E090> > tTree_0040E090;

template tTree_0040E090::iterator tTree_0040E090::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, const tPair_0040E090 &, std::_Rb_tree_node_base *);
// submitted: 68656c6c; model claude-opus-5-6

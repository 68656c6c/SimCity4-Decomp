#include <new>

class cIUnknown_0040E090
{
public:
	virtual void vfn_0x00();
	virtual void AddRef();
	virtual void Release();
};

struct tKeyPtr_0040E090
{
	tKeyPtr_0040E090(const tKeyPtr_0040E090 &other) : object(other.object) { if (object) object->AddRef(); }
	cIUnknown_0040E090 *object;
};

struct tValue_0040E090
{
	tKeyPtr_0040E090 key;
	int value;
};

struct tNode_0040E090   // 0x18 bytes
{
	char color;
	tNode_0040E090 *parent;
	tNode_0040E090 *left;
	tNode_0040E090 *right;
	tValue_0040E090 value;
};

struct tIterator_0040E090
{
	tIterator_0040E090(tNode_0040E090 *n) : node(n) {}
	tNode_0040E090 *node;
};

struct tKeyLess_0040E090
{
	bool operator()(const tKeyPtr_0040E090 &a, const tKeyPtr_0040E090 &b);
};

void *AllocateNode_0040E090(unsigned size);
void Rebalance_0040E090(tNode_0040E090 *node, tNode_0040E090 *&root);

// STLport's _Rb_tree<>::_M_insert()
class cTree_0040E090
{
public:
	tIterator_0040E090 Insert(tNode_0040E090 *x, tNode_0040E090 *y, const tValue_0040E090 &value, tNode_0040E090 *w);

private:
	tNode_0040E090 *CreateNode(const tValue_0040E090 &value)
	{
		tNode_0040E090 *node = (tNode_0040E090 *)AllocateNode_0040E090(sizeof(tNode_0040E090));
		new (&node->value) tValue_0040E090(value);
		return node;
	}

	tNode_0040E090 *header;
	int nodeCount;
	tKeyLess_0040E090 less;
};

#pragma code_seg(".text$0040E090")
tIterator_0040E090 cTree_0040E090::Insert(tNode_0040E090 *x, tNode_0040E090 *y, const tValue_0040E090 &value, tNode_0040E090 *w)
{
	tNode_0040E090 *node;
	if (y == header || (w == 0 && (x != 0 || less(value.key, y->value.key))))
	{
		node = CreateNode(value);
		y->left = node;
		if (y == header)
		{
			header->parent = node;
			header->right = node;
		}
		else if (y == header->left)
			header->left = node;
	}
	else
	{
		node = CreateNode(value);
		y->right = node;
		if (y == header->right)
			header->right = node;
	}
	node->left = 0;
	node->right = 0;
	node->parent = y;
	Rebalance_0040E090(node, header->parent);
	++nodeCount;
	return tIterator_0040E090(node);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0040E090_M.cpp
// replaces-volatile: ref-counted key type and iterator returned by value

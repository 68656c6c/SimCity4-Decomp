#include <list>
#include "cRZRect.h"
struct IObj
{
    virtual bool QueryInterface(unsigned iid, void **out);
    virtual unsigned AddRef();
    virtual unsigned Release();
};
struct RenderItem
{
    int id;
    int kind;
    cRZRect r;
    IObj *obj;
};
struct RenderItemList : std::list<RenderItem>
{
    iterator Erase(iterator it);   // 0x49EAA0
};
extern char DAT_00b0dc18;
extern unsigned DAT_00b0dc14;
extern float DAT_00b0dc10;
class R3D
{
public:
    char pad_0x0[0x158];
    int f158;
    int nextId;
    char pad_0x160[0x1d4 - 0x160];
    RenderItemList items;
    int count;
    int pad_0x1dc;
    int used;
    int maxArea;
    char pad_0x1e8[0x1f8 - 0x1e8];
    int f1f8;
    void Flush(int how);   // 0x7C7310
    void FUN_007c8f30(int kind, cRZRect *r, IObj *obj, int d);
};
// The body has to be visible: cl then sees that the call changes only the rectangle, and keeps
// this, area and the end of the list over it as the binary does. This is the integrated function
// at 0x005DC980 on this file's classes.
#pragma code_seg(".text$005DC980")
bool cRZRect::Unite(const cRZRect *a, const cRZRect *b)
{
	left = a->left < b->left ? a->left : b->left;
	top = a->top < b->top ? a->top : b->top;
	right = a->right > b->right ? a->right : b->right;
	bottom = a->bottom > b->bottom ? a->bottom : b->bottom;
	return left != right && top != bottom;
}
#pragma code_seg()
#pragma code_seg(".text$007C8F30")
void R3D::FUN_007c8f30(int kind, cRZRect *r, IObj *obj, int d)
{
	if (kind)
		obj = 0;
	int area = r->Height() * r->Width();
	int areaLimit = area;	// second copy: the binary stores it in its own slot for std::min and keeps area in a register
	int bestValue = -maxArea;
	int delta = 0;
	RenderItemList::iterator best;
	cRZRect u;
	if (items.empty())
		f1f8 = f158 - d;
	else if (DAT_00b0dc18)
	{
		f1f8 -= d;
		for (RenderItemList::iterator it = items.begin(); it != items.end(); ++it)
		{
			u.Unite(r, &it->r);
			int itemArea = it->r.Height() * it->r.Width();
			int unionArea = u.Height() * u.Width();
			int value = itemArea - unionArea + area;
			if (!kind || it->kind == 0)
				value -= std::min(itemArea, areaLimit);
			if (value > bestValue)
			{
				best = it;
				bestValue = value;
				delta = unionArea - itemArea;
			}
		}
	}

	if (DAT_00b0dc18 && !items.empty() && ((unsigned)count >= DAT_00b0dc14 || (float)bestValue >= DAT_00b0dc10))
	{
		used += delta;
		if (used >= maxArea)
		{
			Flush(4);
			return;
		}
		u.Unite(r, &best->r);
		if (best->obj)
		{
			best->obj->Release();
			best->obj = 0;
		}
		if (delta > 0 && count > 1)
		{
			items.Erase(best);
			--count;
			FUN_007c8f30(6, &u, 0, 0);
			return;
		}
		best->kind = 6;
		best->r = u;
		return;
	}

	used += area;
	if (used >= maxArea)
		Flush(4);
	else
	{
		if (obj)
			obj->AddRef();
		RenderItem item;
		item.id = nextId;
		item.kind = kind;
		item.r = *r;
		item.obj = obj;
		items.push_back(item);
		count++;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/SUB12140814_005DC980_MU.cpp
// merge-vas: 007C8F30

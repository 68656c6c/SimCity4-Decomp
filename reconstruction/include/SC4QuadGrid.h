#ifndef SC4_SC4QUADGRID_H
#define SC4_SC4QUADGRID_H
// SC4QuadGrid: the squares of the screen plane and the models in each of them. Names and arguments of the functions: the Mac build, where the element is
// called SC4GridElement. Only members that sources of the game use are declared; the names of the data members are ours.
#include "cS3DVector3.h"
#include "SC4QuadGridQuadrant.h"
#include "SC4Rect.h"

class cIS3DModelInstance;

struct SC4QuadGridElement
{
	enum
	{
		kDrawLast = 0x0001,
		kPicked = 0x0002,     // already taken by the running Pick (0x007C6830)
		kInStaticView = 0x0008, // drawn by DrawStaticView (0x007C7370); DrawDynamicView (0x007C7830) skips it unless kOverlay is set too
		kPending = 0x0010,    // a change of the model waits in the queue
		kOverlay = 0x0080,      // drawn once more at the end of 0x007C7830; ChangeModel (0x007C9320) sets it from SC4DrawAttributes::transparent
		kDrawSecond = 0x0100
	};
	int32_t field_0x00;
	int16_t refCount;              // +0x04, short in 0x005F2B30 too
	int16_t flags;                 // +0x06; signed: 0x007C7830 needs it (the reloads at 0x007C7B78), 0x007C6830 and 0x007C7370 are exact with either
	int32_t column, row;           // +0x08, the first square that holds the element
	int32_t field_0x10[2];
	cIS3DModelInstance *model;     // +0x18
	cS3DVector3 boundsMin;         // +0x1C
	cS3DVector3 boundsMax;         // +0x28
};

class SC4QuadGrid
{
public:
	struct Column
	{
		SC4QuadGridQuadrant *first;
		SC4QuadGridQuadrant *last;
		SC4QuadGridQuadrant *endOfStorage;
	};
	void GetQuadrantsOfScreenRect(const SC4Rect<float> &rect, int32_t &left, int32_t &top, int32_t &right, int32_t &bottom);   // 0x005F29C0
	bool GetQuadrantsOfScreenRect(const SC4Rect<float> &rect, SC4QuadGridQuadrant **quadrants, int32_t &count);   // 0x005F2C70
	void SetQuadrantFlagsForElement(const SC4QuadGridElement *element, uint32_t flags);   // 0x005F2D40

	int32_t field_0x00[5];
	Column *columns;               // +0x14
};

#endif

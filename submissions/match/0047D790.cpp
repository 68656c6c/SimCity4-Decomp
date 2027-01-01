// flags: o2
// std::__copy_backward for the items of the lot configuration editor: the helper of std::copy_backward that a std::vector of them uses to
// make room for an item. The members of the item decide the order of the instructions: a cS3DVector3 at +0x04, then a rectangle of two
// cS3DVector2, then two words; 0x0047CF90, which draws an item, uses the same places.
#include <vector>
#include "gzcom.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"

struct cLotEditorArea
{
	cS3DVector2 max;
	cS3DVector2 min;
};

// What DrawItem (0x0047CF90) reads: type, frontSide, showCross, the height, the area and hasShadow. Names are ours.
struct cLotEditorItem
{
	uint8_t type;                   // +0x00
	uint8_t unknown01;
	uint8_t frontSide;              // +0x02
	bool showCross;                 // +0x03
	cS3DVector3 position;           // +0x04, y is the height
	cLotEditorArea area;            // +0x10
	uint32_t hasShadow;             // +0x20
	uint32_t unknown24;
	std::vector<uint32_t> values;   // +0x28
};

template cLotEditorItem *std::__copy_backward<cLotEditorItem *, cLotEditorItem *, int>(cLotEditorItem *, cLotEditorItem *, cLotEditorItem *, const std::random_access_iterator_tag &, int *);
// @place 0047D790 ??$__copy_backward@PAUcLotEditorItem@@PAU1@H@_STL@@YAPAUcLotEditorItem@@PAU1@00ABUrandom_access_iterator_tag@0@PAH@Z
// submitted: noratheexplora; model Claude Opus 5.6

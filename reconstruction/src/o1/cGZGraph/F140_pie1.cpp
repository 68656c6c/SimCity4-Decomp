// flags: o1
#include "cGZGraph.h"

// (a derived window re-exporting DrawLine)
class cGZLineGraph : public cGZGraph
{
public:
	virtual bool DrawLine(cIGZBuffer *buffer, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color, uint32_t width);
};

#pragma code_seg(".text$009B293A")
bool cGZLineGraph::DrawLine(cIGZBuffer *buffer, int32_t x1, int32_t y1, int32_t x2, int32_t y2, int32_t color, uint32_t width)
{
	return cGZGraph::DrawLine(buffer, x1, y1, x2, y2, color, width);
}

#pragma code_seg(".text$009BA932")
void cGZGraph::SetAxisLabel(int32_t axis, const cRZString &label, bool placeAutomatically)
{
	labels[axis] = label;
	if (placeAutomatically)
		labelAreas[axis].left = 0x7fffffff;
}

#pragma code_seg(".text$009BA967")
void cGZGraph::SetTitle(const cRZString &title, bool placeAutomatically)
{
	this->title = title;
	if (placeAutomatically)
		titleArea.left = 0x7fffffff;
}

#pragma code_seg(".text$009B6A64")
void cGZGraph::AddDynamicGraphObject(DynamicGraphObject *object)
{
	dynamicObjects.push_back(object);
}
#pragma code_seg(".text$009B695C")
void cGZGraph::RemoveDynamicGraphObject(DynamicGraphObject *object)
{
	dynamicObjects.remove(object);
}
#pragma code_seg()

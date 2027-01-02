#include "cSC4ModelMaker.h"

#pragma code_seg(".text$004967B0")
void cSC4ZoomRotationModelChangeOccupantFilter::SetZoomAndRotation(int32_t zoom, int32_t rotation)
{
	flags = (1 << (zoom + 2)) + (1 << (rotation + 7));
}
#pragma code_seg()

#include "cSTEOverlayManager.h"
#include "GameVector.h"

#pragma code_seg(".text$0073CB10")
void cSTEOverlayManager::InitOverlayCells()
{
	squareCountX = cellCountX;
	squareCountZ = cellCountZ;
	squareShift = 0;
	ResizeVectorWithBody(squares, squareCountX * squareCountZ, std::slist<int32_t>());
	field_0xe0 = 0;
}
#pragma code_seg()

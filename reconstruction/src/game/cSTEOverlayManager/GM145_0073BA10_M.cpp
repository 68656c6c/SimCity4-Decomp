#include "cSTEOverlayManager.h"

#pragma code_seg(".text$0073BA10")
void cSTEOverlayManager::InitDrawStates()
{
	drawStates.resize(5);
	drawStates[0].PackRenderState(true, false, true, false, true, 1, false, 3, 4, 5, -1, -1.0f, 1, -1);
	drawStates[1].PackRenderState(true, false, true, false, true, 1, false, 3, 4, 1, -1, -1.0f, 1, -1);
	drawStates[2].PackRenderState(true, false, true, false, true, 1, false, 3, 0, 2, -1, -1.0f, 1, -1);
	drawStates[3].PackRenderState(true, false, true, false, true, 1, false, 4, 4, 5, -1, -1.0f, 1, -1);
	drawStates[4].PackRenderState(true, true, true, true, true, 1, false, 1, 4, 5, 4, 0.5f, -1, -1);
	combiner0.colorMode = 0;
	combiner0.alphaArg0 = 0;
	combiner1.colorMode = 0;
	combiner1.alphaArg0 = 0;
	combiner2.colorMode = 0;
	combiner2.colorArg0 = 0;
	combiner2.alphaMode = 0;
	combiner2.alphaArg0 = 0;
	combiner0.colorArg0 = 2;
	combiner0.alphaMode = 1;
	combiner0.alphaArg1 = 2;
	combiner1.colorArg0 = 1;
	combiner1.alphaMode = 1;
	combiner1.alphaArg1 = 1;
}
#pragma code_seg()

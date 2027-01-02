// cSC4PathFinder: recomputes the score of every node in the pool, after the distances to the end rectangle have changed.
// FindPath (0x006D91B0) calls this for a search that keeps the nodes of the last one (kTripKeepsNodes)
// and looks for a standard destination.
#include "cSC4PathFinder.h"

#pragma code_seg(".text$006D6780")
// The estimate is 0 near the start, else the weighted distance to the end rectangle.
void cSC4PathFinder::RecalculateNodeScores()
{
	int32_t firstX = nearStartRect.left;
	int32_t firstZ = nearStartRect.top;
	uint32_t width = nearStartRect.right - firstX;
	uint32_t height = nearStartRect.bottom - firstZ;
	// codegen-only: declared first, then assigned; known only from the bytes
	TripNodeHashMap::Iterator it;
	it = nodes.GetBegin();
	TripNode *node;
	while ((node = it.Next(nodes)) != 0)
	{
		float estimate;
		if ((uint32_t)(node->x - firstX) <= width && (uint32_t)(node->z - firstZ) <= height)
			estimate = 0.0f;
		else
			estimate = (distanceZ[node->z] + distanceX[node->x]) * heuristicWeight;
		node->score = estimate + node->cost;
		if (node->isQueued)
			queue.UpdateNode(node);
	}
}
#pragma code_seg()

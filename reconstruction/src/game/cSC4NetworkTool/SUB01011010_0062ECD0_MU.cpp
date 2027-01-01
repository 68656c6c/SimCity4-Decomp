#include "cSC4NetworkTool.h"

#pragma code_seg(".text$0062ECD0")
// Extends the steps firstStep..lastStep on both sides until they are at least length steps long.
bool cSC4NetworkTool::PadStepsToMakeMinBridgeSpan(int32_t length, int32_t &firstStep, int32_t &lastStep, int32_t networkType)
{
	int count = lastStep - firstStep + 1;
	if (count >= length)
		return true;
	bool extendFirst = firstStep > 1;
	bool extendLast = true;
	int missing = length - count;
	while (missing > 0)
	{
		if (!extendFirst && !extendLast)
			break;
		if (extendFirst)
		{
			if (--firstStep <= 1 || steps[firstStep].type || steps[firstStep - 1].type || !CheckBridgeStepEdgeTypes(firstStep, networkType))
			{
				extendFirst = false;
				// codegen-only: the test. Both arms do the same, cl merges them and drops the test. Inferred, the binary shows no
				// trace of it; without it the address of firstStep gets ebx in place of edx.
				if (extendLast)
					++firstStep;
				else
					++firstStep;
			}
			if (extendFirst)
				--missing;
		}
		if (missing > 0 && extendLast)
		{
			if (++lastStep < validStepCount && !steps[lastStep].type && CheckBridgeStepEdgeTypes(lastStep, networkType))
				--missing;
			else
			{
				--lastStep;
				extendLast = false;
			}
		}
	}
	if (missing > 0)
		return false;
	return lastStep < straightStepCount && lastStep - firstStep + 1 >= length;
}
#pragma code_seg()

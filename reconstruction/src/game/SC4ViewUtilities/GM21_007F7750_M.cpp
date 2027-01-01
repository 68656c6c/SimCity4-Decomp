#include "SC4ViewUtilities.h"

#pragma code_seg(".text$007F7750")
void SC4ViewUtilities::GetVisibleEdges(int32_t &first, int32_t &second)
{
    first = (rotation + 1) % 4;
    second = (first + 1) % 4;
}
#pragma code_seg()

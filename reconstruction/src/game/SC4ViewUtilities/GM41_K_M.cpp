#include "SC4ViewUtilities.h"

#pragma code_seg(".text$007F79B0")
void SC4ViewUtilities::UnProjectPointFromViewportCoordinatesToWorldCoordinates(float *point) {
  point[2] *= viewportToViewZ; point[2] -= viewNear;
  point[1] *= viewportToViewY; point[1] = viewTop - point[1];
  point[0] *= viewportToViewX; point[0] += viewLeft;
  UnProjectPointFromViewCoordinatesToWorldCoordinates(point);
}
#pragma code_seg()

#include "SC4ViewUtilities.h"

#pragma code_seg(".text$007F6710")
void SC4ViewUtilities::ProjectPointToFixedViewCoordinates(float *p){
 float x=p[0], z=p[2];
 p[0] = x*cosYaw - z*sinYaw;
 p[2] = z*cosYaw + x*sinYaw;
 float y = p[1]; float z2 = p[2];
 p[1] = y*cosPitch - z2*sinPitch;
 p[2] = z2*cosPitch + y*sinPitch; }
#pragma code_seg()

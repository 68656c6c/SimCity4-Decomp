#include "cSTETerrain.h"
#pragma code_seg(".text$00741C60")
bool cSTETerrain::IsWholeCellHidden(uint32_t x, uint32_t z) const{ if(x>=cellCountX) return false; if(z>=cellCountZ) return false; unsigned short f=vertices[vertexCountX*z+x].flags; return (f&0x40)&&(f&0x20); }
#pragma code_seg()

// @place 00A72620 _$E1
// @place 00A7B390 _$E2
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

// texture names of the skywriting trails, one per colour; the compiler makes the
// initialiser (00A72620) and the destructor loop registered with atexit (00A7B390)
#pragma code_seg(".text$00A72620")
static cRZString skywritingTextures[6] =
{
	"skywritingwhite",
	"skywritingyellow",
	"skywritinggreen",
	"skywritingblue",
	"skywritingpurple",
	"skywritingred"
};
#pragma code_seg()

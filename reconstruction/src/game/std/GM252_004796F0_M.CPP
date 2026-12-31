#include <vector>
void RZSTLFree(void *block);
struct S252_004796F0 { char unknown_0x00[0x28]; void* p; char unknown_0x2c[8]; S252_004796F0() : p(0) {} S252_004796F0(const S252_004796F0&); S252_004796F0& operator=(const S252_004796F0&); ~S252_004796F0() { if (p) RZSTLFree(p); } };
#pragma code_seg(".text$004796F0")
template class std::vector<S252_004796F0>;
// @place 004796F0 ?erase@?$vector@US252_004796F0@@V?$allocator@US252_004796F0@@@_STL@@@_STL@@QAEPAUS252_004796F0@@PAU3@0@Z
#pragma code_seg()

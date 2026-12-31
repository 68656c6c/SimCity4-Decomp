#include <vector>
void RZSTLFree(void *block);
struct S252_006502F0 { char unknown_0x00[24]; void* p; char unknown_0x1c[20]; S252_006502F0() : p(0) {} S252_006502F0(const S252_006502F0&); S252_006502F0& operator=(const S252_006502F0&); ~S252_006502F0() { if (p) RZSTLFree(p); } };
#pragma code_seg(".text$006502F0")
template class std::vector<S252_006502F0>;
// @place 006502F0 ?erase@?$vector@US252_006502F0@@V?$allocator@US252_006502F0@@@_STL@@@_STL@@QAEPAUS252_006502F0@@PAU3@0@Z
#pragma code_seg()

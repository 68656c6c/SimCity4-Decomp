#include <vector>
void RZSTLFree(void *block);
struct S252_0062BE80 { char unknown_0x00[28]; void* p; char unknown_0x20[8]; S252_0062BE80() : p(0) {} S252_0062BE80(const S252_0062BE80&); S252_0062BE80& operator=(const S252_0062BE80&); ~S252_0062BE80() { if (p) RZSTLFree(p); } };
#pragma code_seg(".text$0062BE80")
template class std::vector<S252_0062BE80>;
// @place 0062BE80 ?erase@?$vector@US252_0062BE80@@V?$allocator@US252_0062BE80@@@_STL@@@_STL@@QAEPAUS252_0062BE80@@PAU3@0@Z
#pragma code_seg()

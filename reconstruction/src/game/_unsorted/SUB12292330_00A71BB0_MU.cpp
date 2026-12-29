// A map and a set at file scope (initialisers 00A71BB0, 00A71C70; exit destructors 00A7A950, 00A7AE50).
#include <map>
#include <set>
// (both lie in .bss, so no .data$si2)
#pragma code_seg(".text$00A71BB0")
__declspec(selectany) std::map<unsigned long, unsigned int> gMap_00B2140C;
#pragma code_seg()
#pragma code_seg(".text$00A71C70")
__declspec(selectany) std::set<unsigned long> gSet_00B2162C;
#pragma code_seg()

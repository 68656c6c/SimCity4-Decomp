#include <string>
#include <vector>

typedef std::vector<std::string> tContainer;
template void tContainer::push_back(const std::string &);
// @place 005C3050 ?push_back@?$vector@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@V?$allocator@V?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@_STL@@@2@@_STL@@QAEXABV?$basic_string@DV?$char_traits@D@_STL@@V?$allocator@D@2@@2@@Z
// submitted: wave1-a; model claude-opus-5-5
